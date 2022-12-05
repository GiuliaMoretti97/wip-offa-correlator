#include <cmath>
#include "cuda_runtime.h"
#include "device_launch_parameters.h"
#include <stdio.h>
#include "cuda_common.cuh"

#define N 128*33 //multiple of 128

//kernel
__global__ void add_long_vectors(int * a, int * b, int * c)
{	
	int tid = threadIdx.x + (blockIdx.x*blockDim.x); //threadIdx + offset
	while (tid < N)
	{

		c[tid] = a[tid] + b[tid];

		tid += blockDim.x*gridDim.x; //increment of the tot amount of threads 
	}

}

//host
int main()
{
	//define vectors for the host
	int a[N];
	int b[N];
	int c[N];

	//define vectors pointers for the device
	int * d_a;
	int * d_b;
	int * d_c;

	int size = N*sizeof(int);

	//allocate memory on GPU
	gpuErrchk(cudaMalloc((void**) &d_a, size));
	gpuErrchk(cudaMalloc((void**) &d_b, size));
	gpuErrchk(cudaMalloc((void**) &d_c, size));

	//fill the vectors a and b in the CPU
	for (int i=0; i<N; i++)
	{
		a[i] = i;
		b[i] = i*i;
	}

	//copy a and b in GPU memory
	gpuErrchk(cudaMemcpy( d_a, a, size, cudaMemcpyHostToDevice));
	gpuErrchk(cudaMemcpy( d_b, b, size, cudaMemcpyHostToDevice));

	//block and grid
	dim3 block(128); //one dimentional block of 128 threads (fixed)
	dim3 grid(128); //one dimentional grid of 128 blocks (fixed)

	//call kernel
	add_long_vectors <<< grid, block >>> ( d_a, d_b, d_c);
	cudaDeviceSynchronize();

	//copy c in CPU memory
	gpuErrchk(cudaMemcpy( c, d_c, size, cudaMemcpyDeviceToHost));

	//verify GPU did the work 
	bool success = true;
	for (int i=0; i<N; i++)
	{
		if ( a[i] + b[i] != c[i] )
		{
			printf( " ERRORE! %d + %d = %d \n ", a[i], b[i], c[i]);
			success = false;
		}
	} 
	if (success)
	{
		printf(" it works! ");
	}

	//free memory in GPU
	gpuErrchk(cudaFree(d_a));
	gpuErrchk(cudaFree(d_b));
	gpuErrchk(cudaFree(d_c));


	return 0;
}
