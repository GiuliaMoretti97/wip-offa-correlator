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
// nb --> ho dovuto usare malloc() per sig1 e sig2 altrimenti non riesco a usarli fuori dal kernel
//piccola ottimizzazione matematica per diminuire i tempi del kernel

#define N  40000000 // 40MHz sampling rate
#define NA  39000000 //campioni che uso per il filtro 
#define sec 1
#define eps pow(10,-16) //eps
int span = NA; //da modificare per 3ms 
int num = N; //num of samples 
int na = NA; //used num of sample 
float N01= pow(10, -30.11298/10); //noise spectrum station1
int block_dim = 128;
int grid_dim = 128;

__constant__ double dyn_a[sec], dyn_b[sec], dyn_c[sec];
__constant__ double PHI0_1[sec], FLO_1[sec], PHI0_2[sec], FLO_2[sec];
__device__ float F[128*64];


//-----kernel-------------------------------------------------------------------------------------------------------------------------
// INPUTS --> i1, i2, q1, q2, w1, w2
// OUTPUTS --> i_comb, q_comb, i_rot, q_roti, i_int, q_int, delta_phi
__global__ void signals(float * i1, float * i2, float * q1, float * q2,  float * w1, float * w2, float * i_comb, float * q_comb, float * i_rot, float * q_rot, float * i_int, float * q_int, double * delta_phi)
{
		
	double  pi=3.141592653589793; //pi greco (NON MODIFICARE)

	int tid = threadIdx.x + blockIdx.x*blockDim.x;
	double t[NA];
	double delay[NA];
	int intsamp[NA];
	double frac_delay[NA];
	int row[NA];
	__shared__ float auxF[64];


	while (tid < NA)
	{
		t[tid] = (double) tid/N; //t sample
		delay[tid] = dyn_a[0]*(t[tid]*t[tid]) + dyn_b[0]*t[tid] + dyn_c[0]; //delay
		intsamp[tid] = floor((double)delay[tid]*N);
		frac_delay[tid] = ((double)delay[tid]*N) - intsamp[tid];

		row[tid] = round(frac_delay[tid]*128);

		//delta_phi[tid] = (FLO_2[0] - FLO_1[0])*t[tid];
		delta_phi[tid] = PHI0_2[0] - PHI0_1[0] + (2*pi*(FLO_2[0] - FLO_1[0])*t[tid]) + 2*pi*FLO_2[0]*(delay[tid]);
		//printf("phase = %f ", delta_phi[tid]);
			
		for (int i=0; i<64; i++)
		{
			auxF[i] = F[64*row[tid]+63-i];
		}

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
					i_term +=  i2[tid+intsamp[tid]-31+col]*(auxF[col]);
					q_term +=  q2[tid+intsamp[tid]-31+col]*(auxF[col]);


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
		data.close();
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
				{
					phi0[ind] = e;
				}
				else
				{	
					fLO[ind] = e;
				}
				k++;
           	        	
			}
		ss_line.clear();

		 ind++;
        	}
		data.close();
	}

	else
	{
		cout<<"file fasi e frq NON aperto \n";
	}	
    return 0;

}



//read dynamics file
int read_dynamics(ifstream& dynamics_data, double * dyn_a, double * dyn_b, double * dyn_c)
{
	if (dynamics_data.is_open())
	{
		cout<<"\n dynamics file aperto \n ";
		string line;
		double value;
		stringstream ss_line;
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
				if ( k == 2 )
				{ dyn_c[row]= value; }
				
				k++;
			}

			ss_line.clear();

			row++;
		}	

	}

	else
	{
		cout<<"dynamics file NON aperto \n";
	}
return 0;
}


//read polyphase filter matrix
int read_polyphase_matrix(ifstream& PF_data, float * F)
{
	if (PF_data.is_open())
	{
		cout<<"Matrice del filtro polifase aperta \n";
	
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
	}
	else
	{
		cout<<"Matrice filtro polifase NON aperta \n";
	}
	return 0;
}


//cross correlation
int cross_correlation(int ampcorr, float *i1, float *q1, float *i2, float *q2, complex<float> sigma1, complex<float> sigma2, complex<float> *CC)
{
	int L = NA - (2*ampcorr);
	for (int i=0; i<(2*ampcorr+1); i++)
	{ 	
		complex<float> c=0;
		for (int j=0; j<L; j++)
		{
			int s1_ind = j+ampcorr;
			int s2_ind = j+i;
			complex<float> s1 (i1[s1_ind], q1[s1_ind]);
			complex<float> s2 (i2[s2_ind], -q2[s2_ind]);
			c += s1*s2/((float)L*sigma1*conj(sigma2));
		}
		CC[i] = c;
	}

		
	return 0;
}		  


//Determinant 3nt Determinant( MatrixXf A, double &Det )
int Determinant( vector<float> &M, float &Det )
{
	float detM11= M[4]*M[8]-M[5]*M[7];
	float detM12= M[3]*M[8]-M[5]*M[6];
	float detM13= M[3]*M[7]-M[4]*M[6];

	Det = M[0]*detM11 - M[1]*detM12 + M[2]*detM13;
	
	cout << "det = " << Det <<"\n";

	return 0;
}

//parabolic interpolation
int parabolic_fitting(vector<float> &cc, vector<int> &t, float &max_value, float &max_time)
{	
	vector<float> A;
       	vector<float> B;
	A.reserve(9);
	B.reserve(3);
		
	for (int i=0; i<9; i++)
	{
		A.push_back(0);
	}
	for (int i=0; i<3; i++)
	{
		B.push_back(0);
	}

	int n=t.size();

	A[0]=float(n);
        for (int j=0; j<n; j++)
        {
        	A[1] += (float)t[j];
        	A[2] += (float)t[j]*t[j];
        	A[5] += (float)t[j]*t[j]*t[j];
        	A[8] += (float)t[j]*t[j]*t[j]*t[j];
        	B[0] += cc[j];
        	B[1] += cc[j]*(float)t[j];
        	B[2] += cc[j]*(float)t[j]*t[j];
        }
	A[3] = A[1];
	A[4] = A[2];
	A[6] = A[2];
	A[7] = A[5];
	
	vector<float> A1, A2, A3;
	A1.resize(9);
	A2.resize(9);
	A3.resize(9);
	for (int j=0; j<9; j++)
	{
		A1[j]=A[j];
		A2[j]=A[j];
		A3[j]=A[j];
	}

        for (int j=0; j<3; j++)
        {
        	A1[j*3+0]= B[j];
        	A2[j*3+1]= B[j];
        	A3[j*3+2]= B[j];
        }

	float dA, dA1, dA2, dA3;
	Determinant(A, dA);
	Determinant(A1, dA1);
	Determinant(A2, dA2);
	Determinant(A3, dA3);

	float c = dA1/dA;
	float b = dA2/dA;
	float a = dA3/dA;

	max_time = -b/(2*a);
	max_value = a*max_time*max_time + b*max_time + c;

	return 0;
}




//autocorrelation function
int auto_correlation(float * i, float * q, float &ac)
{
ac = 0;
	for (int k=0; k<na; k++)
	{
	complex<float> s (i[k],q[k]);
	ac+=  real(s*conj(s))/na ;
	} 
return 0;
}

//standard deviation
int standard_deviation(float * v, float &sigma)
{	
	//assume mean=0

	float sum = 0;
	for (int i=0; i<span; i++)
	{
		sum += v[i]*v[i];
	}
	sigma = sqrt(sum/span);
	
	return 0;
}

int max_element(vector<float> &v, float &max, int &max_ind)
{
	max = v[0];
	printf("******%d", (int)v.size());
	for (int i=1; i<v.size(); i++)
	{
		if ( v[i] > max)
		{
			max = v[i];
			max_ind = i;
		}	
	}
	return 0;
}



// main -----------------------------------------------------------------------------------------------------------------------------------
int main()
{

	//print info sul codice
	printf("\n --- INFO GENERALI ---\n"); 
	printf("elaborazione di un secondo di dati  con CUDA --> polyphase filter + fringe rotation + combination \n"	
	"polyphase filter senza uso di shared memory (conv. semplice) \n"
	"uso di array (non vectors) \n" 
        "uso di cudaMallocHost() e malloc()  \n ");
	printf("piccola ottimizzazione matematica per diminuire i tempi del kernel \n \n");
        printf("fc = %d \n", num);
	printf("sec = %d \n",sec);
	printf("num campioni usati = %d \n", na);
	printf("correlation span = %d \n ", span);
	printf("threads in a block  = %d , blocks in a grid = %d \n", block_dim, grid_dim);
	printf("kernel \n  INPUTS --> i1, i2, q1, q2, w1, w2 \n  OUTPUTS --> i_comb, q_comb, i_rot, q_roti, i_int, q_int, delta_phi \n");  

	

	//clock_t t0;
	//t0=clock();
	cudaEvent_t t0, t1, t2, t3, t4, t5, t6, t7, t8, t9;
	cudaEventCreate(&t0);
	cudaEventCreate(&t1);
	cudaEventCreate(&t2);
	cudaEventCreate(&t3);
	cudaEventCreate(&t4);
	cudaEventCreate(&t5);
	cudaEventCreate(&t6);
	cudaEventCreate(&t7);
	cudaEventCreate(&t8);
	cudaEventCreate(&t9);
	

	cudaEventRecord(t0,0);

	//allocate memory on the host for inputs 
	float *I1, *Q1, *I2, *Q2; 
	I1 = (float*) malloc( num*sizeof(float));
	I2 = (float*) malloc( num*sizeof(float));
	Q1 = (float*) malloc( num*sizeof(float));
	Q2 = (float*) malloc( num*sizeof(float));
	double h_PHI0_1[sec];
	double h_PHI0_2[sec];
	double h_FLO_1[sec];
	double h_FLO_2[sec];
	cudaMallocHost( (void**) &h_PHI0_1, sec*sizeof(double));
	cudaMallocHost( (void**) &h_PHI0_2, sec*sizeof(double));
	cudaMallocHost( (void**) &h_FLO_1, sec*sizeof(double));
	cudaMallocHost( (void**) &h_FLO_2, sec*sizeof(double));
	double h_dyn_a[sec];
	double h_dyn_b[sec];
	double h_dyn_c[sec];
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
	double *Delta_Phi = (double*) malloc(na*sizeof(double));

	float w1, w2;
	w1 = 0.5;
	w2 = 0.5; 

	
	cudaEventRecord(t1,0);
	cudaEventSynchronize(t1); 

	float t01;
	cudaEventElapsedTime(&t01, t0, t1);
	
	// reading input files 
	ifstream station_data_1 ("./data/station1_new40.txt");
	ifstream station_data_2 ("./data/station2_new40.txt");
	ifstream frequency_1 ("./data/LOfrequency1.txt");
	ifstream frequency_2 ("./data/LOfrequency2.txt");
	ifstream dynamics ("./data/dynamics.txt");
	ifstream filter_matrix ("./data/filtro.txt");
	
	printf("Inizio lettura input \n");
	read_signal_file(station_data_1, I1, Q1);
        read_signal_file(station_data_2, I2, Q2);
	read_polyphase_matrix(filter_matrix, h_F);
	read_dynamics(dynamics, h_dyn_a, h_dyn_b, h_dyn_c);
	read_frequency(frequency_1, h_PHI0_1, h_FLO_1);
	read_frequency(frequency_2, h_PHI0_2, h_FLO_2);
	printf("Finita lettura input \n");

	
	//----------
	cudaEventRecord(t2,0);
	cudaEventSynchronize(t2); 

	float t12;
	cudaEventElapsedTime(&t12, t1, t2);
	
	// grid and block selection
	dim3 block(block_dim);
	dim3 grid(grid_dim);

	//declare device varaibles
	float *d_I1, *d_Q1, *d_I2, *d_Q2;
	float *d_I_comb, *d_Q_comb;
	float *d_w1, *d_w2;
	float *d_i_rot, *d_q_rot;
	float *d_i_int, *d_q_int;
	double *d_delta_phi;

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
	gpuErrchk( cudaMalloc( (void**) &d_delta_phi, na*sizeof(double)) );


	//---	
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
        cudaEventRecord(t4,0);
	cudaEventSynchronize(t4); 
	float t34;
 	cudaEventElapsedTime(&t34, t3, t4);

	//kernel interpolation + fringe rotation + combination  
	signals <<< grid, block >>> (d_I1, d_I2, d_Q1, d_Q2, d_w1, d_w2, d_I_comb, d_Q_comb, d_i_rot, d_q_rot, d_i_int, d_q_int, d_delta_phi);
	cudaDeviceSynchronize();

	//cuda free
	cudaFree(d_I1);
	cudaFree(d_I2);
	cudaFree(d_Q1);
	cudaFree(d_Q2);
	cudaFree(d_w1);
	cudaFree(d_w2);

	//----------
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
	gpuErrchk( cudaMemcpy( Delta_Phi, d_delta_phi, na*sizeof(double), cudaMemcpyDeviceToHost) );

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
	

        cudaEventRecord(t7,0);
	cudaEventSynchronize(t7); 
	//--------------------- correlator in CPU ----------------------------------------------------
	//operazioni su span  ms di dati
	
	/*
	//correlazione su 50ms di dati
	int span = 50*num/1000;
	float *i1_corr = (float*)malloc(span*sizeof(float));
	float *i2_corr = (float*)malloc(span*sizeof(float));
	float *q1_corr = (float*)malloc(span*sizeof(float));
	float *q2_corr = (float*)malloc(span*sizeof(float));
	for (int sample=0; sample<span; sample++)
	{
		i1_corr[sample]=(I1[sample]);
		q1_corr[sample]=(Q1[sample]);
		i2_corr[sample]=(I_rot[sample]);
		q2_corr[sample]=(Q_rot[sample]);

	}
	*/
	//sigma
	float sigma_i1, sigma_i2, sigma_q1, sigma_q2;	
	standard_deviation(I1, sigma_i1);
	standard_deviation(Q1, sigma_q1);
	standard_deviation(I_rot, sigma_i2);
	standard_deviation(Q_rot, sigma_q2);
	complex<float> sigma_1 ( sigma_i1, sigma_q1 );	
	complex<float> sigma_2 ( sigma_i2, sigma_q2 );	
		
	//cross correlation
	int ampcorr = 6;
	int lc = 2*ampcorr+1;
	complex<float> * CC = (complex<float>*) malloc( lc*sizeof(complex<float>));
	cross_correlation(ampcorr, I1, Q1, I_rot, Q_rot, sigma_1, sigma_2, CC);
	
	vector<float> CC_norm;
	CC_norm.reserve(lc);
	vector<int> cc_points;
	cc_points.reserve(lc);
	//parabolic fitting of the correlation function
	for (int i=0; i<lc; i++)
	{ 
		CC_norm.push_back(sqrt(norm(CC[i])));
		cc_points.push_back(-ampcorr+i);

	}
	
	float max_value;
	int max_ind;
	max_element(CC_norm, max_value, max_ind);

	cout<< "massimi non interpolati = " <<max_value <<" a " <<max_ind <<endl;
	vector<int> maxCC_inds;
	vector<float> cc_pf;
	vector<int> time_pf;
	for (int i=0; i<lc; i++)
	{
		if (CC_norm[i] >=  max_value/2)
		{
			maxCC_inds.push_back(i); //indici che rispettano la condizione
		}

	}
	for (int i=maxCC_inds[0]; i <= maxCC_inds[maxCC_inds.size()-1]; i++)
        {
        	cc_pf.push_back(CC_norm[i]);
        	time_pf.push_back(cc_points[i]);
        }

	//check
	printf("punti che vado a interpolare con la parabola\n");
	for (int i=0; i<cc_pf.size(); i++)
	{
		printf("%f at %d \n",cc_pf[i],time_pf[i]);
	}


	float max_CC, tau_max;
	parabolic_fitting(cc_pf, time_pf, max_CC, tau_max);
	

        cudaEventRecord(t8,0);
	cudaEventSynchronize(t8); 
	
	float t78;
	cudaEventElapsedTime(&t78, t7, t8);

	//autocorrelation
	float ac1, ac2, ac_comb;
	auto_correlation(I1, Q1, ac1);
	auto_correlation(I_rot, Q_rot, ac2);
	auto_correlation(I_comb, Q_comb, ac_comb);


	//calcolo dei pesi
	float N1=(float)N01*num;
	float SNR1,SNR2,SNR_comb;
	float P1 = ac1- N1;
	float A1=sqrt(P1);
	SNR1=P1/N1;
	float aux=SNR1/(1+SNR1);
	SNR2 = (pow(max_value,2))/(aux-(pow(max_value,2)));
	float N2=ac2/(1+SNR2);
	float P2=SNR2*N2;
	float A2=sqrt(P2);
	float Ncomb = (pow(w1,2))*N1 + (pow(w2,2))*N2;
	float Pcomb = ac_comb - Ncomb;
	SNR_comb = Pcomb/Ncomb;
	//weigths
	w1=A1/norm(sigma_1);
	w2=A2/norm(sigma_2);
	//gains
	float gain_1 = SNR_comb/SNR1;
	float gain_2 = SNR_comb/SNR2;
	
	
        cudaEventRecord(t9,0);
	cudaEventSynchronize(t9); 


	float t89;
	cudaEventElapsedTime(&t89, t8, t9);



	cudaEventDestroy(t7);
	cudaEventDestroy(t8);
	cudaEventDestroy(t9);

	//--------------------- check results------------------------------------------------------
	//create vector of the combined signal from gpu results
	vector< complex<float> > cpu_sig1;
	vector< complex<float> > cpu_sig2;
	cpu_sig1.reserve(na);	
	cpu_sig2.reserve(na);	
	vector< complex<float> > gpu_comb;
	gpu_comb.reserve(na);
	vector< complex<float> > gpu_s_rot;
	gpu_s_rot.reserve(na);
	vector< complex<float> > gpu_s_int;
	gpu_s_int.reserve(na);
	for (int i=0; i<na; i++)
	{	
		cpu_sig1.push_back( complex<float> (I1[i], Q1[i]) );
		cpu_sig2.push_back( complex<float> (I2[i], Q2[i]) );
		gpu_comb.push_back( complex<float> (I_comb[i], Q_comb[i]) );
		gpu_s_rot.push_back( complex<float> (I_rot[i], Q_rot[i]));
		gpu_s_int.push_back( complex<float> (I_int[i], Q_int[i]));

	}
	// ---------- FILE SOLUZIONI --------------------------------------------------------------
	/*
	//file del segnale num2 solo interpolato con filtro polifase
	ofstream s2_int ("./output_data/to_check/s2_int.txt");
	for (int i=0; i<na; i++)
	{
		string line1 = to_string(I_int[i]);
		string line2 = to_string(Q_int[i]);
		s2_int <<" " <<line1 <<"     " <<line2 <<"\n";
	}
	//file del segnale num2 allineato
	ofstream s2_new ("./output_data/to_check/s2_new.txt");
	for (int i=0; i<na; i++)
	{
		string line1 = to_string(I_rot[i]);
		string line2 = to_string(Q_rot[i]);
		s2_new <<" " <<line1 <<"     " <<line2 <<"\n";
	}
	//file del segnale combinato
	ofstream s_comb ("./output_data/to_check/s_comb.txt");
	for (int i=0; i<na; i++)
	{
		string line1 = to_string(I_comb[i]);
		string line2 = to_string(Q_comb[i]);
		s_comb <<" " <<line1 <<"     " <<line2 <<"\n";
	}
	//file phase
	ofstream phase_file ("./output_data/to_check/delta_phi.txt");
	for (int i=0; i<na; i++)
	{
		string line = to_string(Delta_Phi[i]);
		phase_file << line <<"\n";
	}
	*/

	// ---------- PRINT -----------------------------------------------------------------------------
	printf("\n --- RISULTATI ---\n");
	//signal 1 check
	cout<< "signal num 1 = " <<endl;
	for (int i=0; i<10; i++)
	{
		cout<< cpu_sig1[i] <<"\n";
	}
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
	//sigma check
	cout<<" sigma_1 = " << sigma_1 <<endl;
      	cout<<" sigma_2 = " << sigma_2 <<endl;	
	
	//cross correlation check
	cout<<"cross correlation coefficient = " <<endl;
	for (int i=0; i<(2*ampcorr+1); i++)
	{
		cout<< CC[i] <<" at index " <<cc_points[i] <<" norm = " <<CC_norm[i]  <<"\n";
	}
	//cc max chec
	cout<< "max CC = " <<max_CC <<" , tau_max = " <<tau_max*(1000000000/num) << " ms "<<endl;
	//autocorrelation coeff
	cout<< "ac1 = " << ac1 <<endl;
	cout<< "ac2 = " << ac2 <<endl;
	cout<< "ac_comb = " <<ac_comb <<endl;
	//pesi
	cout<< "w1 = " <<w1 <<" , w2 = " <<w2 <<endl;
	//SNR
	cout<< "SNR_1 = " <<SNR1 <<endl;
	cout<< "SNR_2 = " <<SNR2 <<endl;
	cout<< "SNR_comb = " <<SNR_comb <<endl;
	//gain
	cout<< " gain_1 = " <<10*log10(gain_1) <<" dB " <<endl;
	cout<< " gain_2 = " <<10*log10(gain_2) <<" dB " <<endl;


	



	printf(" \n--- TEMPI DI ESECUZIONE ---\n"); 
	printf(" inizialization with host input allocation  = %.6f \n", double(t01));
	printf(" read input files  = %.6f ms \n ", double(t12)); 
	printf(" allocate memory on the host for input and output  = %.6f ms \n", double(t23)); 
	printf(" host to device and constant memory = %.6f ms \n", double(t34)); 
	printf(" kernel time  = %.6f  ms \n ", double(t45)); 
	printf(" device to host  = %.6f ms \n ", double(t56));
	printf(" correlation on 50 ms of data (no cuda) = %.6f \n", double(t78));
	printf(" autocorrelation and w1 w2 (no cuda) = %.6f \n", double(t89));
	printf(" total time = %.6f ms \n", double(t_tot)); 

		
	
	return 0;
	

}
