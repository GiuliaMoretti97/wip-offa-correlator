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
#include <omp.h>
#include <chrono>

using Eigen::MatrixXf;
using Eigen::VectorXf;
using namespace std;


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
//read signal file
int read_signal(ifstream& station_data, int num, vector<float> &i, vector<float> &q);
//create complex signal from I and Q 
int complex_signal(int num, vector<float> &i, vector<float> &q, vector< complex<float> > &complex_signal);

//read dynamics file 
int read_dynamics(ifstream& dynamics_data, double *dyn_a, double *dyn_b, double *dyn_c);
//read frequency file
int read_frequency(ifstream& frequency_data, vector<double> &PHI0, vector<double> &FLO);

//read PF matrix and store into a vector
int read_polyphase_filter_matrix(ifstream& PF_data, vector<float> &Fvec); 
//filter 
int polyphase_filter(int num, double fc, int tot, vector<float> &Fvec, double tau_clock, vector<double> &dyn, vector< complex<float> > &s_ing, vector<  complex<float> > &s_out);
//fringe rotation
int fringe_rotation(int num, double tau_clock, vector<double> &dyn, vector<double> &ff, vector< complex<float> > &s, vector< complex <float> > &s_rot); 

//standard deviation assuming mean=0
int standard_deviation( vector< complex<float> >  &v, complex<float> &sigma);

//determinant 3x3
int Determinant( MatrixXf A, float &Det );
//parabolic fitting
int parabolic_fitting(vector<float> &cc, vector<int> &t, float &max_value, float &max_time);

//combination
int combination(vector< complex<float> > &s1, vector< complex<float> > &s2, float &w1, float &w2, vector< complex<float> > &combined_signal);

//cross correlation
int cross_correlation(int nthreads, int &ampcorr, vector< complex<float> > &s1, vector< complex<float> > &s2, complex<float> &sigma1, complex<float> &sigma2,  vector< complex<float> > &CC, vector<int> &nc);
//autocorrelation
int auto_correlation(vector< complex<float> > &s, float &ac);


