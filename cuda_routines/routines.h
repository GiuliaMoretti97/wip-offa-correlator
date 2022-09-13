
#include <iostream>
#include <cmath>
#include <fstream>
#include <string>
#include <cstring>
#include <sstream>
#include <vector>
#include <complex>

#include "cuda_runtime.h"
#include "device_launch_parameters.h"
#include "cuda_common.cuh"
#include "math.h"
#include <stdio.h>

using namespace std;
struct correlator_inputs{
	int numero_campioni;
	int numero_campioni_usati;
	int seconds;
	string path_to_s1;
	string path_to_s2;
	string path_to_dynamics;
	string path_to_F;
	string path_to_fr1;
	string path_to_fr2;
	} ;

int access_input(string &option, struct correlator_inputs &ci);

int read_bin_sig(ifstream& station_data, float * i, float * q);
int read_ASCII_sig(ifstream& station_data, float * i, float * q);

int max_element(vector<float> &v, float &max, int &max_ind);


int standard_deviation(int span, float * v, float &sigma);


int read_polyphase_matrix(ifstream& PF_data, float * F);

int read_dynamics(ifstream& dynamics_data, double *dyn_a, double *dyn_b, double *dyn_c);

int read_frequency( ifstream& data, double *phi0, double *fLO);

int cross_correlation(int span, int ampcorr, float *i1, float *q1, float *i2, float *q2, complex<float> sigma1, complex<float> sigma2, complex<float> *CC);

int Determinant( vector<float> &M, float &Det );
int parabolic_fitting(vector<float> &cc, vector<int> &t, float &max_value, float &max_time);
