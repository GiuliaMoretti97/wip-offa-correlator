#include "cuda_runtime.h"
#include "device_launch_parameters.h"
#include "common_cuda.cuh"

#include <stdio.h> 
#include <iostream>
#include <cmath>
#include <fstream>
#include <string>
#include <cstring>
#include <sstream>
#include <vector>
#include <complex>
#include <algorithm>
#include <Eigen/Dense>
#include <ctime>

using namespace std;

__global__ void combine( vector< complex<double> > s1, vector< complex<double> > s2, double * w1, double * w2, vector< complex<double> > s_comb )
{
	int gid = threadIdx.x + (blockIdx.x*blockDim.x);

	while (gid < N)
	{
		s_comb.push_back( w1*s1(tid) + w2*s2(tid) );
	}

}
