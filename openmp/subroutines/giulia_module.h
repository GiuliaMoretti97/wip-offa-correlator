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

//read signal file
int read_signal(ifstream& station_data, int num, vector<double> &i, vector<double> &q);
//create complex signal from I and Q 
int complex_signal(int num, vector<double> &i, vector<double> &q, vector< complex<double> > &complex_signal);

//read dynamics file 
int read_dynamics(ifstream& dynamics_data, double *dyn_a, double *dyn_b, double *dyn_c);
//read frequency file
int read_frequency(ifstream& frequency_data, vector<double> &PHI0, vector<double> &FLO);

//read PF matrix and store into a vector
int read_polyphase_filter_matrix(ifstream& PF_data, vector<double> &Fvec); 
//filter 
int polyphase_filter(int num, double fc, int tot, vector<double> &Fvec, double tau_clock, vector<double> &dyn, vector< complex<double> > &s_ing, vector<  complex<double> > &s_out);
//fringe rotation
int fringe_rotation(int num, double tau_clock, vector<double> &dyn, vector<double> &ff, vector< complex<double> > &s, vector< complex <double> > &s_rot); 

//standard deviation assuming mean=0
int standard_deviation( vector< complex<double> >  &v, complex<double> &sigma);

//determinant 3x3
int Determinant( MatrixXf A, double &Det );
//parabolic fitting
int parabolic_fitting(vector<double> &cc, vector<double> &t, double &max_value, double &max_time);

//combination
int combination(vector< complex<double> > &s1, vector< complex<double> > &s2, double &w1, double &w2, vector< complex<double> > &combined_signal);

//cross correlation
int cross_correlation(int nthreads, int &ampcorr, vector< complex<double> > &s1, vector< complex<double> > &s2, complex<double> &sigma1, complex<double> &sigma2,  vector< complex<double> > &CC, vector<double> &nc);
//autocorrelation
int auto_correlation(vector< complex<double> > &s, double &ac);


