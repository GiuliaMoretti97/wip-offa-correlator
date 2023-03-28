#include <iostream>
#include <cmath>
#include <fstream>
#include <string>
#include <cstring>
#include <sstream>
#include <vector>
#include <complex>
#include <algorithm>
#include <ctime>
#include <omp.h>
#include <chrono>
#include <stdlib.h>
using namespace std;
#include <bitset> 
#include "./ReadFilesFunc/read_utils.h"

const double pi = 3.141592653589793;    //pi

double quantization_factor(int N, double EsN0, int k)
{

	double a1 = (pow(2.0,N-1)-1)/( sqrt(EsN0) + double(k)/sqrt(2.0) );
	double a2 = sqrt(1/pi)*exp(-EsN0) + sqrt(EsN0)*( erfc(-sqrt(EsN0)) - 1);
	double q = a1*a2;

	return q;
}
	

int main()
{
	
	int nbits = 2;
	int k = 6;

	vector<double> EsN0_dB;
	vector<double> EsN0;
	double value;
	value = 1;
	while (value <= 10)
	{
		EsN0_dB.push_back(value);
		EsN0.push_back(10*log10(value));
		value += 0.1;
	}
	
	vector<double> Q;
	Q.resize(EsN0.size());
	for (int i=0; i<EsN0.size(); i++)
	{
		Q[i] = quantization_factor(nbits, EsN0[i], k);
	}
	
	printf(" *** Es/N0 *** |*** Es/N0 (dB) *** | ***** Quantization Factor ***** |nbits = %d, k = %d \n \n", nbits, k);
	for (int i=0; i<EsN0.size(); i++)
	{
	printf("%.6f		%.6f 			%.6f			\n", EsN0[i], EsN0_dB[i], Q[i]);
	}
		
	return 0;

}
