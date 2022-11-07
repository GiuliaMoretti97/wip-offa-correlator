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

/*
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

	*/
//--------------------------------------------------------------------------------------------------------------------------------------------------------
//read 2byte file and store int a float vect
int read_2byte_vect(ifstream& input_file, vector<float> &v);
int read_2byte_buffer(ifstream& input_file, int &start, int &end,  vector<float> &v);

int read_real_phase(ifstream& phase_file, vector<double> &ft0, vector<double> &f0, vector<double> &ff, vector<double> &f1, vector<double> &f2, vector<double> &f3);
int read_real_dynamics(ifstream& dynamics_file, vector<double> &dt0, vector<double> &d0, vector<double> &d1, vector<double> &d2);
//int dyn_fringe_rotation(int num, double tau_clock, vector<double> &dyn, vector<double> &ff_1, vector<double> &ff_2, vector< complex<float> > &s, vector< complex <float> > &s_rot);
int seq_cross_correlation(int &ampcorr, vector< complex<float> > &s1, vector< complex<float> > &s2, complex<float> &sigma1, complex<float> &sigma2,  vector< complex<float> > &CC, vector<int> &nc);


//int complete_fringe_rotation( int num, int iter, double fc, double phase_clock, vector<double> &dyn, vector<double> &f0_1, vector<double> &f0_2, vector<double> &f1_1, vector<double> &f1_2, vector<double> &f2_1, vector<double> &f2_2, vector<double> &f3_1, vector<double> &f3_2, vector<double> &ft_1, vector<double> &ft_2, vector< complex<float> > &s, vector< complex<float> > &s_rot   );



int try_polyphase_filter(int cl, int now, int iter, double fc, int tot, vector<float> &Fvec, double tau_clock, vector<double> &dyn, vector< complex<float> > &s_ing, vector<  complex<float> > &s_out);


int try_complete_fringe_rotation(int cl, int iter, int now, double fc, double phase_clock, vector<double> &dyn, vector<double> &f0_1, vector<double> &f0_2, vector<double> &ff_1, vector<double> &ff_2,  vector<double> &f1_1, vector<double> &f1_2, vector<double> &f2_1, vector<double> &f2_2, vector<double> &f3_1, vector<double> &f3_2, vector<double> &ft_1, vector<double> &ft_2, vector< complex<float> > &s, vector< complex<float> > &s_rot);



//--------------------------------------------------------------------------------------------------------------------------------------------------------
//read signal file

//int read_complex_signal(ifstream& station_data, vector<float> &i, vector<float> &q);

//int read_signal(ifstream& station_data, int num, vector<float> &i, vector<float> &q);
//create complex signal from I and Q 
//int complex_signal(int num, vector<float> &i, vector<float> &q, vector< complex<float> > &complex_signal);

//read dynamics file 
//int read_dynamics(ifstream& dynamics_data, double *dyn_a, double *dyn_b, double *dyn_c);
//read frequency file
//int read_frequency(ifstream& frequency_data, vector<double> &PHI0, vector<double> &FLO);

//read PF matrix and store into a vector
int read_polyphase_filter_matrix(ifstream& PF_data, vector<float> &Fvec); 
//filter 
//int polyphase_filter(int num, double fc, int tot, vector<float> &Fvec, double tau_clock, vector<double> &dyn, vector< complex<float> > &s_ing, vector<  complex<float> > &s_out);
//fringe rotation
//int fringe_rotation(int num, double tau_clock, vector<double> &dyn, vector<double> &ff, vector< complex<float> > &s, vector< complex <float> > &s_rot); 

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


