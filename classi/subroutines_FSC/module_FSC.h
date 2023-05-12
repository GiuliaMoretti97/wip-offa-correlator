#include "utils.h"
#include "TransferClasses.h"
#include "TimeTag_module.h"
#include "outFSC_module.h"

// ---------- FSC classes ------------------------
// class Settings
// class FD
// enum Station
// class Signal
// class Subchunk
// enum FSCtype
// class FSC
// ----------------------------------------------

// settings class
class Settings 
{
	public:
	vector<float>  C_polyphase;
	double tau_pre;
	double phi_pre;
	double w1_pre;
	double w2_pre;

};

//FD class
class FD 
{
	public:
	vector<double> T0;
	vector< vector<double> > polynomial;
};

// Station 
enum Station 
{
	Malargue, Cebreros, NewNorcia 
};

//signal class
class Signal
{
	public:
	//input
	char station_id;
	Station station;
	vector< complex<float> > samples;
	vector< complex<float> > x;				// not in the diagramm
	double Fsampling;
	double T0;
	vector< vector<double> > phaseLO_polynomial;
	vector<double> phaseLO_T0;
	double nominal_frequency;
	char modulation_scheme;
	double modulation_index;
	double subcarrier_frequency;
	double symbol_rate;
	double SN0;
	double wGT;						// not in the diagtram (weight by G/T)
	int buffer_offset = 0;					// not in the diagramm 
	
	//input-output
	double SNR;
	vector<double> pll_phase;
	vector< complex<float> > samples_interpolated;
	vector< complex<float> > samples_rotated;
	vector< complex<float> > fft_filtered;
	vector< complex<float> > samples_stopped;
	
	//methods
	int autocorrelate(int start, int end, double &ac);
	int pll();
	int filter(int start, int end, double band);
	

};


//subchunk class
class Subchunk 
{
	public:
	Signal * signal_1;	//ptr
       	Signal * signal_2; 	//ptr
	InitObject * init; 	//ptr
	Settings * set;		//ptr
	FD * fd;                //ptr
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
	complex<double> maxcorr_complex;	//not in the diagramm
	double Gain_1;				//not in the diagramm
	double Gain_2;				//not in the diagramm

	int compute_delay();
	int timeInterpolation();
	int fringeRotation();
	int signalsAlignment();
	int combination();
	int tauphaseUpdate();
	int filtered_tauphaseUpdate();
	int computeSNRs();
	int filtered_computeSNRs();
	int weightsUpdate();
	int stopSignals();
	int bandPassFilter();

};

// FSC type
enum FSCtype 
{
	standard, filtered
};

//FSC class
class FSC 
{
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
	TimeTag time0; //TimeTag0

	//Subchunk * subchunk; 		//array of objects Subchunks
	vector<Subchunk> subchunk; 
	Signal signal_c;

	int RUN(DataFlow &data_flow_1, DataFlow &data_flow_2, DataFlow &data_flow_c, MonitorObject *&monitoring);
	int set_signals(DataFlow &data_flow_1, DataFlow &data_flow_2); 
	int merge_buffers();
	int initSubChunks(int START, int STOP);
	int processSubChunks(int START, int STOP);
	int process(int START, int STOP);
	int getCombinedSignal(int START, int STOP, DataFlow * data_flow_c);
	int getMonitor(int START, int STOP , MonitorObject * monitoring);

};


