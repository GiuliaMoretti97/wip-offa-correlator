#include "TransferClasses.h"
#include "TimeTag_module.h"
#include "PLL.h"

// #include "outFSC_module.h"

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
	vector<float> C_polyphase; // vectorized Polyphase filter matrix
	double tau_pre = 0;		   // first estimate tau
	double phi_pre = 0;		   // first estimate phi
	double w1_pre = 0.5;	   // first estimate w1
	double w2_pre = 0.5;	   // first estimate w2

	virtual ~Settings() {
		vector<float>().swap(C_polyphase);
	};

	//constructor
	Settings() {
	};
};

// FD class
class FD
{
public:
	vector<double> T0;				   // T0 with respect to ichunk=0
	vector<vector<double>> polynomial; //[d0,d1,d2]

	virtual ~FD() {

		std::cout << "FD destructor" << std::endl;
		vector<double>().swap(T0);
		vector<vector<double>>().swap(polynomial);
	};

	//constructor
	FD() {
	};
};

// Station
enum Station
{
	Malargue,
	Cebreros,
	NewNorcia
};

// signal class
class Signal
{
	public:
	// input
	char station_id; // useless
	Station station; // useless
	vector<complex<float>> samples;
	double Fsampling;
	double T0; // T0=0;
	vector<vector<double>> phaseLO_polynomial;
	vector<double> phaseLO_T0; // T0 with respect to ichunk=0
	double nominal_frequency;
	char modulation_scheme;
	double modulation_index;
	double subcarrier_frequency;
	double symbol_rate;
	double SNR;			   // SNR obtained from weights update by Tool (if present)
	double w;			   // not in the diagtram (chunk weight)
	int buffer_offset = 0;		   // not in the diagramm

	// input-output
	vector<complex<float>> samples_interpolated;
	vector<complex<float>> samples_rotated;
	vector<complex<float>> samples_rot_requantized; //TODO : test, it will be deleted
	vector<complex<float>> fft_signal; // fft of the signal
	vector<complex<float>> fft_filtered; //fft filtered on sidebands
	vector<complex<float>> samples_stopped; // base band signal
	RCDemod_PLL rem_carr_demod; //to do pll
	
	// methods
	int autocorrelate(int start, int end, double &ac);
	int filter(int start, int end, double band);

	void free_useless_vectors() {
		vector<complex<float>>().swap(samples_stopped);
		vector<complex<float>>().swap(fft_filtered);
		vector<complex<float>>().swap(fft_signal);
		vector<complex<float>>().swap(samples_rotated);
		vector<complex<float>>().swap(samples_interpolated);
		vector<complex<float>>().swap(samples);
		vector<complex<float>>().swap(samples_rot_requantized); //TODO : test. it wil be deleted
	};
	virtual ~Signal() {
		std::cout << "Signal destructor" << std::endl;
		free_useless_vectors();

		//free phaseLO_polynomial and phaseLO_T0
		vector<vector<double>>().swap(phaseLO_polynomial);
		vector<double>().swap(phaseLO_T0);

		//rem_carr_demod.~RCDemod_PLL();
	};

	//constructor
	Signal() {
		rem_carr_demod = RCDemod_PLL();
	};
};

// subchunk class
class Subchunk
{
	public:
	Signal *signal_1; // ptr
	Signal *signal_2; // ptr
	InitObject *init; // ptr
	Settings *set;	  // ptr
	FD *fd;			  // ptr
	int start;
	int end;
	int ichunk;
	bool carrier_locked_1;
	bool carrier_locked_2;
	bool correlate_TF;
	bool update_w_TF;	  // useless
	bool save_monitor[6]; //[save_timetag, save_corr_info, save_snr, save_decframes, save_intdoppler, save_demlockstatus]

	double w1;		  // estimate by weights comp. (if present)
	double w2;		  // estimate by weights comp. (if present)
	double phase_res; // estimate by tauphaseUpdate
	double delay_res; // estimate by tauphaseUpdate

	vector<double> AP_delay;		 // subchunk size
	Signal *signal_c;				 // ptr
	double SNR_1;					 // estimate by weights comp. (if present)
	double SNR_2;					 // estimate by weights comp. (if present)
	double SNR_c;					 // estimate by weights comp. (if present)
	double amp1;					 // estimate by weights comp. (if present)
	double amp2;					 // estimate by weights comp. (if present)
	double N1;					 // estimate by weights comp. (if present)
	double N2;					 // estimate by weights comp. (if present)
	double Nc;					 // estimate by weights comp. (if present)
	double ac;					 // 
	double ac_1;					 // 
	double ac_2;					 // 
	double ac_2_rot;				 // 
	double maxcorr;					 // estimate by tauphaseUpdate
	complex<double> maxcorr_complex; 		// not in the diagramm 
	double Gain_1;					 // not in the diagramm
	double Gain_2;					 // not in the diagramm
	double carr_phase_1;
	double carr_phase_2;

	int compute_delay();
	int timeInterpolation();
	int fringeRotation();
	int signalsAlignment();
	int combination();
	int tauphaseUpdate();		 		//suppressed carrier correlation
	vector<double>  filtered_tauphaseUpdate();	//cross correlation of the basebands (remanent carrier)
	int filtered_tauphiCorrection(); 		//complex cross correlation (remanent carreir)
	int computeSNRs();
	int filtered_computeSNRs(bool iterative_fft, int r0, int rL);	// TODO: modify for long iter case 
	int stopSignals();
	int bandPassFilter(int START, int STOP, bool iterative_fft);

	//constructor
	Subchunk() {};
};


// FSC class
class FSC
{	
	public:
		//FSCtype type;
		int ichunk = 0;
		Signal signal_1;
		Signal signal_2;
		Signal buffer_1;
		Signal buffer_2;
		FD fd;
		FD fd_buffer;
		InitObject init;
		Settings set;
		TimeTag time0; // TimeTag0 with respect to ichunk=0
		vector<Subchunk> subchunk;
		Signal signal_c;

		int RUN(DataFlow &data_flow_1, DataFlow &data_flow_2, DataFlow &data_flow_c, vector<MonitorObject> &monitoring);
		int set_signals(DataFlow &data_flow_1, DataFlow &data_flow_2);
		int merge_buffers();
		int initSubChunks(int START, int STOP);
		int process(int START, int STOP);
		int getCombinedSignal(int START, int STOP, DataFlow *data_flow_c);
		int getMonitor(int START, int STOP, vector<MonitorObject> &monitoring);

		//constructor 
		FSC() {
		};

		virtual ~FSC() {
			
			std::cout << "FSC destructor" << std::endl;

			/* 
			vector<Subchunk>().swap(subchunk);*/
		};
};
