#include "RDEFFiles_module.h"
#include "CorrTime.h"

// RDEF_align() function
// INPUT
// 	fstream &file_1		open file RDEF_1		
// 	fstream &file_2		open file RDEF_2		
// INPUT/OUTPUT
//	InitObject &init	init object 
//	DataFlow &data_flow_1	object associated to RDEF_1
//	DataFlow &data_flow_2	object associated to REDF_2

int RDEF_align(fstream &file_1, fstream &file_2, InitObject &init, DataFlow &data_flow_1, DataFlow &data_flow_2)
{
			
	// create RDEF_Record 
	RDEF_Record rdef_1;
	RDEF_Record rdef_2;
	
	// read RFEF_Header (from the beginning)
	file_1.read((char*)&rdef_1.header, sizeof(RDEF_Header));
	file_2.read((char*)&rdef_2.header, sizeof(RDEF_Header));

	// seek end of the files and get length 
	file_1.seekg(0, std::ios_base::end);
	file_2.seekg(0, std::ios_base::end);
	long int FL1 = file_1.tellg() ;
	long int FL2 = file_2.tellg() ;
	// return to top of the file
	file_1.seekg(0);
	file_2.seekg(0);
	
	// save timetag 
	TimeTag T1;
	T1.year = rdef_1.header.uttag_year;
	T1.doy = rdef_1.header.uttag_doy;
	T1.sod = rdef_1.header.ittag_sod;
	T1.pico = rdef_1.header.vttag_pico;
		
	TimeTag T2;
	T2.year = rdef_2.header.uttag_year;
	T2.doy = rdef_2.header.uttag_doy;
	T2.sod = rdef_2.header.ittag_sod;
	T2.pico = rdef_2.header.vttag_pico;

	cout <<"T1 date : " <<T1.printDate() <<endl;
	cout <<"T2 date : " <<T2.printDate() <<endl;
	
	TimeTag tt0;	
	int s2skip_1, s2skip_2;
	int diffsec;
	double diffpico;
	if (T1 >= T2)
	{
		tt0 = T1;
		s2skip_1 = 0;
		diff_TimeTag(T1, T2, diffsec, diffpico);
		s2skip_2 = int ( double(diffsec) + diffpico*pow(10,-12) );
		
	}
	else
	{
		tt0 = T2;
		s2skip_2 = 0;
		diff_TimeTag(T1, T2, diffsec, diffpico);
		s2skip_1 = int ( double(diffsec) + diffpico*pow(10,-12) );
	}
	

	// seconds from midnight 
	double t1, t2;
	t1 = double(rdef_1.header.ittag_sod) + double(rdef_1.header.vttag_pico)*pow(10,-12);
	t2 = double(rdef_2.header.ittag_sod) + double(rdef_2.header.vttag_pico)*pow(10,-12);
	double tmax;
	tmax = max(t1, t2);
	
	// record length
	int RL1, RL2;
	RL1 = (2*rdef_1.header.isample_rate*rdef_1.header.usample_size)/8 + 176;
	RL2 = (2*rdef_2.header.isample_rate*rdef_2.header.usample_size)/8 + 176;

	// number of records
	int nr1, nr2;
	nr1 = FL1/RL1;
	nr2 = FL2/RL2;
	
	int s2do_1, s2do_2;
	s2do_1 = nr1 - s2skip_1;
	s2do_2 = nr2 - s2skip_2;

	double EsN0 = init.ES_N0_t;
	double Rs = init.sym_rate;
	double theta = init.mod_idx;
	double B = double(rdef_1.header.isample_rate);
	double Tcorr;
	double Loss;	
	CorrTime_compute(EsN0, Rs, theta, B, Tcorr, Loss);
	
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
	
	init.time_tag0 = tt0;
	init.sampling_rate = double(rdef_1.header.isample_rate);
	init.seconds2skip_A = s2skip_1;
	init.seconds2skip_B = s2skip_2;
	init.sample_size = rdef_1.header.usample_size;
	init.sample_size_out = rdef_1.header.usample_size;
	init.total_time_span = min(s2do_1, s2do_2);
	init.corr_shift = 16;
	init.corr_time = Tcorr;
	init.corr_update_rate = max(1.0, Tcorr);
	init.weight_update_rate = 300;
	init.filter_bandwidth = 2*init.sym_rate;
	init.time_span = int(100.0*Tcorr);

	printf("Corr Time = %.6f \n", init.corr_time);
	printf("Time Span in RDEF_align = %.6f \n", init.time_span);

	// ---------- ERRORS ------------------------------------------------------------------------------------------------------------
	bool errors[4] = {false, false, false, false};
	bool error = false;
	if (rdef_1.header.iend_label != -99999)
		errors[0] = true;
	if (rdef_2.header.iend_label != -99999)
		errors[1] = true;
	if (RL1 != rdef_1.header.irec_length)
		errors[2] = true;
	if (RL2 != rdef_2.header.irec_length)
		errors[3] = true;
	for (int i=0; i<4; i++)
	{
		error += errors[i];
	}

	if (error != 0)
	{
		if (errors[0])
		cerr<< "ERROR: file_1 corrpupted, not correspondig end_label" <<endl;
		if (errors[1])
		cerr<< "ERROR: file_2 corrpupted, not correspondig end_label" <<endl;
		if (errors[2])
		cerr << "ERROR (file_1) computed record length does not correspond to record length read from the header" <<endl;
		if (errors[3])
		cerr << "ERROR (file_2) computed record length does not correspond to record length read from the header" <<endl;
		
		exit(-1);
	}
	// --------------------------------------------------------------------------------------------------------------------------------
	
	/*	
	printf(" *** info in RDEF align *** \n");
	printf("nr1 = %d, nr2 = %d ", nr1, nr2);
	printf("t1 = %.10f \t t2 = %.10f \n", t1, t2);
	printf("s2skip_1 = %d \t s2skip_2 = %d \n", s2skip_1, s2skip_2);
	printf("B = %f \n", B);
	printf("RL1 = %d \t RL2 = %d \n", RL1, RL2);
	printf("FL1 = %ld \t FL2 = %ld \n", FL1, FL2);
	printf("time span = %d \n", init.time_span);
	
		
	printf("\nRDEF_Header 1 >>\n");		
	printf("%-10s \t %d \n", "rec_length", rdef_1.header.irec_length);
	printf("%-10s \t %d \n", "uSC_id", rdef_1.header.uSC_id);
	printf("%-10s \t %d \n", "uagency_flag", rdef_1.header.uagency_flag);
	printf("%-10s \t %d \n", "ustation_id", rdef_1.header.ustation_id);		
	printf("%-10s \t %d \n", "usample_size", rdef_1.header.usample_size);
	printf("%-10s \t %d \n", "isample_rate", rdef_1.header.isample_rate);
	printf("%-10s \t %d \n", "uvalidity_flag", rdef_1.header.uvalidity_flag);
	printf("%-10s \t %d \n", "uttag_year", rdef_1.header.uttag_year);
	printf("%-10s \t %d \n", "uttag_doy", rdef_1.header.uttag_doy);
	printf("%-10s \t %d \n", "ittag_sod", rdef_1.header.ittag_sod);
	printf("%-10s \t %f \n", "vttag_pico", rdef_1.header.vttag_pico);	
	printf("%-10s \t %d \n", "uDATAversion", rdef_1.header.uDATAversion);
	printf("%-10s \t %.10f \n", "vif2ch_lo", rdef_1.header.vif2ch_lo);
	printf("%-10s \t %.10f \n", "vrf2if_lo", rdef_1.header.vir2if_lo);
	printf("%-10s \t %.10f \n", "phase_acc", rdef_1.header.subchann_phase_accumul);
	printf("%-10s \t %.10f \n", "phase_coeff0", rdef_1.header.subchann_phase_pol_coeff0);
	printf("%-10s \t %.10f \n", "phase_coeff1", rdef_1.header.subchann_phase_pol_coeff1);
	printf("%-10s \t %.10f \n", "phase_coeff2", rdef_1.header.subchann_phase_pol_coeff2);
	printf("%-10s \t %.10f \n", "phase_coeff3", rdef_1.header.subchann_phase_pol_coeff3);
	printf("%-10s \t %d \n", "iend_label", rdef_1.header.iend_label);

	printf("\nRDEF_Header 2 >> \n");		
	printf("%-10s \t %d \n", "rec_length", rdef_2.header.irec_length);
	printf("%-10s \t %d \n", "uSC_id", rdef_2.header.uSC_id);
	printf("%-10s \t %d \n", "uagency_flag", rdef_2.header.uagency_flag);
	printf("%-10s \t %d \n", "ustation_id", rdef_2.header.ustation_id);		
	printf("%-10s \t %d \n", "usample_size", rdef_2.header.usample_size);
	printf("%-10s \t %d \n", "isample_rate", rdef_2.header.isample_rate);
	printf("%-10s \t %d \n", "uvalidity_flag", rdef_2.header.uvalidity_flag);
	printf("%-10s \t %d \n", "uttag_year", rdef_2.header.uttag_year);
	printf("%-10s \t %d \n", "uttag_doy", rdef_2.header.uttag_doy);
	printf("%-10s \t %d \n", "ittag_sod", rdef_2.header.ittag_sod);
	printf("%-10s \t %f \n", "vttag_pico", rdef_2.header.vttag_pico);	
	printf("%-10s \t %d \n", "uDATAversion", rdef_2.header.uDATAversion);
	printf("%-10s \t %.10f \n", "vif2ch_lo", rdef_2.header.vif2ch_lo);
	printf("%-10s \t %.10f \n", "vrf2if_lo", rdef_2.header.vir2if_lo);
	printf("%-10s \t %.10f \n", "phase_acc", rdef_2.header.subchann_phase_accumul);
	printf("%-10s \t %.10f \n", "phase_coeff0", rdef_2.header.subchann_phase_pol_coeff0);
	printf("%-10s \t %.10f \n", "phase_coeff1", rdef_2.header.subchann_phase_pol_coeff1);
	printf("%-10s \t %.10f \n", "phase_coeff2", rdef_2.header.subchann_phase_pol_coeff2);
	printf("%-10s \t %.10f \n", "phase_coeff3", rdef_2.header.subchann_phase_pol_coeff3);
	printf("%-10s \t %d \n", "iend_label", rdef_2.header.iend_label);
	*/

	return 0;
}	
