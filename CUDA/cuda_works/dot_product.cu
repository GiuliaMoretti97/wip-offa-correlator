#include <cmath>
#include "cuda_runtime.h"
#include "device_launch_parameters.h"
#include <stdio.h>
#include "cuda_common.cuh"

// NON FUNZIONA

const int N=1024*33; //set length of vect
const int threadsPerBlock = 128; //set num of thread per block
const int blocksPerGrid = std::min( 32, (N+threadsPerBlock-1)/threadsPerBlock);

__global__ void dot_product( double * a, double * b, double * partial_c)
{
	//declare a variable in shared memory (size= threadsPerBlock)
	__shared__ double cache[threadsPerBlock];
	int cacheIndex = threadIdx.x;

	int tid = threadIdx.x + (blockDim.x*blockIdx.x);
	double tem = 0;
	while (tid<N)
	{
		tem += a[tid]*b[tid];
		tid += blockDim.x*gridDim.x;
	}

	//set the cache values
	cache[cacheIndex] = tem;

	// synchronize threads in this block
        __syncthreads();

	//now we have to sum all elements in cache 
	//we use reduction because we want to do this operation in parallel
	// threadsPerBlock must be a power of 2

	int i = blockDim.x/2;
 	while (i != 0) 
	{
 		
		if (cacheIndex < i)
		{
			cache[cacheIndex] += cache[cacheIndex + i];
		}
		__syncthreads();
	 	i /= 2;
 	}
	//__syncthreads();

	if (cacheIndex==0)
	{
		partial_c[threadIdx.x]=cache[0];
	}
}

int main()
{
	double *a, *b, *partial_c;
	double c;
	double *dev_a, *dev_b, *dev_partial_c;

	//allocate memory on CPU
	a = (double*)malloc(N*sizeof(double));
	b = (double*)malloc(N*sizeof(double));
	partial_c = (double*)malloc(blocksPerGrid*sizeof(double));

	//allocate memory on GPU
	gpuErrchk( cudaMalloc( (void**) &dev_a, N*sizeof(double)));
	gpuErrchk( cudaMalloc( (void**) &dev_b, N*sizeof(double)));
	gpuErrchk( cudaMalloc( (void**) &dev_partial_c, blocksPerGrid*sizeof(double)));

	//fil host vectors with data
	for (int i=0; i<N; i++)
	{
		a[i] = i;
		b[i] = 2*i;
	}
	
	//copy a and b to GPU memory
	gpuErrchk( cudaMemcpy( dev_a, a, N*sizeof(double), cudaMemcpyHostToDevice) );
	gpuErrchk( cudaMemcpy( dev_b, b, N*sizeof(double), cudaMemcpyHostToDevice) );

	//kernel call
	dot_product <<< blocksPerGrid, threadsPerBlock >>> (dev_a, dev_b, dev_partial_c);
	cudaDeviceSynchronize();

	//copy partial_c in the host
	gpuErrchk( cudaMemcpy( partial_c, dev_partial_c, blocksPerGrid*sizeof(double), cudaMemcpyDeviceToHost) );

	//finish to summ elements on the CPU
	c = 0;
	for (int i=0; i<blocksPerGrid; i++)
	{
		c += partial_c[i];
	}


	//free GPU memory
	cudaFree(dev_a);
	cudaFree(dev_b);
	cudaFree(dev_partial_c);

	//free CPU memory
	free(a);
	free(b);
	free(partial_c);
        
	printf(" N = %d \n", N);
	printf(" threadsPerBlock = %d \n", threadsPerBlock);
	printf(" blocksPerGrid = %d \n", blocksPerGrid);
	printf("Dot product result = %e ", c);

	return 0;
}


