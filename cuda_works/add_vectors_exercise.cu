#include <cmath>
#include "cuda_runtime.h"
#include "device_launch_parameters.h"
#include <stdio.h>

#define N 10 //number of elements in a vector 

//device
__global__ void add_vectors(int * a, int * b, int *c)
{
	int tid; //thread index 
	for (tid=0; tid<N; tid++)
	{
		c[tid] = a[tid] + b[tid];
	}
}

//host
int main()
{
	int  c[N]; //host copies
	int *d_a, *d_b, *d_c; //decive copies

	int size = N*sizeof(int);

	//allocate space in device for a,b,c
	cudaMalloc( (void**)&d_a, size);
        cudaMalloc( (void**)&d_b, size);
	cudaMalloc( (void**)&d_c, size);
	
	//set inputs
	int a[N] = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10};
	int b[N] = {1, 1, 1, 1, 1, 1, 1, 1, 1, 1};
	
	// copy a and b to the GPU
	cudaMemcpy(d_a, a, size, cudaMemcpyHostToDevice);
	cudaMemcpy(d_b, b, size, cudaMemcpyHostToDevice);
	
	//call kernel
	add_vectors <<<N,1>>> (d_a, d_b, d_c);

	//copy c from GPU to CPU
	cudaMemcpy(c, d_c, size, cudaMemcpyDeviceToHost);

	//display results
	for (int i=0; i<N; i++)
	{
		printf(" %d + %d = %d \n", a[i], b[i], c[i]);
	}

	//fre GPU memory
	cudaFree(d_a);
	cudaFree(d_b);
	cudaFree(d_c);
	
	return 0;



}
