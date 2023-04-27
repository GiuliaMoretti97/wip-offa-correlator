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
#include <bitset> 

using namespace std;
//------------------------------------------------------------------------------------------------------------------------------

enum Modulation_Scheme 
{ 
	op1, op2, op3
};

//-----------------------------------------------------------------------------------------------------------------------------

//InitObject

class InitObject 
{
	public:
	short int sample_size_out;
	Modulation_Scheme  mod_scheme; //?
	double mod_idx;
	double nominal_freq;
	double sc_freq;
       	double sym_rate;
	double buffer_time;
	double corr_update_rate;
	double corr_time;
	int corr_shift;
	double weight_update_rate;
	int ASM_correlation;
	double filter_bandwidth;
	double pll_bandwidth;
	double initial_offset;
	double acquisition_bw;
	double tracking_bw;
	short int coding_scheme; //?
	int n_iterations;	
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
	vector<float> samplesF;
	vector<unsigned int> samplesI;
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
	short int is_symbolstream;
	short int istat;
	short int sample_size;
	int sample_rate;
	double carrier_offset;
	double carrier_rate;
	double s_n0;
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
