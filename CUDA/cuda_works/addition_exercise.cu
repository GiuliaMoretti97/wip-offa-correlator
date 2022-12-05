#include <cmath>
#include "cuda_runtime.h"
#include "device_launch_parameters.h"
#include <stdio.h>



// kernel function that adds integers
// we pass pointers to integers --> add()  RUN ON THE DEVICE so a, b, c POINTS to DEVICE MEMORY.
__global__ void add ( int *a, int *b, int * c)
{
	*c = *a + *b;

}

// add() is called from the host

int main()
{
	// host copies for a,b,c
	int a, b, c; //int variables
	a = 2;
	b = 7;

	//device copies for a,b,c
	int *d_a, *d_b, *d_c; //pointers to int 
	
	int size = sizeof(int);

	//allocate space for device copies of a,b,c in GPU memory
        cudaMalloc( (void**)&d_a, size);
	cudaMalloc( (void**)&d_b, size);	
	cudaMalloc( (void**)&d_c, size);
	
	// (void**) = puntatore del puntaore --> &d_a indirizzo di memeoria dove è allocata d_a 
	/*The first argument is a pointer to the pointer you want to hold the address of the newly allocated 
	memory, and the second parameter is the size of the allocation you want to make */

	// copy inputs to device
	cudaMemcpy( d_a, &a, size, cudaMemcpyHostToDevice);
	cudaMemcpy( d_b, &b, size, cudaMemcpyHostToDevice);
	
	// launch kernel
	add <<<1, 1>>> (d_a, d_b, d_c);

	// copy results back to host
	cudaMemcpy(&c, d_c, size, cudaMemcpyDeviceToHost);
	
	//print
	printf("a + b = %d + %d = %d \n ",a, b, c);

	//clean
        cudaFree(d_a);
	cudaFree(d_b);	
	cudaFree(d_c);

	return 0;


}
