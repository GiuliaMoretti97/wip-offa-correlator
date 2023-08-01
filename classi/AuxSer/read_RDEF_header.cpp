#include "RDEFFiles_module.h"

// RDEF_align() function
// INPUT
// 	fstream &file_1		open file RDEF_1		
// INPUT/OUTPUT
//	InitObject &init	init object 

int read_RDEF_header(fstream &file_1, InitObject &init)
{
			
	// create RDEF_Record 
	RDEF_Record rdef_1;
	
	// read RFEF_Header (from the beginning)
	file_1.read((char*)&rdef_1.header, sizeof(RDEF_Header));

	// seek end of the files and get length 
	file_1.seekg(0, std::ios_base::end);
	long int FL1 = file_1.tellg() ;
	// return to top of the file
	file_1.seekg(0);
	
	// save timetag 
	TimeTag T1;
	T1.year = rdef_1.header.uttag_year;
	T1.doy = rdef_1.header.uttag_doy;
	T1.sod = rdef_1.header.ittag_sod;
	T1.pico = rdef_1.header.vttag_pico;
		
	cout <<"T1 date : " <<T1.printDate() <<endl;
	
	
	// seconds from midnight 
	double t1;
	t1 = double(rdef_1.header.ittag_sod) + double(rdef_1.header.vttag_pico)*pow(10,-12);
	
	// record length
	int RL1;
	RL1 = (2*rdef_1.header.isample_rate*rdef_1.header.usample_size)/8 + 176;

	// number of records
	int nr1;
	nr1 = FL1/RL1;
	

	double EsN0 = init.ES_N0_t;
	double Rs = init.sym_rate;
	double theta = init.mod_idx;
	
	// frequency band
	
	double RF2CH = rdef_1.header.vif2ch_lo + rdef_1.header.vir2if_lo;
	double C1 = rdef_1.header.subchann_phase_pol_coeff0 + rdef_1.header.subchann_phase_accumul;
	double FLO = RF2CH + C1;
	// calcola FLO
	if ( FLO >= 8*10e+09 && FLO <= 12*10e+09)  
	{
		init.Frequency_Band = FBAND::X; 	//X band
		printf("Frequency_Band : X \n");
	}
	else 	
	{	init.Frequency_Band = FBAND::Ka; 	//Ka band
		printf("Frequency_Band : Ka \n");
	}
	
	// INIT OBJECT -------------------------------------------	
	
		
	init.time_tag0 = T1;
	init.sampling_rate = double(rdef_1.header.isample_rate);
	init.sample_size = rdef_1.header.usample_size;
	init.sample_size_out = rdef_1.header.usample_size;
	init.total_time_span = nr1;
	init.filter_bandwidth = 2*init.sym_rate;
	

	/*
	// ---------- ERRORS ------------------------------------------------------------------------------------------------------------
	bool errors[2] = {false, false};
	bool error = false;
	if (rdef_1.header.iend_label != -99999)
		errors[0] = true;
	if (RL1 != rdef_1.header.irec_length)
		errors[1] = true;
	for (int i=0; i<2; i++)
	{
		error += errors[i];
	}

	if (error != 0)
	{
		if (errors[0])
		cerr<< "ERROR: file_1 corrpupted, not correspondig end_label" <<endl;
		if (errors[1])
		cerr << "ERROR (file_1) computed record length does not correspond to record length read from the header" <<endl;
		exit(-1);
	}
	*/

	// --------------------------------------------------------------------------------------------------------------------------------
	
	return 0;
}	
