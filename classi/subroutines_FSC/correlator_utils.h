#pragma once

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

using namespace std;
// ---------- Includes ---------- 

#include "module_FSC.h"

// ---------- Number of Threads for OpenMP --------------------------------------------------------------------------------------------------------

const int nthreads = 4;

// ---------- Constant definition ----------------------------------------------------------------------------------------------------------------

const complex<double> img (0,1);	//complex unit
const double pi = 3.141592653589793;    //pi


// ---------------------------------------------------- PATH to INPUTS files ------------------------------------------------------------------------
	
class PATHS
	{
		public:
		string path_to_i1_file;
		string path_to_q1_file;
		string path_to_i2_file;
		string path_to_q2_file;
		string path_to_dyn_file;
		string path_to_phi1_file;
		string path_to_phi2_file;
		string path_to_pf_file;
	};

// --------------------------------------------------------------------------------------------------------------------------------------------------

struct PowerData {
	double n1; 		//noise power of s1
	double n2; 		//noise power of s2
	double p1; 		//power of s1
	double p2; 		//power of s2
	complex<double> w1;	//w1
	complex<double> w2;	//w2
	double r1c;		//cross correlation coeff of s1 wrt (w1*s1+w2*s2)
	};

//--------------------------------------------------------- FUNCTIONS DECLARATIONS -------------------------------------------------------------------

// ---------- Cross correlation use Functions 

int standard_deviation( vector< complex<float> >  &v, int start, int end, complex<double> &sigma);

int cross_correlation(int nthreads, int &ampcorr, vector< complex<float> > &s1, vector< complex<float> > &s2, int start, int end,  vector< complex<double> > &CC, vector<int> &nc);
int correlate_sign_vs_sigal(int nthreads, int &ampcorr, vector< complex<float> > &s1, vector< complex<float> > &s2, int start, int end,  vector< complex<double> > &CC, vector<int> &nc);


int parabolic_fitting(vector<double> &cc, vector<int> &t, double &max_value, double &max_time);

int autocorrelation(vector< complex<float> > &v, int start, int end, double &ac);

// ---------- FFT use functions 
#ifndef closestPow2_H
#define closestPow2_H
int closestPow2(int N_in, long int &N_out);
#endif

#ifndef FFT_H
#define FFT_H
int fft_rec(int I, vector< complex<float> > &v, long int N);
int fft(int I, vector< complex<float> > v, long int N, vector< complex<float> > &v_out);
#endif

// ---------- weights utils 

struct SNR_reference 
{
	public:
	double min_1;
	double min_2;
	double max_1;
	double max_2;
};

double rho_ii(double pn, double x);

double rho_ij(double pnj, double xi, double xj);

double Ratio(double x1, double x2);

//int weights_2bit(SNR_reference snr_ref, double ac1, double ac2, double p11, double p22, double p12, double p21, double &SNR_1, double &SNR_2, double &Pn_1, double &Pn_2);

int weights_2bit(double min_1, double max_1, double min_2, double max_2, double ac1, double ac2, double p11, double p22, double p12, double p21, double &SNR_1, double &SNR_2, double &Pn_1, double &Pn_2);

int weights_8bit(double SNR_min, double ac1, double ac2, double p11, double p22, double p12, double p21, double &SNR_1, double &SNR_2, double &Pn_1, double &Pn_2);

// ---------- auxiliary functions

int cmplxData_quantize(vector< complex<float> > &sig, complex<double> sigma, int nbits, vector< complex<int8_t> >  &sig_quantized);
int repeat_quantize(int start, int end, vector< complex<float> > &sig, complex<double> sigma, int nbits, vector< complex<float> >  &sig_quantized);

int sign( float x );
