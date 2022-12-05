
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

#define N  10

__global__ void somma ( double * a, double * b, double * c)
{
	int tid = threadIdx.x + (blockIdx.x*blockDim.x);
	while (tid <N)
	{
		c[tid] = a[tid] + b[tid];

		printf( " c = %f , ", c[tid] );
			
		
		tid += blockDim.x*gridDim.x;
	}
}

int main()
{
	//allocate cpu vectors
	vector<double> a, b, c;
	a.reserve(N);
	b.reserve(N);
	c.reserve(N);

	for (int i=0; i<N; i++)
	{
		a.push_back(1);
		b.push_back(i);
	}

	for (int i=0; i<N; i++)
	{
		cout<<" a = " << a[i] <<",";
		cout<<" b = " << b[i] <<",";
	}


	//allocat gpu vectors
	double *d_a, *d_b, *d_c;
	gpuErrchk( cudaMalloc( (void**) &d_a, N*sizeof(double) ) ) ;
	gpuErrchk( cudaMalloc( (void**) &d_b, N*sizeof(double) ) ) ;
	gpuErrchk( cudaMalloc( (void**) &d_c, N*sizeof(double) ) ) ;

	// copy a and b from host to device
	gpuErrchk( cudaMemcpy( d_a, &(a[0]), a.size()*sizeof(double), cudaMemcpyHostToDevice ) );
	gpuErrchk( cudaMemcpy( d_b, &(b[0]), b.size()*sizeof(double), cudaMemcpyHostToDevice ) );

	//grid and block
	dim3 block(10);
	dim3 grid(1);

	//kernel call
	somma <<< grid, block >>> (d_a, d_b, d_c);
	cudaDeviceSynchronize();

	//copy solution from device to host
	gpuErrchk( cudaMemcpy( c.data(), d_c, c.size()*sizeof(double), cudaMemcpyDeviceToHost ) );

	// free cuda memory
	cudaFree(d_a);
	cudaFree(d_b);
	cudaFree(d_c);
	
	//print results
	cout<<"Risulato a + b = \n";
	for (int i=0; i<N; i++)
	{
		cout<< c[i] <<",";
	}
		
	return 0;
}


