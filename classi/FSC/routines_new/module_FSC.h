// i nomi delle classi iniziano con la maiuscola
//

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
#include "TransferClasses.h"
using namespace std;

const int sec_per_day = 24*60*60;
const double day_per_year = 365.25;
const int nthreads = 16;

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

// -------------------------------------------------------- OUTPUT struct (check) -------------------------------------------------------------------

struct outputFSC 
	{	
		vector< complex<float> > combined_signal;
		vector<double> timetag;
		vector<double> maxCorr;
		vector<double> PhiRes;
		vector<double> TauRes;
		vector<double> SNR_1;
		vector<double> SNR_2;
		vector<double> SNR_C;

	};

//--------------------------------------------------------- FUNCTIONS DECLARATIONS -------------------------------------------------------------------

int read_input_path(ifstream& input_path_file, PATHS &paths);
int read_2byte_vect(ifstream& input_file, vector<int> &v);
int read_dynamics(ifstream& dynamics_file, vector<double> &dt0, vector<double> &d0, vector<double> &d1, vector<double> &d2);
int read_phase(ifstream& phase_file, vector<double> &LOt0, vector< vector<double> > &PLO);
int read_polyphase_filter_matrix(ifstream& PF_data, vector<float> &Fvec);

int standard_deviation( vector< complex<float> >  &v, int start, int end, complex<float> &sigma);
int cross_correlation(int nthreads, int &ampcorr, vector< complex<float> > &s1, vector< complex<float> > &s2, complex<float> &sigma1, complex<float> &sigma2, int start, int end,  vector< complex<float> > &CC, vector<int> &nc);
int parabolic_fitting(vector<float> &cc, vector<int> &t, float &max_value, float &max_time);
int Det3x3 (vector<float> &A, float &Det);
int max_element(vector<float> &v, float &max, int &max_ind);


//---------------------------------------------------------- CLASSES ----------------------------------------------------------------------------------

// settings class
class Settings {
	public:
	vector<float>  C_polyphase;
	double tau_pre;
	double phi_pre;
	double w1_pre;
	double w2_pre;

};

//FD class (ipotesi)
class FD {
	public:
	vector<double> T0;
	vector< vector<double> > polynomial;
};


enum Station {
	Malargue, Cebreros, NewNorcia };
//signal class
class Signal{
	public:
	//input
	char station_id;
	Station station;
	vector< complex<float> > samples;
	double Fsampling;
	double T0;
	vector< vector<double> > phaseLO_polynomial;
	vector<double> phaseLO_T0;
	double nominal_frequency;
	Modulation_Scheme modulation_scheme;
	double modulation_index;
	double subcarrier_frequency;
	double symbol_rate;
	double SN0;
	
	//input-output
	double SNR;
	vector<double> pll_phase;
	vector< complex<float> > samples_interpolated;
	vector< complex<float> > samples_rotated;
	vector< complex<float> > fft_filtered;
	vector< complex<float> > samples_stopped;
	vector<double> Phi;
	
	//methods
	int autocorrelate(int start, int end, float &ac);
	int pll();
	int filter();
	

};


//subchunk class
class Subchunk {
	public:
	Signal * signal_1;	//ptr
       	Signal * signal_2; 	//ptr
	InitObject * init; 	//ptr
	Settings * set;		//ptr
	FD * fd;                //ptr
	double dt_reg; //?
	int start;
	int end;
	int ichunk;
	bool correlate_TF;
	bool update_w_TF;
	bool save_monitor[6]; //[save_timetag, save_corr_info, save_snr, save_decframes, save_intdoppler, save_demlockstatus]

	double w1;
	double w2;
	double phase_res;
	double delay_res;
	
	vector<double> AP_delay;
	Signal * signal_c;	//ptr 
	double SNR_1;
	double SNR_2;
	double SNR_c;
	double amp1;
	double amp2;
	double N1;
	double N2;
	double maxcorr;

	int compute_delay();
	int timeInterpolation();
	int fringeRotation();
	int signalsAlignment();
	int combination();
	int tauphaseUpdate();
	int computeSNRs();
	int weightsUpdate();

};

enum FSCtype {
	standard, filtered
};

//FSC class
class FSC {
	public:
	FSCtype type;
	int ichunk;
	Signal signal_1;
	Signal signal_2;
	Signal buffer_1;
	Signal buffer_2;
	FD fd;
	FD fd_buffer;
	InitObject init;
	Settings set;

	Subchunk * subchunk; //array of objects Subchunks
	Signal signal_c;

	//metodi (da controllare) 
	int RUN(DataFlow &data_flow_1, DataFlow &data_flow_2, DataFlow  *&data_flow_c, MonitorObject *&monitoring);
	int set_signals(DataFlow &data_flow_1, DataFlow &data_flow_2); 
	int merge_buffers();
	int initSubChunks();
	int processSubChunks();
	int RunCorrelation(int nthreads, InitObject &init, Signal &new_signal_1, Signal &new_signal_2, FD &new_fd, int i);
	int getCombinedSignal(DataFlow * data_flow_c);
	int getMonitor(MonitorObject * monitoring);

};


