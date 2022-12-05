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

//-------------------------------------------------------------------------------------------------------------------------------------

int read_char_vect(ifstream& input_file, vector<char> &v);

//read 2byte file and store int a float vect
int read_2byte_vect(ifstream& input_file, vector<float> &v);
int read_2byte_buffer(ifstream& input_file, int &start, int &end,  vector<float> &v);

int read_real_phase(ifstream& phase_file, vector<double> &ft0, vector<double> &f0, vector<double> &ff, vector<double> &f1, vector<double> &f2, vector<double> &f3);
int read_real_dynamics(ifstream& dynamics_file, vector<double> &dt0, vector<double> &d0, vector<double> &d1, vector<double> &d2);

//polyphase_filter
int polyphase_filter(int cl, int now, int iter, double fc, int tot, vector<float> &Fvec, double tau_clock, vector<double> &dyn, vector< complex<float> > &s_ing, vector<  complex<float> > &s_out);


int polyphase_filter_pro(int plus, int cl, int now, int iter, double fc, int tot, vector<float> &Fvec, double tau_clock, vector<double> &dyn, vector< complex<float> > &s_ing, vector<  complex<float> > &s_out);


//fringe rotation
int fringe_rotation(int cl, int iter, int now, double fc, double phase_clock, vector<double> &dyn, vector<double> &f0_1, vector<double> &f0_2, vector<double> &ff_1, vector<double> &ff_2,  vector<double> &f1_1, vector<double> &f1_2, vector<double> &f2_1, vector<double> &f2_2, vector<double> &f3_1, vector<double> &f3_2, vector<double> &ft_1, vector<double> &ft_2, vector< complex<float> > &s, vector< complex<float> > &s_rot);


//read PF matrix and store into a vector
int read_polyphase_filter_matrix(ifstream& PF_data, vector<float> &Fvec); 

//standard deviation assuming mean=0
int standard_deviation( vector< complex<float> >  &v, complex<float> &sigma);

//determinant 3x3
int Determinant( MatrixXf A, float &Det );
//parabolic fitting
int parabolic_fitting(vector<float> &cc, vector<int> &t, float &max_value, float &max_time);

//combination
int combination(vector< complex<float> > &s1, vector< complex<float> > &s2, float &w1, float &w2, vector< complex<float> > &combined_signal);
//int combination_2(int start, int end, vector< complex<float> > &s1, vector< complex<float> > &s2, float &w1, float &w2, vector< complex<float> > &combined_signal);

//cross correlation
int cross_correlation(int nthreads, int &ampcorr, vector< complex<float> > &s1, vector< complex<float> > &s2, complex<float> &sigma1, complex<float> &sigma2,  vector< complex<float> > &CC, vector<int> &nc);
//autocorrelation
int auto_correlation(vector< complex<float> > &s, float &ac);


