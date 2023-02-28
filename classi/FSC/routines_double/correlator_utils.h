
// ---------- Includes ---------- 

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


// ---------- Number of Threads for OpenMP --------------------------------------------------------------------------------------------------------

//const int nthreads = 16;
const int nthreads = 1;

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

// ---------- Read Functions 

int read_input_path(ifstream& input_path_file, PATHS &paths);
int read_2byte_vect(ifstream& input_file, vector<int> &v);
int read_dynamics(ifstream& dynamics_file, vector<double> &dt0, vector<double> &d0, vector<double> &d1, vector<double> &d2);
int read_phase(ifstream& phase_file, vector<double> &LOt0, vector< vector<double> > &PLO);
int read_polyphase_filter_matrix(ifstream& PF_data, vector<float> &Fvec);

// ---------- Cross correlation use Functions 

int standard_deviation( vector< complex<float> >  &v, int start, int end, complex<double> &sigma);

int cross_correlation(int nthreads, int &ampcorr, vector< complex<float> > &s1, vector< complex<float> > &s2, int start, int end,  vector< complex<double> > &CC, vector<int> &nc);

int parabolic_fitting(vector<double> &cc, vector<int> &t, double &max_value, double &max_time);

int Det3x3 (vector<double> &A, double &Det);

int max_element(vector<float> &v, double &max, int &max_ind);

int autocorrelation(vector< complex<float> > &v, int start, int end, double &ac);

// ---------- FFT use functions 

int closestPow2(int N_in, int &N_out);

int fft_rec(vector< complex<float> > &v, int N);

int fft(vector< complex<float> > v, int N, vector< complex<float> > &v_out);

// ---------- auxiliary functions

int subchunk_organization(int ichunk, int SL, double buffer_time, double f, double corr_time, int &START, int &STOP, int &subchunk_length, int &num_subchunks);

int weighted_sum(complex<double> w1, complex<double> w2, vector< complex<float> > &s1, vector< complex<float> > &s2, int start, int end, vector< complex<float> > &s_comb);

int check_pesi(double ac_1, double ac_2, complex<double> C12, complex<double> r12, complex<double> r21, PowerData &low, PowerData &high);

