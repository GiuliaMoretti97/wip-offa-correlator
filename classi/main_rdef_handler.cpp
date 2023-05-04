#include "RDEFFiles_module.h"
#include "FDD_classes.h"
#include "TransferClasses.h"

int main()
{
	char comb;
	comb = SSC;

	InitObject init;
	init.comb_scheme = SSC;
	init.sample_size_out = {};
	init.mod_scheme = {};
	init.sc_freq = {};
	init.sym_rate = {};
	init.time_span = {};
	init.sampling_rate = {};
	init.seconds2skip_A = {};
	init.seconds2skip_B = {};
	init.time_tag0 = {};
	init.total_time_span = {};
	init.buffer_time = {};
	init.corr_update_rate = {};
	init.corr_time = {};
	init.corr_shift = {};
	init.weight_update_rate = {};
	init.ASM_correlation = {};
	init.filter_bandwidth = {};
	init.filter_bandwidth = {};
	init.acquisition_bw = {};
	init.tracking_bw = {};
	init.coding_scheme = {};
	init.n_iterations = {};
	
	DataFlow data_flow_1;
	DataFlow data_flow_2;

	// INPUT SETTING -------------------------------------------------------------------------------------------- 
		
	
	// RDEF path
	string rdef_1 = "/home/off-a/OFF-A-input-files/rdef/EXMO/18157/EXMOn001tSsMG11rOPc01-18157073903.prd";
	string rdef_2 = "/home/off-a/OFF-A-input-files/rdef/EXMO/18157/EXMOn001tSsCB11rOPc01-18157073905.prd";
	// FD paht
	string fd_1 = "/home/giulia/FDFILES/MG11_EXMO_S0542_2018_157_073800_FD";
	string fd_2 = "/home/giulia/FDFILES/CB11_EXMO_S0542_2018_157_073800_FD";
		
	// RDEF align function --------------------------------------------------------------------------------------
	
	fstream rdef_file_1 (rdef_1, std::ios::in | std::ios::binary);
	fstream rdef_file_2 (rdef_2, std::ios::in | std::ios::binary);
	
	//rdef_align(rdef_1, rdef_2, B, s2skip, time_tag0, time_span);
	
	RDEF_align(rdef_file_1, rdef_file_2, init);

	rdef_file_1.close();
	rdef_file_2.close();
	
	/*
	// RDEF reader --------------------------------------------------------------------------------------------------------
	
	fstream rdef_file_1 (rdef_1, std::ios::in | std::ios::binary);
	fstream rdef_file_2 (rdef_2, std::ios::in | std::ios::binary);
	RDEF_read(rdef_file_1, s2skip[0], T, data_flow_1);
	RDEF_read(rdef_file_2, s2skip[1], T, data_flow_2);

	// FD_handler ----------------------------------------------------------------------------------------------------------

	FDD_File FD1(fd_1);
	FDD_File FD2(fd_2);
	FDFile_interpolator_bis(init.comb_scheme, FD1, FD2, time_tag0, T, data_flow_1, data_flow_2);
			
	
	// OUTPUT SETTING ------------------------------------------------------------------------------------------
	FILE * out_1;
	FILE * out_2;
	out_1 = fopen("./output/MG_DF.txt","w");	
	out_2 = fopen("./output/CB_DF.txt","w");
	
	int yy_1, month_1, dd_1, hh_1, mm_1;
        int yy_2, month_2, dd_2, hh_2, mm_2;
        double ss_1, ss_2;
	int loy;
        TimeTag tt1;
        TimeTag tt2;
	sscanf(FD1.header.initial_timetag, "%d/%d/%d %d:%d:%.3f", &yy_1, &month_1, &dd_1, &hh_1, &mm_1, &ss_1);
        sscanf(FD2.header.initial_timetag, "%d/%d/%d %d:%d:%.3f", &yy_2, &month_2, &dd_2, &hh_2, &mm_2, &ss_2);
	
	// PRINT DI CHECK
	string s = time_tag0.printDate();
	printf("RDEF_1 = \t %s \n", rdef_1.c_str());
	printf("RDEF_2 = \t %s \n", rdef_2.c_str());
	printf("FD_1 = 	 \t %s \n", fd_1.c_str());
	printf("FD_2 = 	 \t %s \n", fd_2.c_str());
	printf("FD_1 First Date: %d/%d/%d %d:%d:%.3f \n", yy_1, month_1, dd_1, hh_1, mm_1, mm_1);
	printf("FD_2 First Date: %d/%d/%d %d:%d:%.3f \n", yy_2, month_2, dd_2, hh_2, mm_2, mm_2);
	printf("TimeTag0 of RDEF files: %s\n", s.c_str());
	printf("B = %.3f \n", B);
	printf("Seconds to skip [1,2] in RDEF reading: %d, %d \n", s2skip[0], s2skip[1]);
	printf("maximum time span = %d, given T = %d \n", time_span, T);
	
	
	printf("DYN COEFF: \n");
	for (int i=0; i<T; i++)
	{
		double d0 = data_flow_2.records[i].header.dynamics_polynomial[0];
		double d1 = data_flow_2.records[i].header.dynamics_polynomial[1];
		double d2 = data_flow_2.records[i].header.dynamics_polynomial[2];
		printf("%-d \t %.10e \t %.10e \t %.10e \n", i, d0, d1, d2);
	}
	
	printf("CARRIER OFFSET \t CARRIER RATE\n");
	printf("%-.6f \t %.6f \n", data_flow_1.chunk_header.carrier_offset, data_flow_1.chunk_header.carrier_rate);	
	printf("%-.6f \t %6f \n", data_flow_2.chunk_header.carrier_offset, data_flow_2.chunk_header.carrier_rate);	
	rdef_file_1.close();
	rdef_file_2.close();

	// print data flow info in a file
	fprintf(out_1, "%-s \n", " --- CHUNK HEADER --- ");
	fprintf(out_1, "%-s \t %d \n", "nrecords", data_flow_1.chunk_header.nrecords);
	fprintf(out_1, "%-s \t %d \n", "istat", data_flow_1.chunk_header.istat);	
	fprintf(out_1, "%-s \t %d \n", "sample size", data_flow_1.chunk_header.sample_size);	
	fprintf(out_1, "%-s \t %d \n", "sample rate", data_flow_1.chunk_header.sample_rate);	
	fprintf(out_1, "%-s \t %.6f \n", "carrier offset", data_flow_1.chunk_header.carrier_offset);	
	fprintf(out_1, "%-s \t %.6f \n", "carrier rate", data_flow_1.chunk_header.carrier_rate);	
	

	fprintf(out_2, "%-s \n", " --- CHUNK HEADER --- ");
	fprintf(out_2, "%-s \t %d \n", "nrecords", data_flow_2.chunk_header.nrecords);
	fprintf(out_2, "%-s \t %d \n", "istat", data_flow_2.chunk_header.istat);	
	fprintf(out_2, "%-s \t %d \n", "sample size", data_flow_2.chunk_header.sample_size);	
	fprintf(out_2, "%-s \t %d \n", "sample rate", data_flow_2.chunk_header.sample_rate);	
	fprintf(out_2, "%-s \t %.6f \n", "carrier offset", data_flow_2.chunk_header.carrier_offset);	
	fprintf(out_2, "%-s \t %.6f \n", "carrier rate", data_flow_2.chunk_header.carrier_rate);	
	
	
	for (int i=0; i<int(T); i++)
	{
		fprintf(out_1, "\n----- Record %d Header -----\n", i+1);
		fprintf(out_1, "%-s \t %d \n", "Time Tag Year:", data_flow_1.records[i].header.timetag0_year);
		fprintf(out_1, "%-s \t %d \n", "Time Tag DOY:", data_flow_1.records[i].header.timetag0_doy);
		fprintf(out_1, "%-s \t %d \n", "Time Tag SOD:", data_flow_1.records[i].header.timetag0_sod);
		fprintf(out_1, "%-s \t %.6f \n", "Time Tag PICO:", data_flow_1.records[i].header.timetag0_pico);
		fprintf(out_1, "%-s \t %d \n", "nsamples", data_flow_1.records[i].header.nsamples);
		fprintf(out_1, "%-s \t %.6f \n", "RF_to_CH", data_flow_1.records[i].header.RFtoCHfreq);
		fprintf(out_1, "%-s \t %.6f \n", "c0_coeff", data_flow_1.records[i].header.phase_polynomial[0]);
		fprintf(out_1, "%-s \t %.6f \n", "c1_coeff", data_flow_1.records[i].header.phase_polynomial[1]);
		fprintf(out_1, "%-s \t %.6f \n", "c2_coeff", data_flow_1.records[i].header.phase_polynomial[2]);
		fprintf(out_1, "%-s \t %.6f \n", "c3_coeff", data_flow_1.records[i].header.phase_polynomial[3]);
		fprintf(out_1, "%-s \t %.6e \n", "dyn coeff0", data_flow_1.records[i].header.dynamics_polynomial[0]);
		fprintf(out_1, "%-s \t %.6e \n", "dyn coeff1", data_flow_1.records[i].header.dynamics_polynomial[1]);
		fprintf(out_1, "%-s \t %.6e \n", "dyn coeff2", data_flow_1.records[i].header.dynamics_polynomial[2]);
		

		fprintf(out_2, "\n----- Record %d Header -----\n", i+1);
		fprintf(out_2, "%-s \t %d \n", "Time Tag Year:", data_flow_2.records[i].header.timetag0_year);
		fprintf(out_2, "%-s \t %d \n", "Time Tag DOY:", data_flow_2.records[i].header.timetag0_doy);
		fprintf(out_2, "%-s \t %d \n", "Time Tag SOD:", data_flow_2.records[i].header.timetag0_sod);
		fprintf(out_2, "%-s \t %.6f \n", "Time Tag PICO:", data_flow_2.records[i].header.timetag0_pico);
		fprintf(out_2, "%-s \t %d \n", "nsamples", data_flow_2.records[i].header.nsamples);
		fprintf(out_2, "%-s \t %.6f \n", "RF_to_CH", data_flow_2.records[i].header.RFtoCHfreq);
		fprintf(out_2, "%-s \t %.6f \n", "c0_coeff", data_flow_2.records[i].header.phase_polynomial[0]);
		fprintf(out_2, "%-s \t %.6f \n", "c1_coeff", data_flow_2.records[i].header.phase_polynomial[1]);
		fprintf(out_2, "%-s \t %.6f \n", "c2_coeff", data_flow_2.records[i].header.phase_polynomial[2]);
		fprintf(out_2, "%-s \t %.6f \n", "c3_coeff", data_flow_2.records[i].header.phase_polynomial[3]);
		fprintf(out_2, "%-s \t %.6e \n", "dyn coeff0", data_flow_2.records[i].header.dynamics_polynomial[0]);
		fprintf(out_2, "%-s \t %.6e \n", "dyn coeff1", data_flow_2.records[i].header.dynamics_polynomial[1]);
		fprintf(out_2, "%-s \t %.6e \n", "dyn coeff2", data_flow_2.records[i].header.dynamics_polynomial[2]);

	}
	
	*/

	return 0;
}
