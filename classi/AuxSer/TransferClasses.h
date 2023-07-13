#pragma once
#include <vector>
#include "TimeTag_module.h"

enum COMB_SCHEME : char { SFSC, FFSC, ssc, SSCTTCP };
enum FBAND : char {X, Ka};
enum Wmode : char {Tables, Tool};

//-----------------------------------------------------------------------------------------------------------------------------

//InitObject

class InitObject 
{
		public:
	char weights_mode;
	char comb_scheme;
	short int sample_size_out;
	short int mod_scheme; 
	double mod_idx;
	double sc_freq;
    double sym_rate;
	int time_span;
	double sampling_rate;
	short int sample_size;
	short int seconds2skip_A;
	short int seconds2skip_B;
	TimeTag time_tag0;
	int total_time_span;
	double buffer_time=1;
	double corr_update_rate;
	double corr_time;
	short int corr_shift;
	double weight_update_rate;
	int ASM_correlation;
	double filter_bandwidth;
	double pll_bandwidth;
	double acquisition_bw;
	double tracking_bw;
	short int coding_scheme; 
	short int n_iterations;	
	double ES_N0_t;
	char Frequency_Band;
	int randomizer;
};

//-------------------------------------------------------------------------------------------------------------------------------

//MonitorObject

class MonitorObject 
{
	public:
	short int timetag_year;
	short int timetag_doy;
	int timetag_sod;
	double timetag_pico;
	double maxcorr;
	double res_phase;
	double res_delay;
	double SNR_1;
	double SNR_2;
	double SNR_c;
	double EsN0_1;
	double EsN0_2;
	double EsN0_c;
	short int dem_lock_status[3] = {};
	int decoded_frames;
	vector<double> int_doppler;
		
};

//-------------------------------------------------------------------------------------------------------------------------------

//Record Data

class RecordData 
{
	public:
	//vector<unsigned int> samplesI;
	vector<int8_t> samples;
};



//RecordHeader

class RecordHeader 
{
	public:
	short int timetag0_year;
	short int timetag0_doy;
	int timetag0_sod;
	double timetag0_pico;
	int nsamples;
	double RFtoCHfreq;
	double phase_polynomial[4] = {};
	double dynamics_polynomial[3] = {};
	short int demod_lock_status[3] = {};
	short int carrier_level;
	float quantization_factor;
	double es_n0;
	int start_index;
	int end_index;
};

//Record

class Record 
{ 
	public:
	RecordHeader header;
	RecordData data;
};

//----------------------------------------------------------------------------------------------------------------------------

//ChunkHeader

class ChunkHeader 
{
	public:
	short int nrecords;
	short int is_symbolstream=0;
	double carrier_offset;
	double carrier_rate;
	double weight; 
};

//--------------------------------------------------------------------------------------------------------------------------

//DataFlow

class DataFlow 
{
	public:
	ChunkHeader chunk_header;
	vector<Record> records;
};

//---------------------------------------------------------------------------------------------------------------------------
