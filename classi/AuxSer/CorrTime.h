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

const double pi = 2.0*asin(1);    //pi
					

// Main ---------------------------------------------------------------------------------------------------------------
// INPUT
// 	double EsN0	[dB] of the combined signal
// 	double Rs	[sps] Symbol Rate
// 	double theta	[rad] modulation index
// 	double B	[Hz]  band
// OUTPUT
// 	double &T	[s] Correlation Time 
// 	double &Loss	[dB] losses (auxiliary output)

int CorrTime_compute(double EsN0, double Rs, double theta, double B, double &T, double &Loss);
// ---------------------------------------------------------------------------------------------------------------------

// Auxiliary function for Main -> CorrTime_compute() -------------------------------------------------------------------
double SNRcorr_compute(double SN0_1, double SN0_2, double theta, double Rs, double B, double T);
double findTcorr(double t);
//----------------------------------------------------------------------------------------------------------------------
