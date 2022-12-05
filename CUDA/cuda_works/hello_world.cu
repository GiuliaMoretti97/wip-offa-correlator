 
#include "cuda_runtime.h"
#include "device_launch_parameters.h"
#include <stdio.h>

// device code (GPU)
__global__ void kernel ()
{ 
	printf(" Hello CUDA  World ! \n");
}
// host code (CPU)
int main ()
{
	
	int nx, ny, nz;
	nx = 10; //number of threads in x dimention
	ny = 2;  //number of trheads in y dimention
	nz = 1;

	dim3 block(5,1,1); //signle block has threads disposed 5x1x1 in (x,y,z) space
	dim3 grid(nx/block.x, ny/block.y, nz/block.z); //grid dispositon 2x2 
        

	kernel <<< grid , block >>> ();
	
	// guaranties host code to wait o this point 
	cudaDeviceSynchronize();
        
	// we have to copy the results from kernel back to the host but here we just wuant to print so we can just reset 
	cudaDeviceReset();

	return 0;
}

