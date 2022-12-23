#include <iostream>
#include <cmath>
#include <fstream>
#include <string>
#include <cstring>
#include <sstream>
#include <vector>
#include <complex>
#include <algorithm>
#include <omp.h>
#include <chrono>
using namespace std;
int main()
{
	double x; // samples/chunk
	double y; // samples/subchunk
	double t_corr = 0.05; //s

	double fc = 40000000; //Hz

	x = fc;
	y = t_corr*fc +1;
	
	double N = double(x/y) - floor(double(x/y));
	printf(" %.16f \n", N );
	while ( (x/y) - floor(x/y) != 0 )
	{
		y = y+1;
	}
		


	printf("y = %f \n", y);
       return 0;
}
