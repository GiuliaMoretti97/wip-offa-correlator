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
#include <stdio.h>
using namespace std;

#define N 40000000 // 40MHz 

//kernel
__global__ void sum_sig(double * v1, double * v2, double * v_comb )
{
	int tid = threadIdx.x + blockIdx.x*blockDim.x;
	while (tid < N)
	{
		v_comb[tid] = (v1[tid] + v2[tid])/2 ;

		//printf(" tid = %d \n ", tid);

		tid += blockDim.x*gridDim.x;
	}
}


//read station signals
int read_signal(ifstream& station_data, int num, vector<double> &i, vector<double> &q)
{
	if (station_data.is_open())
	{ 
          std::cout<<"File aperto \n";
	  string line, element;
	  double value;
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
			  { i.push_back(value);}
		          else 
			  {q.push_back(value);}
			  k++;
			  }	
		
		ss_line.clear();
		counter++;                
	        }
	}		
	return 0;
}

int main()
{
	int num = 40000000 ;
	vector<double> I1, I2, Q1, Q2;
	ifstream station_data_1 ("station1_new40.txt");
	ifstream station_data_2 ("station2_new40.txt");
	read_signal(station_data_1, num, I1, Q1);
        read_signal(station_data_2, num, I2, Q2);
	
	//----------
	clock_t t1;
	t1 = clock();

	// grid and block selection
	dim3 block(1024);
	dim3 grid(128);
	// size in byte of the vectors
	int size = num*sizeof(double);

	//declare device varaibles
	double *d_I1, *d_Q1;
	double *d_I2, *d_Q2;
	double *d_I_comb, *d_Q_comb;

	//allocate memory on the device
	gpuErrchk( cudaMalloc( (void**) &d_I1, size) );
	gpuErrchk( cudaMalloc( (void**) &d_Q1, size) );
	gpuErrchk( cudaMalloc( (void**) &d_I2, size) );
	gpuErrchk( cudaMalloc( (void**) &d_Q2, size) );
	gpuErrchk( cudaMalloc( (void**) &d_I_comb, size) );
	gpuErrchk( cudaMalloc( (void**) &d_Q_comb, size) );

	//allocate memory on the host	
	vector<double> I_comb;
	vector<double> Q_comb;
	I_comb.reserve(num);
	Q_comb.reserve(num);

	//copy var from host to device
	gpuErrchk( cudaMemcpy( d_I1, I1.data(), size, cudaMemcpyHostToDevice) );
	gpuErrchk( cudaMemcpy( d_Q1, Q1.data(), size, cudaMemcpyHostToDevice) );
	gpuErrchk( cudaMemcpy( d_I2, I2.data(), size, cudaMemcpyHostToDevice) );
	gpuErrchk( cudaMemcpy( d_Q2, Q2.data(), size, cudaMemcpyHostToDevice) );
	
	//-----------
	clock_t t2;
	t2 = clock(); 

	//kernel call + synch + free memory 
	// in phase combination
	sum_sig <<< grid, block >>> (d_I1, d_I2, d_I_comb);
	cudaDeviceSynchronize();
	cudaFree(d_I1);
	cudaFree(d_I2);
	// in quadrature combination
	sum_sig <<< grid, block >>> (d_Q1, d_Q2, d_Q_comb);
	cudaDeviceSynchronize();
	cudaFree(d_Q1);
	cudaFree(d_Q2);

	//----------
	clock_t t3;
	t3 = clock();
	
	//copy results from device to host 
	gpuErrchk( cudaMemcpy( I_comb.data(), d_I_comb, size, cudaMemcpyDeviceToHost) );
	gpuErrchk( cudaMemcpy( Q_comb.data(), d_Q_comb, size, cudaMemcpyDeviceToHost) );

	//device resset 
	cudaDeviceReset();
	
	//free device memory
	cudaFree(d_I_comb);
	cudaFree(d_Q_comb);
	
	//-----------
	clock_t t4;
	t4 = clock();

	//create vector of the combined signal from gpu results  	
	vector< complex<double> > gpu_comb;
	gpu_comb.reserve(num);
	for (int i=0; i<num; i++)
	{
		gpu_comb.push_back( complex<double> (I_comb[i], Q_comb[i]) );

	}	
	
	//-------------
	clock_t t5;
	t5 = clock();


	// cpu combination
	clock_t cpu_start, cpu_stop;
	cpu_start = clock();
	vector< complex<double> > cpu_comb;
	cpu_comb.reserve(num);
	for (int i=0; i<num; i++)
	{
		cpu_comb.push_back( complex<double> ( (I1[i]+I2[i])/2, (Q1[i]+Q2[i])/2) );
	}
	cpu_stop = clock();

	//check 
	bool success = true;
	for (int i=0; i<N; i++)
	{
		if ( cpu_comb[i] != gpu_comb[i] )
		{
			printf( " ERRORE! indice %d \n  ", i );
			success = false;
		}
	} 
	if (success)
	{
		printf(" it works! \n ");
	}

	// Time printing 
	printf( " Initial memory allocation and variable declaration time = %e s \n ", (double)((double)(t2-t1)/CLOCKS_PER_SEC));
	printf( " Combination time  with GPU (kernel call) = %e s \n", (double)((double)(t3-t2)/CLOCKS_PER_SEC));
	printf( " Transfer combined signal from device to host time = %e s \n", (double)((double)(t4-t3)/CLOCKS_PER_SEC));
	printf( " Create complex vector time %e s \n", (double)((double)(t5-t4)/CLOCKS_PER_SEC));
	printf( " Combinazione segnali su CPU = %e s \n", (double)((double)(cpu_stop-cpu_start)/CLOCKS_PER_SEC));

	return 0;
}



