// i nomi delle classi iniziano con la maiuscola
//
// da definire: 
// 	enum station (SIgnal)
//	enum modulation_scheme (Signal)
//	enum FSCtyppe (FSC)
//	class fd (?)
//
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

using namespace std;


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

int read_input_path(ifstream& input_path_file, PATHS &paths);
int read_2byte_vect(ifstream& input_file, vector<char> &v);
int read_dynamics(ifstream& dynamics_file, vector<double> &dt0, vector<double> &d0, vector<double> &d1, vector<double> &d2);
int read_phase(ifstream& phase_file, vector<double> &LOt0, vector< vector<double> > &PLO);
int read_polyphase_filter_matrix(ifstream& PF_data, vector<float> &Fvec);

// settings class
class Settings {
	public:
	vector<float>  C_polyphase;
	double t_corr;
	double filter_bw;
	double pll_bw;
	int correlation_shifts;
	double weights_update_rate;
	double correlation_update_rate;
	double buffer_time;
	double tau_pre;
	double phi_pre;
	double w1_pre;
	double w2_pre;

};

//FD class (ipotesi)
class FD {
	public:
	vector<double> t0;
	vector<double> d0;
	vector<double> d1;
	vector<double> d2;
};


//signal class
class Signal{
	public:
	//input
	char station_id;
	enum station
       	{
		Malargue, Cebreros, NewNorcia
       	};
	vector< complex<float> > samples;
	double Fsampling;
	double T0;
	vector< vector<double> > phaseLO_polynomial;
	vector<double> phaseLO_T0;
	double nominal_frequency;
	enum modulation_scheme 
	{
		bho1, bho2
	};
	double modulation_index;
	double subcarrier_frequency;
	double symbol_rate;
	double N0;
	
	//input-output
	double SNR;
	vector<double> pll_phase;
	vector< complex<float> > samples_interpolated;
	vector< complex<float> > samples_rotated;
	vector< complex<float> > fft_filtered;
	vector< complex<float> > samples_stopped;
	
	//methods
	int autocorrelate(vector <complex<float> > &s, double &ac);
	int pll();
	int filter();
	

};

//subchunk class
class Subchunk {
	public:
	//input
	Signal * signal_1;
       	Signal * signal_2;
	Settings * set;
	double dt_reg;
	int start;
	int end;
	int isubchunk;
	FD * fd;
	bool correlate_TF;
	bool update_w_TF;

	//input-outpu
	double w1;
	double w2;
	double phase_res;
	double delay_res;
	
	//output
	vector<double> AP_delay;
	Signal * signal_c;
	double SNR1;
	double SNR2;
	double SNRc;
	double amp1;
	double amp2;
	double N1;
	double N2;
	double maxcorr;

	//methods
	int compute_delay();
	int timeInterpolation();
	int fringeRotation();
	int signalsAlignment();
	int combination();
	int tauphaseUpdate();
	int computeSNRs();
	int weightsUpdate();

};

//FSC class
class FSC {
	public:
	enum FSCtype
	{	
		standard, filtered
	};
	int ichunk;
	Signal signal_1;
	Signal signal_2;
	Signal buffer_1;
	Signal buffer_2;
	FD  fd;
	Settings set;
	double dt_reg;

	Subchunk subchunk;
	Signal signal_c;

	//metodi (da controllare) 
	int set_signals(Signal &new_signal_1, Signal &new_signal_2, FD &new_fd, int i); 
	int merge_buffers();
	int initSubChunks();
	int processSubChunks();
	int RunCorrelation(Signal &new_signal_1, Signal &new_signal_2, FD &new_fd, int ichunk);
	int getCombinedSignal( ); //output: obj CombinedSignal --> che classe?
	int getAncillaryData(vector<double> h_SNR1, vector<double> h_SNR2,  vector<double> h_SNRc,  vector<double> h_time_res,  vector<double> h_phase_res,  vector<double> h_maxcorr );


};


