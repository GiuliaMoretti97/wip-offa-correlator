#include <cmath>
#include "cuda_runtime.h"
#include "device_launch_parameters.h"
#include <stdio.h>
#include "cuda_common.cuh"

// kernel that do not generate divergence warps
__global__ void no_divergent_code()
{
	//global index
	int gid = threadIdx.x + (blockIdx.x*blockDim.x);

	//warp index
	int warp_id = gid/32;	

	float a;
	float b;
	a = b = 0;
	
	// if/else statement with conditions on the warp_id
	if (warp_id % 2 == 0)
	{
		a = 100;
		b = 50;
	}
	else 
	{
		a = 200;
		b = 75;
	}
}

__global__ void divergent_code()
{
	//gloabl index
	int gid = threadIdx.x + (blockIdx.x*blockDim.x);

	float a;
	float b;
	a = b = 0;

	if (gid % 2 == 0)
	{
		a = 100.5;
		b = 50.5;
	}
	else
	{
		a = 200.5;
		b = 75.5;
	}
}

int main()
{
	printf("\n ----------  WARP DIVERGENCE EXAMPLE ---------- \n"); 
	int size = 1 << 22; //?

	dim3 block_size(128);
	dim3 grid_size( (size + block_size.x -1)/block_size.x );

	// no divergent
	no_divergent_code <<< grid_size, block_size >>> ();
	cudaDeviceSynchornize();

	//divergent 
	divergent_code <<< grid_size, block_size >>> ();
	cudaDeviceSynchronize();

	cudaDeviceReset();

	return 0;
}
