#include <iostream>
#include <cmath>
#include <fstream>
#include <string>
#include <cstring>
#include <sstream>
#include <vector>
#include <complex>

#include "cuda_runtime.h"
#include "device_launch_parameters.h"
#include "cuda_common.cuh"
#include "math.h"
#include <stdio.h>
using namespace std;


//elaborazione di un secondo di dati  con CUDA --> polyphase filter + fringe rotation + combination
//polyphase filter senza uso di shared memory (conv. semplice)
//uso di array (non vectors)
//uso di cudaMemalloc() e malloc()
//piccola ottimizzazione matematica per diminuire i tempi del kernel

#define N  40000000 // 40MHz sampling rate
#define A  39000000 //campioni che uso per il filtro 
#define sec 1
#define  pi 3.141592653589793 //pi greco (NON MODIFICARE)
#define eps pow(10,-16) //eps
int num = N; //num of samples 
int na = A; 



__constant__ double dyn_a[sec], dyn_b[sec], dyn_c[sec];
__constant__ double PHI0_1[sec], FLO_1[sec], PHI0_2[sec], FLO_2[sec];
__constant__ float F[128*64];

//kernel
// INPUTS --> i1, i2, q1, q2, w1, w2
// OUTPUTS --> i_comb, q_comb, i_rot, q_roti, i_int, q_int  
__global__ void sum_sig(float * i1, float * i2, float * q1, float * q2,  float * w1, float * w2, float * i_comb, float * q_comb, float * i_rot, float * q_rot, float * i_int, float * q_int)
{
	
	int tid = threadIdx.x + blockIdx.x*blockDim.x;
	double t[A];
	double delta_phi[A];
	double delay[A];
	int intsamp[A];
	double frac_delay[A];
	int row[A];
	//printf( " F(3,11) in gpu = %f \n ", F[2*64+10]);


	while (tid < A)
	{
		t[tid] = tid/N; //t sample
		delay[tid] = dyn_a[0]*(t[tid]*t[tid]) + dyn_b[0]*t[tid] + dyn_c[0]; //delay
		intsamp[tid] = floor(delay[tid]*N);
		frac_delay[tid] = (delay[tid]*N) - intsamp[tid];

		row[tid] = round(frac_delay[tid]*128);

		delta_phi[tid] = PHI0_2[0] - PHI0_1[0] + (2*pi*(FLO_2[0] - FLO_1[0])*t[tid]) + 2*pi*FLO_2[0]*delay[tid];


		//Polyphase Filter
		if ( abs( frac_delay[tid] >= eps ) )
		{
			//esegui il filtro polifase
			if ( row[tid] == 128 )
			{
				//compione interpolato = campione successivo
				i_int[tid] = i2[tid+intsamp[tid]+1];
				q_int[tid] = q2[tid+intsamp[tid]+1];


			}
			else 
			{
				float i_term = 0;
				float q_term = 0;
				for (int col=0; col<64; col++)
				{
					i_term +=  i2[tid+intsamp[tid]-31+col]*double(F[64*row[tid]+63-col]);
					q_term +=  q2[tid+intsamp[tid]-31+col]*double(F[64*row[tid]+63-col]);


				}
				i_int[tid] = i_term;
				q_int[tid] = q_term;

			}
		}
		else
		{	
			//campione interpolato = campione stesso 
			i_int[tid] = i2[tid+intsamp[tid]];
			q_int[tid] = q2[tid+intsamp[tid]];


		}


		//fringe rotation
		double seno = 0;
		double coseno = 0;
		double angolo = delta_phi[tid];
		sincos( angolo, &seno, &coseno); 
		i_rot[tid] = i_int[tid]*coseno - q_int[tid]*seno;
		q_rot[tid] = i_int[tid]*seno + q_int[tid]*coseno;

		//combination 
		i_comb [tid] = (*w1)*i1[tid] + (*w2)*i_rot[tid];
		q_comb [tid] = (*w1)*q1[tid] + (*w2)*q_rot[tid];


		tid += blockDim.x*gridDim.x;

		__syncthreads();
	}
}

//-------------------------------------------------------------------------------------------------------------------------------------------

//read station signals
int read_signal_file( ifstream& data, float *i, float *q)
{
	if (data.is_open())
	{
		cout<< "file aperto" <<endl;
		float e;
		string line;
		stringstream ss_line;
        	int ind = 0;
        	while (getline(data, line)) 
		{
			ss_line << line;
			int k=0;
			while ( ss_line >> e )
			{
				if (k % 2 == 0)
				i[ind] = e/2;
				else
				q[ind] = e/2;

				k++;
           	        	
			}
		ss_line.clear();
		 ind++;
        	}
    	}	
    return 0;

}


//read frequency file
int read_frequency( ifstream& data, double *phi0, double *fLO)
{
	if (data.is_open())
	{
		cout<< "file fasi e frequenze aperto" <<endl;
		double e;
		string line;
		stringstream ss_line;
        	int ind = 0;
        	while (getline(data, line)) 
		{
			ss_line << line;
			int k=0;
			while ( ss_line >> e )
			{
				if (k % 2 == 0)
				phi0[ind] = e;
				else
				fLO[ind] = e;

				k++;
           	        	
			}
		ss_line.clear();
		 ind++;
        	}
    	}	
    return 0;

}



//read dynamics file
int read_dynamics(ifstream& dynamics_data, double *dyn_a, double *dyn_b, double *dyn_c)
{
	if (dynamics_data.is_open())
	{
	cout<<"\n dynamics file aperto \n ";
	string line;
	double value;
	stringstream ss_line;
	vector<double> dyn;
	int row = 0;
		while (getline(dynamics_data,line))
		{
			ss_line << line;
			int k=0;
			while (ss_line >> value)
			{
				if ( k == 0 )
				{ dyn_a[row]= value; }
				if ( k == 1 )
				{ dyn_b[row]= value; }
				else
				{ dyn_c[row]= value; }
				k++;
			}

		row++;
		}	

	}
return 0;
}


//read polyphase filter matrix
int read_polyphase_matrix(ifstream& PF_data, float * F)
{
	if (PF_data.is_open())
	{
		cout<<"Matrice del filtro polifase aperta \n";
	}
	string line;
	double value;
	stringstream ss_line;
	for (int row=0; row<128; row++)
	{
		getline(PF_data, line);
		ss_line << line;
		for (int col=0; col<64; col++)
		{
			ss_line >> value;
			F[row*64 + col ] = float(value);
		}
		ss_line.clear();
	}
	return 0;
}


// main -----------------------------------------------------------------------------------------------------------------------------------
int main()
{
	int block_x = 512;
	int grid_x = 15625;

	//print info sul codice
	printf("\n --- INFO GENERALI ---\n"); 
	printf("elaborazione di un secondo di dati  con CUDA --> polyphase filter + fringe rotation + combination \n"	
	"polyphase filter senza uso di shared memory (conv. semplice) \n"
	"uso di array (non vectors) \n" 
        "uso di cudaMallocHost() e malloc()  \n ");
	printf("piccola ottimizzazione matematica per diminuire i tempi del kernel \n \n");
        printf("fc = %d \n", num);
	printf("num campioni usati = %d \n", na);
	printf("block = %d , grid = %d \n", block_x, grid_x);
	printf("kernel \n  INPUTS --> i1, i2, q1, q2, w1, w2 \n  OUTPUTS --> i_comb, q_comb, i_rot, q_roti, i_int, q_int \n");  

	       
	//clock_t t0;
	//t0=clock();
	cudaEvent_t t0, t1, t2, t3, t4, t5, t6;
	cudaEventCreate(&t0);
	cudaEventCreate(&t1);
	cudaEventCreate(&t2);
	cudaEventCreate(&t3);
	cudaEventCreate(&t4);
	cudaEventCreate(&t5);
	cudaEventCreate(&t6);

	cudaEventRecord(t0,0);

	//allocate memory on the host for inputs 
	float *I1, *Q1, *I2, *Q2; 
	cudaMallocHost( (void**) &I1, num*sizeof(float));
	cudaMallocHost( (void**) &I2, num*sizeof(float));
	cudaMallocHost( (void**) &Q1, num*sizeof(float));
	cudaMallocHost( (void**) &Q2, num*sizeof(float));
	double *h_PHI0_1, *h_PHI0_2, *h_FLO_1, *h_FLO_2;
	cudaMallocHost( (void**) &h_PHI0_1, sec*sizeof(double));
	cudaMallocHost( (void**) &h_PHI0_2, sec*sizeof(double));
	cudaMallocHost( (void**) &h_FLO_1, sec*sizeof(double));
	cudaMallocHost( (void**) &h_FLO_2, sec*sizeof(double));
	double *h_dyn_a, *h_dyn_b, *h_dyn_c;
	cudaMallocHost( (void**) &h_dyn_a, sec*sizeof(double));
	cudaMallocHost( (void**) &h_dyn_b, sec*sizeof(double));
	cudaMallocHost( (void**) &h_dyn_c, sec*sizeof(double));
	float h_F[128*64];
	cudaMallocHost( (void**) &h_F, 128*64*sizeof(float));

	//allocate memory on the host for outputs 
	float *I_comb = (float*) malloc( na*sizeof(float) );
	float *Q_comb = (float*) malloc( na*sizeof(float) );
	float *I_rot = (float*) malloc( na*sizeof(float) );
	float *Q_rot = (float*) malloc( na*sizeof(float) );
	float *I_int = (float*) malloc( na*sizeof(float) );
	float *Q_int = (float*) malloc( na*sizeof(float) );
	float w1, w2;
	w1 = 1;
	w2 = 1; 

	
	cudaEventRecord(t1,0);
	cudaEventSynchronize(t1); 

	float t01;
	cudaEventElapsedTime(&t01, t0, t1);
	
	//clock_t t1;
	//t1=clock();
	// reading input files 

	ifstream station_data_1 ("./data/station1_new40.txt");
	ifstream station_data_2 ("./data/station2_new40.txt");
	ifstream frequency_1 ("./data/LOfrequency1.txt");
	ifstream frequency_2 ("./data/LOfrequency2.txt");
	ifstream dynamics ("./data/dynamics.txt");
	ifstream filter_matrix ("./data/Polyphase_Filter.txt");
	
	read_signal_file(station_data_1, I1, Q1);
        read_signal_file(station_data_2, I2, Q2);
	read_frequency(frequency_1, h_PHI0_1, h_FLO_1);
	read_frequency(frequency_2, h_PHI0_2, h_FLO_2);
	read_dynamics(dynamics, h_dyn_a, h_dyn_b, h_dyn_c);
	read_polyphase_matrix(filter_matrix, h_F);

	//----------
	//clock_t t2;
	//t2 = clock();

	cudaEventRecord(t2,0);
	cudaEventSynchronize(t2); 

	float t12;
	cudaEventElapsedTime(&t12, t1, t2);
	
	// grid and block selection
	dim3 block(block_x);
	dim3 grid(grid_x);

	//declare device varaibles
	float *d_I1, *d_Q1, *d_I2, *d_Q2;
	float *d_I_comb, *d_Q_comb;
	float *d_w1, *d_w2;
	float *d_i_rot, *d_q_rot;
	float *d_i_int, *d_q_int;

	//allocate memory on the device
	gpuErrchk( cudaMalloc( (void**) &d_I1, num*sizeof(float)) );
	gpuErrchk( cudaMalloc( (void**) &d_Q1, num*sizeof(float)) );
	gpuErrchk( cudaMalloc( (void**) &d_I2, num*sizeof(float)) );
	gpuErrchk( cudaMalloc( (void**) &d_Q2, num*sizeof(float)) );
	gpuErrchk( cudaMalloc( (void**) &d_I_comb, na*sizeof(float)) );
	gpuErrchk( cudaMalloc( (void**) &d_Q_comb, na*sizeof(float)) );
	gpuErrchk( cudaMalloc( (void**) &d_w1, sizeof(float)));
	gpuErrchk( cudaMalloc( (void**) &d_w2, sizeof(float)));
	gpuErrchk( cudaMalloc( (void**) &d_i_rot, na*sizeof(float)) );
	gpuErrchk( cudaMalloc( (void**) &d_q_rot, na*sizeof(float)) );
	gpuErrchk( cudaMalloc( (void**) &d_i_int, na*sizeof(float)) );
	gpuErrchk( cudaMalloc( (void**) &d_q_int, na*sizeof(float)) );

	
	//clock_t t3;
	//t3 = clock();
	cudaEventRecord(t3,0);
	cudaEventSynchronize(t3);
	
	float t23;
	cudaEventElapsedTime(&t23, t2, t3);

	//copy var from host to device
	gpuErrchk( cudaMemcpy( d_I1, I1, num*sizeof(float), cudaMemcpyHostToDevice) );
	gpuErrchk( cudaMemcpy( d_Q1, Q1, num*sizeof(float), cudaMemcpyHostToDevice) );
	gpuErrchk( cudaMemcpy( d_I2, I2, num*sizeof(float), cudaMemcpyHostToDevice) );
	gpuErrchk( cudaMemcpy( d_Q2, Q2, num*sizeof(float), cudaMemcpyHostToDevice) );
	gpuErrchk( cudaMemcpy( d_w1, &w1, sizeof(float), cudaMemcpyHostToDevice));
	gpuErrchk( cudaMemcpy( d_w2, &w2, sizeof(float), cudaMemcpyHostToDevice));

	//copy into constant memory 
	cudaMemcpyToSymbol(dyn_a, h_dyn_a, sec*sizeof(double));
	cudaMemcpyToSymbol(dyn_b, h_dyn_b, sec*sizeof(double));
	cudaMemcpyToSymbol(dyn_c, h_dyn_c, sec*sizeof(double));
	cudaMemcpyToSymbol(PHI0_1, h_PHI0_1, sec*sizeof(double));
	cudaMemcpyToSymbol(PHI0_2 ,h_PHI0_2, sec*sizeof(double));
	cudaMemcpyToSymbol(FLO_1 ,h_FLO_1, sec*sizeof(double));
	cudaMemcpyToSymbol(FLO_2 ,h_FLO_2, sec*sizeof(double));
	cudaMemcpyToSymbol(F ,h_F, 128*64*sizeof(float));
		

	//-----------
	//clock_t t4;
	//t4 = clock();
        cudaEventRecord(t4,0);
	cudaEventSynchronize(t4); 
	float t34;
 	cudaEventElapsedTime(&t34, t3, t4);

	//kernel call + synch + free memory 
	sum_sig <<< grid, block >>> (d_I1, d_I2, d_Q1, d_Q2, d_w1, d_w2, d_I_comb, d_Q_comb, d_i_rot, d_q_rot, d_i_int, d_q_int);
	cudaDeviceSynchronize();
	cudaFree(d_I1);
	cudaFree(d_I2);
	cudaFree(d_Q1);
	cudaFree(d_Q2);
	cudaFree(d_w1);
	cudaFree(d_w2);

	//----------
	//clock_t t5;
	//t5 = clock();
	cudaEventRecord(t5,0);
	cudaEventSynchronize(t5); 
	float t45;
	cudaEventElapsedTime(&t45, t4, t5);
	
	//copy results from device to host 
	gpuErrchk( cudaMemcpy( I_comb, d_I_comb, na*sizeof(float), cudaMemcpyDeviceToHost) );
	gpuErrchk( cudaMemcpy( Q_comb, d_Q_comb, na*sizeof(float), cudaMemcpyDeviceToHost) );
	gpuErrchk( cudaMemcpy( I_rot, d_i_rot, na*sizeof(float), cudaMemcpyDeviceToHost) );
	gpuErrchk( cudaMemcpy( Q_rot, d_q_rot, na*sizeof(float), cudaMemcpyDeviceToHost) );
	gpuErrchk( cudaMemcpy( I_int, d_i_int, na*sizeof(float), cudaMemcpyDeviceToHost) );
	gpuErrchk( cudaMemcpy( Q_int, d_q_int, na*sizeof(float), cudaMemcpyDeviceToHost) );
	
	//clock_t t6;
	//t6= clock();
	cudaEventRecord(t6,0);
	cudaEventSynchronize(t6);
	float t56;
	cudaEventElapsedTime(&t56, t5, t6);
	
	float t_tot;
	cudaEventElapsedTime(&t_tot, t0, t6);
	cudaEventDestroy(t0);
	cudaEventDestroy(t1);
	cudaEventDestroy(t2);
	cudaEventDestroy(t3);
	cudaEventDestroy(t4);
	cudaEventDestroy(t5);
	cudaEventDestroy(t6);



	//device reset 
	cudaDeviceReset();
	
	//free device memory
	cudaFree(d_I_comb);
	cudaFree(d_Q_comb);
	cudaFree(d_i_rot);
	cudaFree(d_q_rot);
	cudaFree(d_i_int);
	cudaFree(d_q_int);
	
	//--------------------- GPU check results------------------------------------------------------
	//create vector of the combined signal from gpu results  	
	vector< complex<float> > gpu_comb;
	gpu_comb.reserve(na);
	vector< complex<float> > gpu_s_rot;
	gpu_s_rot.reserve(na);
	vector< complex<float> > gpu_s_int;
	gpu_s_int.reserve(na);
	for (int i=0; i<na; i++)
	{
		gpu_comb.push_back( complex<float> (I_comb[i], Q_comb[i]) );
		gpu_s_rot.push_back( complex<float> (I_rot[i], Q_rot[i]));
		gpu_s_int.push_back( complex<float> (I_int[i], Q_int[i]));

	}	
	
	printf("\n --- RISULTATI ---\n");
	//interpolation check
	cout<<"segnale interpolato su gpu = " <<endl;
	for (int i=0; i<10; i++)
	{
		cout<< gpu_s_int[i] <<"\n";
	}
	//fringe rotation check
	cout<<"segnale int+ fringe rot su gpu = " <<endl;
	for (int i=0; i<10; i++)
	{
		cout<< gpu_s_rot[i] <<"\n";
	}
	//combination check
	cout<<"segnale combinato su gpu = " <<endl;
	for (int i=0; i<10; i++)
	{
		cout<< gpu_comb[i] <<"\n";
	}
	
	

	printf(" \n--- TEMPI DI ESECUZIONE ---\n"); 
	printf(" inizialization with host input allocation  = %f ms  \n", double(t01)); 
	printf(" read input files  = %f ms \n ", double(t12)); 
	printf(" allocate memory on the host for input and output  = %f ms \n", double(t23)); 
	printf(" host to device and constant memory = %f ms \n", double(t34)); 
	printf(" kernel time  = %f  ms \n ", double(t45)); 
	printf(" device to host  = %f ms \n ", double(t56));
	printf(" total time = %f ms \n", double(t_tot)); 

		
	
	return 0;

}
