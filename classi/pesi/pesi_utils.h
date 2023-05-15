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
#include <bitset>
#include <math.h>

using namespace std;

const double pi = 3.141592653589793;    //pi


int cross_correlation(int nthreads, int &ampcorr, vector< complex<float> > &s1, vector< complex<float> > &s2, int start, int end,  vector< complex<double> > &CC, vector<int> &nc);

int autocorrelation(vector< complex<float> > &v, int start, int end, double &ac);

int sign(float x);

double rho_ii(double pn, double x);

double rho_ij(double pn, double x1, double x2);

double Ratio(double x1, double x2);

int function_pesi(double ac1, double ac2, double p11, double p22, double p12, double p21, double &SNR_1, double &SNR_2, double &Pn_1, double &Pn_2);

int weights_8bit(double ac1, double ac2, double p11, double p22, double p12, double p21, double &SNR_1, double &SNR_2, double &Pn_1, double &Pn_2);
int weights_2bit(double ac1, double ac2, double p11, double p22, double p12, double p21, double &SNR_1, double &SNR_2, double &Pn_1, double &Pn_2);
