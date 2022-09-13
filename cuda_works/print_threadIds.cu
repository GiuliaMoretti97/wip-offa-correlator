#include "cuda_runtime.h"
#include "device_launch_parameters.h"
#include <stdio.h>

__global__ void print_threadIds()
{
	// print the thread index in the 3D 
	printf("threadIds.x = %d , threadIds.y = %d , threadIds.z = %d \n ", threadIdx.x, threadIdx.y, threadIdx.z);

}

int main ()
{       

	// make a grid of 256 threads 
	int nx, ny;
	nx = 16;
	ny = 16; 
        
	// threads are distributed into 4 blocks in a grid 2x2
	dim3 block(8,8); //each block is 8x8=16
	dim3 grid( nx/block.x, ny/block.y); //blocks are disposed 2x2 

	// cal kernel function
	print_threadIds <<< grid, block >>> ();
	
	cudaDeviceSynchronize();

	cudaDeviceReset();

	return 0;

}
