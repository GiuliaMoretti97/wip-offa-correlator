// correlator_utils.h for SSC
 
// ---------- Includes ---------- 

#include "module_SSC.h"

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
		string path_to_s1_file;		//bitstream_1
		string path_to_s2_file;		//bitstream_2
		string path_to_dyn_file;	//file_FD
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

int standard_deviation(vector<float> &v, int start, int end, double &sigma);

int cross_correlation(int nthreads, int &ampcorr, vector<float> &s1, vector<float> &s2, int start, int end,  vector<double> &CC, vector<int> &nc);

int autocorrelation(vector<float> &v, int start, int end, double &ac);

// ---------- auxiliary functions


int pack_function(int nbits, vector<unsigned int> &packed_data, vector<int> &sig);
int unpack_function(int nbits, vector<unsigned int> &packed_data, vector<int> &sig);

int symbolData_quantize(vector<float> &sig, double Qf, int nbits, vector<int> &sig_quantized);

int evaluate_START(FD fd, BitStream sig, int bL);

int subchunk_organization(double corr_time, double f, int process_length, int &subchunk_length, int &num_subchunks);

int sign(float x);

//int weighted_sum(complex<double> w1, complex<double> w2, vector< complex<float> > &s1, vector< complex<float> > &s2, int start, int end, vector< complex<float> > &s_comb);

//int check_pesi(double ac_1, double ac_2, complex<double> C12, complex<double> r12, complex<double> r21, PowerData &low, PowerData &high);

