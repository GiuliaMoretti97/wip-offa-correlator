#include <cmath>
#include "cuda_runtime.h"
#include "device_launch_parameters.h"
#include <stdio.h>

__global__ void print_warp_details()
{
	//global index
	int gid = threadIdx.x + (blockIdx.x*blockDim.x) +(blockIdx.y*blockDim.x*gridDim.x);

	//warp index
	int warp_id = threadIdx.x/32;

	//global block index
	int gbid = blockIdx.x + (blockIdx.y*gridDim.x);

	//print
	printf(" tid = %d , bid.x = %d, bid.y = %d , gid = %d , warp_id = %d, gbid = %d \n", threadIdx.x, blockIdx.x, blockIdx.y, gid, warp_id, gbid);

}

int main()
{
	dim3 block(42);
	dim3 grid(2,2);

	print_warp_details <<< grid, block >>> ();
	cudaDeviceSynchronize();

	cudaDeviceReset();

	return 0;
}
