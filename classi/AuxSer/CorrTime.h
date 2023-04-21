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

const double pi = 3.141592653589793;    //pi

// ----------------------------------------------------------------------------------------------------------------------
double SNRcorr_compute(double SN0_1, double SN0_2, double theta, double Rs, double B, double T);
int CorrTime_compute(double EsN0, double Rs, double theta, double B, double &T, double &Loss);

