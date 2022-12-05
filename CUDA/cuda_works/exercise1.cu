#include "cuda_runtime.h"
#include "device_launch_parameters.h"
#include <stdio.h>

/* EXERCISE mum1
print values of threadIdx, blockIdx, gridDim variables for 3D grid which has 4 threads in all x,y,z dimentions 
and thread block size will be 2 threads in each dimentiona as well */

__global__ void print_details()
{

	printf(" thread index =  %d , %d , %d \n ", threadIdx.x, threadIdx.y, threadIdx.z);
	printf(" block index = %d , %d , %d \n " , blockIdx.x, blockIdx.y, blockIdx.z);
	printf( " grid dimention = %d , %d , %d \n ", gridDim.x, gridDim.y, gridDim.z);

}

int main()
{
	int nx, ny, nz;
	nx = 4;
	ny = 4;
	nz = 4;

	dim3 block( 2, 2, 2 );
	dim3 grid( nx/block.x, ny/block.y, nz/block.z);
        
	print_details <<< grid, block >>> ();

	cudaDeviceSynchronize();

	cudaDeviceReset();

	return 0;

}
