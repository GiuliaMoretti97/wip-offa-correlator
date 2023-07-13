// SSC_module
#pragma once
#include "utils.h"
#include "TimeTag_module.h"
#include "TransferClasses.h"
#include "outSSC.h"
 
// ---------- SSC classes ------------------------
// class Settings
// class FD
// enum Station
// class BitStream
// class Subchunk
// class SSC
// ----------------------------------------------


// settings class
struct Settings
{	
	int tau_pre = 0.0;
	double w1_pre = 0.5;
	double w2_pre = 0.5;

};

class FD 
{
	public:
	vector<double> T0;
	vector< vector<double> >  polynomial;
}; 

// Station
enum Station
{
        Malargue, Cebreros, NewNorcia
};

//signal class
class BitStream 
{
	public:
	short int station_id;
	Station station_name;
	int nframes;
	vector<float> samples;
	double T0;
	double symbol_rate;
	vector< vector<short int> > dem_lock_status;
	
	int buffer_offset = 0;			//not in the diagramm	
	vector<int> _framesize;			//not in the diagramm
	vector<float> samples_aligned;		//not in the diagramm
	vector<double> sigma;			
	vector<double>  EsN0;
	vector<short int> bitsign;
	

};

//subchunk class
class Subchunk 
{
	public:
	int ichunk;
	BitStream * signal_1;
	BitStream * signal_2;
	InitObject * init;
	Settings * set;
	int start;
	int end;
	FD * fd;
	bool correlate_TF;
	bool update_w_TF;
	bool save_monitor[6]; 
	//[0,1,2,3,4,5] =  //[save_timetag, save_corr_info, save_snr, save_decframes, save_intdoppler, save_demlockstatus]

	double w1;
	double w2;
	int delay_res;
	
	double maxcorr; 		//not in the diagramm
	vector<double> AP_delay;
	BitStream * signal_c;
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
class SSC 
{
	public:
	int ichunk = 0;
	BitStream signal_1;
	BitStream signal_2;
	BitStream buffer_1;
	BitStream buffer_2;
	FD fd;
	FD fd_buffer;
	Settings set;
	InitObject init;
	TimeTag time0;			//not in the diagramm

	vector<Subchunk> subchunk;
	BitStream signal_c;

	int RunCorrelation(DataFlow &data_flow_1, DataFlow &data_flow_2, DataFlow &data_flow_c, vector<MonitorObject> &monitoring);
	int set_signals(DataFlow &data_flow_1, DataFlow &data_flow_2); 
	int merge_buffers();
	int initSubChunks(int START, int STOP);
	int processSubChunks(int START, int STOP);
	int getCombinedSignal(int START, int STOP, DataFlow * data_flow_c); 
	int getMonitor(int START, int STOP, vector<MonitorObject> &monitoring);


};


