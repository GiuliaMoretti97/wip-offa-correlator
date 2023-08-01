#pragma once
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
using namespace std;
#include "TimeTag_module.h"
#include "TransferClasses.h"

// ------------------------------------------------------------------------------

// RDEF_read
// INPUT:
// 	fstream &file		RFED file open
// 	int s2skip		number of seconds to skip in reading 
// 	int T			number of seconds to read
// INPUT/OUTPUT
// 	DataFlow &data_flow	DataFlow object filled with data from RDEF 


int read_RDEF_header(fstream &file_1, InitObject &init);

int RDEF_read(fstream &file, int s2skip, int T, DataFlow &data_flow);

int RDEF_read_pro(fstream &file, int s2skip, int T, DataFlow &data_flow, int &flag, int file_iterator);
// -----------------------------------------------------------------------------

// auxliary for testing

int unpack_function(int nbits, vector<unsigned int> &packed_samples, vector< complex<int> >  &unpacked_samples);

// rdef_align(..)
// INPUT
// 	string path_1		path to RDEF_1		
// 	string path_2		path to RDEF_2
// OUTPUT
// 	double * B		array B1 = B[0] B2 = B[1] (sampling rate)
// 	int * s2skip		array seconds to skip in [1,2]
// 	TimeTag &time_tag0	intial TimeTag (year, doy, sod, pico) 
// 	int &time_span		number of seconds

int rdef_align(string path_1, string path_2, double &B, int * s2skip, TimeTag &time_tag0, int &time_span);

// --------------------------------------------------------------------------------------------------------------------------
// RDEF_align() function
// INPUT
// 	fstream &file_1		open file RDEF_1		
// 	fstream &file_2		open file RDEF_2		
// INPUT/OUTPUT
//	InitObject &init	init object 
//	DataFlow &data_flow_1	object associated to RDEF_1
//	DataFlow &data_flow_2	object associated to REDF_2

int RDEF_align(fstream &file_1, fstream &file_2, InitObject &init, DataFlow &data_flow_1, DataFlow &data_flow_2);

// RDEF_Header ----------------------------------------------------------------
// !!! DO NOT MODIFY istances in this calss !!!
struct RDEF_Header
{
	public:
	
	char32_t crec_label; 			//4 record label
	int irec_length;			//4 record length
	short int uDATAversion;			//2 record version ID
	short int ustation_id;			//2 station ID
	short int uSC_id;			//2 spacecraft ID
	short int usample_size;			//2 sample size
	int isample_rate;			//4 sample rate
	short int uvalidity_flag;		//2 validity flag
	short int uagency_flag;			//2 agency flag
	double vir2if_lo;			//8 RF_to_IF 
	double vif2ch_lo;			//8 IF_to_CH 												
	short int uttag_year;			//2 year								
	short int uttag_doy;			//2 doy								
	int ittag_sod;				//4 sod
	double vttag_pico;			//8 pico
	double subchann_phase_accumul;		//8byte
	double subchann_phase_pol_coeff0;	//8byte
	double subchann_phase_pol_coeff1;	//8byte
	double subchann_phase_pol_coeff2;	//8byte
	double subchann_phase_pol_coeff3;	//8byte
	
	double empty1;				//8
	double empty2;				//16
	double empty3;				//24
	double empty4;				//32
	double empty5;				//40
	double empty6;				//48
	double empty7;				//56
	double empty8;				//64
	int iempty1;				//4byte
	int iempty2;				//4byte
	int iempty3;				//4byte

	int iend_label;				//4byte
	
};
// RDEF_Record ----------------------------------------------------------------
class RDEF_Record
{	
	public:
	RDEF_Header header;
	vector<int> data;
};


