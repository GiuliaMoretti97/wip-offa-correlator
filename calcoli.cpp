#include <cmath>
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
#include <stdlib.h>
using namespace std;


int main()
{
	long double pi = 3.141592653589793;
	long double W = 8410655488.000000;
	long double c0 = 0.0356400000000;
	long double c1 = 385463.95358;
	long double c2 = 17.0435000000;
	long double c3 = 0;
	
	double T0 = 27545.99999732570;
	long double t0 = 0.0;
	long double fs = 8000000;
	
	long double t[10];
	long double T[10];
	long double a[10];
	long double A[10];
	long double aux[10];

	for (int i = 0; i<10; i++)
	{
		t[i] =  double(i)/fs + t0;
		T[i] = 	double(i)/fs + T0;
		aux[i] = double(T[i] - T0);
		a[i] = W*t[i];
		A[i] = W*T[i];

		printf("t = %2.15Lf ,      T = %2.15Lf \n", t[i], T[i]);
		printf("aux [%d] = %2.15LF \n", i, aux[i]);

	}
	printf("check on delta T = %2.15Lf \n", (T[2] - T[1]));
	printf("check on delta t = %2.15Lf \n", t[2] - t[1]);
	return 0;

}
