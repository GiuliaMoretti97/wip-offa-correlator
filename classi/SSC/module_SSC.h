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
#include "TransferClasses.h"

using namespace std;


// settings class
struct Settings {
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
class BitStream {
	public:
	short int station_id;
	enum station;
	int nframes;
	vector<float> samples;
	double T0;
	double symbol_rate;
	vector<short int> dem_lock_status;
	
	vector<double> sigma;
	vector<double> EsN0;
	vector<short int> bitsig;
	

};

//subchunk class
class Subchunk {
	public:
	int ichunk;
	Signal * signal_1;
       	Signal * signal_2;
	InitObject init;
	Settings * set;
	//double dt_reg;
	int start;
	int end;
	FD * fd;
	bool correlate_TF;
	bool update_w_TF;

	double w1;
	double w2;
	double delay_res;
	
	vector<double> AP_delay;
	Signal * signal_c;
	double EsN0_1;
	double EsN0_2;
	double EsN0_c;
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
	int getMonitor(vector<double> h_EsN01, vector<double> h_EsN02,  vector<double> h_EsN0c,  vector<double> h_time_res, /*vector<double> h_maxcorr*/ );


};


