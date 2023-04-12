// correlator_utils.h for SSC
 
// ---------- Includes ---------- 

#include "module_SSC.h"

// ---------- Number of Threads for OpenMP --------------------------------------------------------------------------------------------------------

const int nthreads = 16;
//const int nthreads = 1;

// ---------- Constant definition ----------------------------------------------------------------------------------------------------------------

const complex<double> img (0,1);	//complex unit
const double pi = 3.141592653589793;    //pi
const double Qf[4] = {2,2,20,20};	//quantization factor 2bit,3bit,4bit,8bit

// ---------------------------------------------------- PATH to INPUTS files ------------------------------------------------------------------------
	
class PATHS
	{
		public:
		string path_to_s1_file;		//bitstream_1
		string path_to_s2_file;		//bitstream_2
		string path_to_dyn_file;	//file_FD
	};


// ------------------------------------------------------------------------------------------------------------------------------------------------
// ---------- Read Functions 

int read_input_path(ifstream& input_path_file, PATHS &paths);

// ---------- Cross correlation use Functions 

int standard_deviation(vector<float> &v, int start, int end, double &sigma);

int cross_correlation(int nthreads, int &ampcorr, vector<float> &s1, vector<float> &s2, int start, int end,  vector<double> &CC, vector<int> &nc);

int autocorrelation(vector<float> &v, int start, int end, double &ac);

// ---------- auxiliary functions

int pack_function(int nbits, vector<unsigned int> &packed_data, vector<int> &sig);

int unpack_function(int nbits, vector<unsigned int> &packed_data, vector<int> &sig);

int symbolData_quantize(vector<float> &sig, int nbits, vector<int> &sig_quantized);

int evaluate_START(FD fd, BitStream sig, int bL);

int subchunk_organization(double corr_time, double f, int process_length, int &subchunk_length, int &num_subchunks);

int sign(float x);

