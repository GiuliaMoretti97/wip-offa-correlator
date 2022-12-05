// i nomi delle classi iniziano con la maiuscola
//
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
#include <Eigen/Dense>
#include <ctime>
#include <omp.h>
#include <chrono>

using namespace std;


// settings class
struct Settings {
	double t_corr;
	int correlation_shifts;
	double weights_update_rate;
	double correlation_update_rate;
	double buffer_time;
	double tau_pre;
	double w1_pre;
	double w2_pre;

};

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
	enum station;
	vector<float> samples;
	double T0;
	double symbol_rate;
	double N0;
	vector<int> dem_lock_status;
	
	//input-output
	double EsN0;
	int bitsign;
	

};

//subchunk class
class Subchunk {
	public:
	//input
	Signal * signal_1;
       	Signal * signal_2;
	Settings * set;
	//double dt_reg;
	int start;
	int end;
	int isubchunk;
	FD * fd;
	bool correlate_TF;
	bool update_w_TF;

	//input-outpu
	double w1;
	double w2;
	double delay_res;
	
	//output
	vector<double> AP_delay;
	Signal * signal_c;
	double EsN01;
	double EsN02;
	double EsN0c;
	double sigma1;
	double sigma2;
	double sigmaC;

	//methods
	int compute_delay();
	int signalsAlignment();
	int combination();
	int computeSNRs();
	int weightsUpdate();

};

//SSC class
class SSC {
	public:
	int ichunk;
	Signal signal_1;
	Signal signal_2;
	Signal buffer_1;
	Signal buffer_2;
	FD fd;
	Settings settings;

	Subchunk subchunk;
	Signal signal_c;

	//metodi (da controllare) 
	void set_signals(); 
	void merge_buffers();
	int initSubChunks();
	int processSubChunks();
	int RunCorrelation();
	int getCombinedSignal(); //output: obj CombinedSignal --> che classe?
	int getAncillaryData(vector<double> h_EsN01, vector<double> h_EsN02,  vector<double> h_EsN0c,  vector<double> h_time_res, /*vector<double> h_maxcorr*/ );


};


