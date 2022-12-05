#include "cuda_runtime.h"
#include "device_launch_parameters.h"
#include <stdio.h>

#define N 64

/*Randomly inizialize 64 element array and pass it to device
  Launch a 3D grid with (4x4x4) blocks, each block with (2x2x2) threads
  Print */

//kernel
__global__ void kernel_ex2( array )	
{
	int block_size = blockDim.x*blockDim.y*blockDim.z;

}

//main
int main ()
{	
	//array on the host
	int h_array[N];
	//array on the device
	int * d_array;

	size = N*sizeof(int);

	//allocate memory on the device for the array
	cudaMalloc( (void**)&d_array, size);

	//generate a random 64 element array in the host
	for (int i=0; i<N; i++)
	{
		h_array[i] = i+1;
	}

	//copy the harray in device memory
	cudaMemcpy(d_array, h_array, size, cudaMemcpyHostToDevice);

	//block and grid 
	int nx = 4;
	int ny = 4;
	int nz = 4;
	dim3 block(2,2,2); 
	dim3 grid( nx/block.x, ny/block.y ,nz/block.z);

	//kernel call
	kernel_ex2 <<< grid, block >>> (d_array);
		

