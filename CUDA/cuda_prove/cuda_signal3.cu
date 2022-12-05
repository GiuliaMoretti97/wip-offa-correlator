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
//no ottimizzato per fase iniziale di lettura e/o per uso di vettori in oputput 
//guardare principalmente i tempi del kernel 

#define N  40000000 // 40MHz sampling rate
#define A  39000000 //campioni che uso per il filtro 
#define sec 1
#define  pi  3.141592653589793 //pi greco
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
		delay[tid] = dyn_a[0]*pow(t[tid],2) + dyn_b[0]*t[tid] + dyn_c[0]; //delay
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
		i_rot[tid] = i_int[tid]*cos(delta_phi[tid]) - q_int[tid]*sin(delta_phi[tid]);
		q_rot[tid] = i_int[tid]*sin(delta_phi[tid]) + q_int[tid]*cos(delta_phi[tid]);

		//combination 
		i_comb [tid] = (*w1)*i1[tid] + (*w2)*i_rot[tid];
		q_comb [tid] = (*w1)*q1[tid] + (*w2)*q_rot[tid];


		tid += blockDim.x*gridDim.x;

		__syncthreads();
	}
}

//-------------------------------------------------------------------------------------------------------------------------------------------
//read station signals
int read_signal(ifstream& station_data, int &num,  vector<float> &i, vector<float> &q)
{
	if (station_data.is_open())
	{ 
          std::cout<<"File aperto \n";
	  string line, element;
	  double  value;
	  stringstream ss_line;
	  int counter=0;
	  	while (counter<num)
	  	{		
		std::getline(station_data,line);
                ss_line << line;
		int k=0;
		          while (ss_line >> value)
			  {	  
		          if (k % 2 ==0)
			  { i.push_back(float (value/2));}
		          else 
			  {q.push_back(float (value/2));}
			  k++;
			  }	
		
		ss_line.clear();
		counter++;                
	        }
	}		
	return 0;
}

// read phi0 and fLO
int read_frequency(ifstream& frequency_data, vector<double> &PHI0, vector<double> &FLO)
{
	if (frequency_data.is_open())
	{ 
	cout << "\n File frequenza aperto \n";
	string line;
	double value;
	stringstream ss_line;
		while (std::getline(frequency_data,line))
		{
		ss_line << line;
		int k=0;
			while (ss_line >> value)
			{
			if (k % 2 ==0)
			{ PHI0.push_back( (value));}
			else
			{ FLO.push_back( (value) );}
			k++;
		        }
		ss_line.clear();
		}
	}		
return 0;
}

//read dynamics file
int read_dynamics(ifstream& dynamics_data, vector<double> &dyn_a, vector<double> &dyn_b, vector<double> &dyn_c)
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
			while (ss_line >> value)
			{
				dyn.push_back( (value) );
			}
		
			dyn_a.push_back( dyn[3*row] );
			dyn_b.push_back( dyn[1+3*row]);
			dyn_c.push_back( dyn[2+3*row]);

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



//fringe rotation cpu
//fringe rotation cpu
int fringe_rotation(vector< complex<float> > &s2, vector< complex<float> > &s_rot)
{
	complex<float> j (0,1);
	float fLO_1 = 8400000000.00000;
	float fLO_2 = 8400000000.00000;
	for (int k=0; k<N; k++)
	{
		double t = k/N;
		float delay = 0.003335640951982;
		float phi_1 =   (2*pi*fLO_1*t);
		float phi_2 =   (2*pi*fLO_2*(t+delay));
		float delta_phi = phi_2 - phi_1;
		s_rot.push_back( s2[k]*exp(j*delta_phi) ) ;
	}
	return 0;
}



// main -----------------------------------------------------------------------------------------------------------------------------------
int main()
{

	//print info sul codice
	printf("elaborazione di un secondo di dati  con CUDA --> polyphase filter + fringe rotation + combination \n"	
	"polyphase filter senza uso di shared memory (conv. semplice) \n"
	"no ottimizzato per fase iniziale di lettura e/o per uso di vettori in oputput \n" 
        "guardare principalmente i tempi del kernel \n \n ");
        printf("fc = %d \n", num);
	printf("num campioni usati = %d \n", na);
	printf("block = %d , grid = %d \n", 128, 128);
	printf("kernel \n  INPUTS --> i1, i2, q1, q2, w1, w2 \n  OUTPUTS --> i_comb, q_comb, i_rot, q_roti, i_int, q_int \n");  

	       
	clock_t t0;
	t0=clock();

	//read data files
	vector<float> I1, I2, Q1, Q2;
	vector<double> h_PHI0_1, h_PHI0_2, h_FLO_1, h_FLO_2;
	vector<double> h_dyn_a, h_dyn_b, h_dyn_c;
	float h_F[128*64];
	ifstream station_data_1 ("./data/station1_new40.txt");
	ifstream station_data_2 ("./data/station2_new40.txt");
	ifstream frequency_1 ("./data/LOfrequency1.txt");
	ifstream frequency_2 ("./data/LOfrequency2.txt");
	ifstream dynamics ("./data/dynamics.txt");
	ifstream filter_matrix ("./data/Polyphase_Filter.txt");
	read_signal(station_data_1, num, I1, Q1);
        read_signal(station_data_2, num, I2, Q2);
	read_frequency(frequency_1, h_PHI0_1, h_FLO_1);
	read_frequency(frequency_2, h_PHI0_2, h_FLO_2);
	read_dynamics(dynamics, h_dyn_a, h_dyn_b, h_dyn_c);
	read_polyphase_matrix(filter_matrix, h_F);

	//matrix F check
	cout<< "Matrice filtro polifase F(3,11) = " << h_F[2*64 +10] <<endl;

	//complex signal num2
	vector< complex<float> > s2;
	for (int i=0; i<N; i++)
	{
		s2.push_back( complex<float> (I2[i], Q2[i]) );
	}
	
	
	//----------
	clock_t t1;
	t1 = clock();
	
	// grid and block selection
	dim3 block(128);
	dim3 grid(128);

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

	
	

	clock_t t2;
	t2 = clock();
	//allocate memory on the host	
	vector<float> I_comb;
	vector<float> Q_comb;
	I_comb.reserve(na);
	Q_comb.reserve(na);
	vector<float> I_rot;
	vector<float> Q_rot;
	I_rot.reserve(na);
	Q_rot.reserve(na);
	vector<float> I_int;
	vector<float> Q_int;
	I_int.reserve(na);
	Q_int.reserve(na);
	float w1, w2;
	w1 = 1;
	w2 = 1;


	float *  i1_array, * q1_array, * i2_array,* q2_array; 
	
        

	
        cudaMallocHost( (void**) &i1_array, num*sizeof(float));
        cudaMallocHost( (void**) &i2_array, num*sizeof(float));
        cudaMallocHost( (void**) &q1_array, num*sizeof(float));
        cudaMallocHost( (void**) &q2_array, num*sizeof(float));

	for (int i=0; i<num; i++)
	{
		i1_array[i] = I1[i];
		
		i2_array[i] = I2[i];
		q1_array[i] = Q1[i];
		q2_array[i] = Q2[i];
	}
       	

	clock_t t3;
	t3 = clock();

	//copy var from host to device

	gpuErrchk( cudaMemcpy( d_I1, i1_array, num*sizeof(float), cudaMemcpyHostToDevice) );
	gpuErrchk( cudaMemcpy( d_I2, i2_array, num*sizeof(float), cudaMemcpyHostToDevice) );
	gpuErrchk( cudaMemcpy( d_Q1, q1_array, num*sizeof(float), cudaMemcpyHostToDevice) );
	gpuErrchk( cudaMemcpy( d_Q2, q2_array, num*sizeof(float), cudaMemcpyHostToDevice) );
	//gpuErrchk( cudaMemcpy( d_I1, I1.data(), num*sizeof(float), cudaMemcpyHostToDevice) );
	//gpuErrchk( cudaMemcpy( d_Q1, Q1.data(), num*sizeof(float), cudaMemcpyHostToDevice) );
	//gpuErrchk( cudaMemcpy( d_I2, I2.data(), num*sizeof(float), cudaMemcpyHostToDevice) );
	//gpuErrchk( cudaMemcpy( d_Q2, Q2.data(), num*sizeof(float), cudaMemcpyHostToDevice) );
	gpuErrchk( cudaMemcpy( d_w1, &w1, sizeof(float), cudaMemcpyHostToDevice));
	gpuErrchk( cudaMemcpy( d_w2, &w2, sizeof(float), cudaMemcpyHostToDevice));

	//copy into constant memory 
	cudaMemcpyToSymbol(dyn_a, h_dyn_a.data(), sec*sizeof(double));
	cudaMemcpyToSymbol(dyn_b, h_dyn_b.data(), sec*sizeof(double));
	cudaMemcpyToSymbol(dyn_c, h_dyn_c.data(), sec*sizeof(double));
	cudaMemcpyToSymbol(PHI0_1, h_PHI0_1.data(), sec*sizeof(double));
	cudaMemcpyToSymbol(PHI0_2 ,h_PHI0_2.data(), sec*sizeof(double));
	cudaMemcpyToSymbol(FLO_1 ,h_FLO_1.data(), sec*sizeof(double));
	cudaMemcpyToSymbol(FLO_2 ,h_FLO_2.data(), sec*sizeof(double));
	cudaMemcpyToSymbol(F ,h_F, 128*64*sizeof(float));
	
	
	

	//-----------
	clock_t t4;
	t4 = clock(); 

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
	clock_t t5;
	t5 = clock();
	
	//copy results from device to host 
	gpuErrchk( cudaMemcpy( I_comb.data(), d_I_comb, na*sizeof(float), cudaMemcpyDeviceToHost) );
	gpuErrchk( cudaMemcpy( Q_comb.data(), d_Q_comb, na*sizeof(float), cudaMemcpyDeviceToHost) );
	gpuErrchk( cudaMemcpy( I_rot.data(), d_i_rot, na*sizeof(float), cudaMemcpyDeviceToHost) );
	gpuErrchk( cudaMemcpy( Q_rot.data(), d_q_rot, na*sizeof(float), cudaMemcpyDeviceToHost) );

	gpuErrchk( cudaMemcpy( I_int.data(), d_i_int, na*sizeof(float), cudaMemcpyDeviceToHost) );
	gpuErrchk( cudaMemcpy( Q_int.data(), d_q_int, na*sizeof(float), cudaMemcpyDeviceToHost) );
	
	clock_t t6;
	t6= clock();
	//device reset 
	cudaDeviceReset();
	
	//free device memory
	cudaFree(d_I_comb);
	cudaFree(d_Q_comb);
	cudaFree(d_i_rot);
	cudaFree(d_q_rot);
	cudaFree(d_i_int);
	cudaFree(d_q_int);

	//-----------
	//clock_t t4;
	//t4 = clock();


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
	
	//-------------
	clock_t t7;
	t7 = clock();
	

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
	
	// cpu combination
	clock_t cpu_start, cpu_stop;
	cpu_start = clock();
	vector< complex<float> > cpu_comb;
	cpu_comb.reserve(na);
	for (int i=0; i<na; i++)
	{
		cpu_comb.push_back( complex<float> ( (I1[i]+I2[i]), (Q1[i]+Q2[i])) );
	}
	cpu_stop = clock();

	//cpu fringe rotation
	vector< complex<float> > s_rot;
	fringe_rotation( s2, s_rot);
	//check 
	bool success = true;
	for (int i=0; i<na; i++)
	{
		if ( s_rot[i] != gpu_s_rot[i] )
		{
			printf( " ERRORE! indice %d \n  ", i );
			//cout << "segale ruotato con cpu = " << s_rot[i] <<"\n";
			//cout<< "errore = " << s_rot[i] - gpu_s_rot[i] <<"\n"; 
			success = false;
			break;
		}
	} 
	if (success)
	{
		printf(" fringe rotation works! \n ");
	}

	

	//check 
        success = true;
	for (int i=0; i<na; i++)
	{
		if ( cpu_comb[i] != gpu_comb[i] )
		{
			printf( " ERRORE! indice %d \n  ", i );
			cout<<" gpu =  \n"<< gpu_comb[i];
			
			success = false;
			break;
		}
	} 
	if (success)
	{
		printf(" combination  works! \n ");
	}

	
	printf(" lettura  = %f ms  \n", double((t1-t0)*1000/((CLOCKS_PER_SEC)))); 
	
	printf(" inizialization  = %f ms \n ", double((t2-t1)*1000/((CLOCKS_PER_SEC)))); 
	printf(" host vectors  = %f ms \n", double((t3-t2)*1000/((CLOCKS_PER_SEC)))); 

	printf(" host to device  = %f ms \n", double((t4-t3)*1000/((CLOCKS_PER_SEC)))); 
	printf(" kernel time  = %f  ms \n ", double((t5-t4)*1000/((CLOCKS_PER_SEC)))); 
	printf(" device to host  = %f ms \n ", double((t6-t5)*1000/((CLOCKS_PER_SEC)))); 
	printf(" no cuda  = %f ms \n ", double((t7-t6)*1000/((CLOCKS_PER_SEC)))); 
	return 0;

}
