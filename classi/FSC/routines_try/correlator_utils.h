
// ---------- Includes ---------- 

#include "utils.h"
#include "module_FSC.h"

// ---------- Number of Threads for OpenMP --------------------------------------------------------------------------------------------------------

const int nthreads = 16;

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

// ---------- weights utils 

double rho_ii(double pn, double x);

double rho_ij(double pnj, double xi, double xj);

double Ratio(double x1, double x2);

int weights_2bit(double ac1, double ac2, double p11, double p22, double p12, double p21, double &SNR_1, double &SNR_2, double &Pn_1, double &Pn_2);

int weights_8bit(double ac1, double ac2, double p11, double p22, double p12, double p21, double &SNR_1, double &SNR_2, double &Pn_1, double &Pn_2);

// ---------- auxiliary functions


int unpack_function(int nbits, vector<unsigned int> &packed_samples, vector< complex<int> > &unpacked_samples);

int cmplxData_unpacker(int nbits, vector<unsigned int> &packed_sig, vector< complex<float> > &sig );

int cmplxData_packer(int nbits, vector< complex<int> > &sig, vector<unsigned int> &packed_data);

int cmplxData_quantize(vector< complex<float> > &sig, complex<double> sigma, int nbits, vector< complex<int> >  &sig_quantized);

int cmplxData_unpacker(DataFlow &input_data_flow, vector< complex<float> > &sig );

int evaluate_START(FD fd, Signal sig, int bL);

int subchunk_organization(double corr_time, double f, int process_length, int &subchunk_length, int &num_subchunks);

int weighted_sum(complex<double> w1, complex<double> w2, vector< complex<float> > &s1, vector< complex<float> > &s2, int start, int end, vector< complex<float> > &s_comb);

int check_pesi(double ac_1, double ac_2, complex<double> C12, complex<double> r12, complex<double> r21, PowerData &low, PowerData &high);

int sign( float x );
