#include "RDEFFiles_module.h"
#include "FDD_classes.h"
#include "TransferClasses.h"
#include "module_FSC.h"
#include "read_utils.h"

int main()
{
	int T;
	
	// Inizialize Init Object 
	
	InitObject init;
	init.comb_scheme = COMB_SCHEME::SFSC;	 //input 
	init.sample_size_out = {};		 //from RDEF
	init.mod_scheme = {};			 //input
	init.mod_idx = asin(1);			 //input
	init.sc_freq = {};			 // ??
	init.sym_rate = 3333333;		 //input
	init.time_span = {};			 //computed in RDEF_align (100*Tcorr)
	init.sampling_rate = {};		 //filled in RDEF_align
	init.sample_size = {};			 //filled in RDEF_align
	init.seconds2skip_A = {};		 //computed by RDEF_align
	init.seconds2skip_B = {};		 //computed by RDEF_align
	init.time_tag0 = {};			 //computed by RDEF_align
	init.total_time_span = {};		 //computed by RDEF_align
	init.buffer_time = 1.0;			 //input (1s)
	init.corr_update_rate = {};		 //computed in RDEF_align (min(1,Tcorr))
	init.corr_time = {};			 //computed in RDEF_align (SNRcomb>11dB)
	init.corr_shift = {};			 //computed in RDEF_align (4E-06*sampling_rate to check)
	init.weight_update_rate = {};	 	 //computed in RDEF_align (300s)
	init.ASM_correlation = {};		 //
	init.filter_bandwidth = {};              //computed in RDEF_align (RsX2)
	init.acquisition_bw = {};		 //input
	init.tracking_bw = {};			 //input
	init.coding_scheme = {};		 //input  [1/2 1/4 1/6]
	init.n_iterations = {};			 //input
	init.ES_N0_t = 0.26; 			 //input [1.34 0.26 -0.03]
	init.Frequency_Band = {};		 //computed [X-Ka]	
	
	// Inizialize DataFlow (1 and 2)
	DataFlow data_flow_1;
	DataFlow data_flow_2;
	//output inizialization
	MonitorObject * monitoring;
	DataFlow data_flow_c;

	// INPUT Files-------------------------------------------------------------------------------------------- 
	
	// RDEF path
	string rdef_1 = "/home/off-a/OFF-A-input-files/rdef/EXMO/18157/EXMOn001tSsMG11rOPc01-18157073903.prd";
	string rdef_2 = "/home/off-a/OFF-A-input-files/rdef/EXMO/18157/EXMOn001tSsCB11rOPc01-18157073905.prd";
	// FD paht
	string fd_1 = "/home/giulia/FDFILES/MG11_EXMO_S0542_2018_157_073800_FD";
	string fd_2 = "/home/giulia/FDFILES/CB11_EXMO_S0542_2018_157_073800_FD";
	
	string pf = "/home/giulia/correlatore_nuovo/data/Polyphase_Filter.txt";
		
	// RDEF align function --------------------------------------------------------------------------------------
	
	fstream rdef_file_1 (rdef_1, std::ios::in | std::ios::binary);
	fstream rdef_file_2 (rdef_2, std::ios::in | std::ios::binary);
	RDEF_align(rdef_file_1, rdef_file_2, init, data_flow_1, data_flow_2);

	rdef_file_1.seekg(0,rdef_file_1.beg);
	rdef_file_1.seekg(0,rdef_file_2.beg);
	
	// RDEF read function --------------------------------------------------------------------------------------

	RDEF_read(rdef_file_1, init.seconds2skip_A, init.time_span, data_flow_1);	
	RDEF_read(rdef_file_2, init.seconds2skip_B, init.time_span, data_flow_2);	
	
	// FD handler ---------------------------------------------------------------------------------------------
	
	FDD_File FD1(fd_1);	
	FDD_File FD2(fd_2);	
	FDFile_interpolator_bis(FD1, FD2, init, data_flow_1, data_flow_2);
	
	// -------------------------------------------------------------------------------------------------------
	
	// Polyphase filter matrix	
	ifstream pf_file(pf);
	vector<float> Fvec;
	read_polyphase_filter_matrix(pf_file, Fvec);

	//settings (known)	
	Settings settings;
	settings.C_polyphase = Fvec;
	settings.tau_pre = 0;
	settings.phi_pre = 0;		
	settings.w1_pre = sqrt(2)/2;
	settings.w2_pre = sqrt(2)/2;
	
	//init FSC
	FSC myFSC;
	myFSC.type = standard;
       	myFSC.ichunk = {};
	myFSC.signal_1 = {};	
	myFSC.signal_2 = {};
	myFSC.buffer_1 = {};
	myFSC.buffer_2 = {};
	myFSC.fd = {};
	myFSC.fd_buffer = {};	
	myFSC.init = init;
	myFSC.set = settings;
	myFSC.time0 = init.time_tag0;
	
	for (int i=0; i<1; i++)
	{
		//FSC class update
		myFSC.ichunk = i;
		myFSC.signal_1.T0 = 0.0; //zero
		myFSC.signal_2.T0 = 0.0; //zero
			
		// FSC RUN 
	
		printf("**************** RUN CHUNK %d *****************\n", i);
	
		myFSC.RUN(data_flow_1, data_flow_2, data_flow_c, monitoring);

		printf("************************************************\n");
	}

	// OUTPUT SETTING ------------------------------------------------------------------------------------------
	FILE * out_1;
	FILE * out_2;
	FILE * out_3;
	out_1 = fopen("./output/MG_DF.txt","w");	
	out_2 = fopen("./output/CB_DF.txt","w");
	out_3 = fopen("./output/InitObj.txt","w");
	
	int yy_1, month_1, dd_1, hh_1, mm_1;
        int yy_2, month_2, dd_2, hh_2, mm_2;
        double ss_1, ss_2;
	int loy;
        TimeTag tt1;
        TimeTag tt2;
	sscanf(FD1.header.initial_timetag, "%d/%d/%d %d:%d:%.3f", &yy_1, &month_1, &dd_1, &hh_1, &mm_1, &ss_1);
        sscanf(FD2.header.initial_timetag, "%d/%d/%d %d:%d:%.3f", &yy_2, &month_2, &dd_2, &hh_2, &mm_2, &ss_2);
	

	// PRINT DI CHECK
	string s = init.time_tag0.printDate();
	printf("RDEF_1 = \t %s \n", rdef_1.c_str());
	printf("RDEF_2 = \t %s \n", rdef_2.c_str());
	printf("FD_1 = 	 \t %s \n", fd_1.c_str());
	printf("FD_2 = 	 \t %s \n", fd_2.c_str());
	printf("FD_1 First Date: %d/%d/%d %d:%d:%.3f \n", yy_1, month_1, dd_1, hh_1, mm_1, mm_1);
	printf("FD_2 First Date: %d/%d/%d %d:%d:%.3f \n", yy_2, month_2, dd_2, hh_2, mm_2, mm_2);
	printf("TimeTag0 of RDEF files: %s\n", s.c_str());
	printf("B = %.3f \n", init.sampling_rate);
	printf("Seconds to skip [1,2] in RDEF reading: %d, %d \n", init.seconds2skip_A, init.seconds2skip_B);
	printf("maximum time span = %d, given T = %d \n", init.total_time_span, init.time_span);
	
		
	fprintf(out_3, "%-s \n", " --- INIT OBJECT --- ");
	fprintf(out_3, "%-27s\t\t%c \n", "Comb. Scheme:", init.comb_scheme);
	fprintf(out_3, "%-27s\t\t%d \n", "Sample Size Out", init.sample_size_out);
	fprintf(out_3, "%-27s\t\t%d \n", "Mod. Scheme", init.mod_scheme);
	fprintf(out_3, "%-27s\t\t%.6f \n", "Mod. Index [rad-pk]", init.mod_idx);
	fprintf(out_3, "%-27s\t\t%.6f \n", "Subcarrier Freq. [Hz]", init.sc_freq);
	fprintf(out_3, "%-27s\t\t%.6f \n", "Symbol rate. [sps]", init.sym_rate);
	fprintf(out_3, "%-27s\t\t%d \n", "Time span [s]", init.time_span);
	fprintf(out_3, "%-27s\t\t%.6f \n", "Sampling rare [Hz]", init.sampling_rate);
	fprintf(out_3, "%-27s\t\t%d \n", "Sample size [nbits]", init.sample_size);
	fprintf(out_3, "%-27s\t\t%d \n", "Seconds to skip st.A", init.seconds2skip_A);
	fprintf(out_3, "%-27s\t\t%d \n", "Seconds to skip st.B", init.seconds2skip_B);
	fprintf(out_3, "%-27s\t\t%s \n", "TimeTag_0 : ", s.c_str());
	fprintf(out_3, "%-27s\t\t%d \n", "Total Time span [s]", init.total_time_span);
	fprintf(out_3, "%-27s\t\t%.6f \n", "Buffer Time [s]", init.buffer_time);
	fprintf(out_3, "%-27s\t\t%.6f \n", "Corr. update rate [s]", init.corr_update_rate);
	fprintf(out_3, "%-27s\t\t%.6f \n", "Corr. Time [s]", init.corr_time);
	fprintf(out_3, "%-27s\t\t%d \n", "Corr. shifts", init.corr_shift);
	fprintf(out_3, "%-27s\t\t%.6f \n", "Weight update rate [s]", init.weight_update_rate);
	fprintf(out_3, "%-27s\t\t%.6f \n", "Es/N0 th. [dB]", init.ES_N0_t);
	fprintf(out_3, "%-27s\t\t%c \n", "Freq. Band [X/Ka]:", init.Frequency_Band);
	


	/*
	// print data flow info in a file
	fprintf(out_1, "%-22s \n", " --- CHUNK HEADER --- ");
	fprintf(out_1, "%-22s \t %d \n", "nrecords", data_flow_1.chunk_header.nrecords);
	fprintf(out_1, "%-22s \t %.6f \n", "carrier offset", data_flow_1.chunk_header.carrier_offset);	
	fprintf(out_1, "%-22s \t %.6f \n", "carrier rate", data_flow_1.chunk_header.carrier_rate);	
	

	fprintf(out_2, "%-22s \n", " --- CHUNK HEADER --- ");
	fprintf(out_2, "%-22s \t %d \n", "nrecords", data_flow_2.chunk_header.nrecords);
	fprintf(out_2, "%-22s \t %.6f \n", "carrier offset", data_flow_2.chunk_header.carrier_offset);	
	fprintf(out_2, "%-22s \t %.6f \n", "carrier rate", data_flow_2.chunk_header.carrier_rate);	
	
	T = init.time_span;
	for (int i=0; i<int(T); i++)
	{
		fprintf(out_1, "\n----- Record %d Header -----\n", i+1);
		fprintf(out_1, "%-s\t\t%d \n", "Time Tag Year:", data_flow_1.records[i].header.timetag0_year);
		fprintf(out_1, "%-s\t\t%d \n", "Time Tag DOY:", data_flow_1.records[i].header.timetag0_doy);
		fprintf(out_1, "%-s\t\t%d \n", "Time Tag SOD:", data_flow_1.records[i].header.timetag0_sod);
		fprintf(out_1, "%-s\t\t%.6f \n", "Time Tag PICO:", data_flow_1.records[i].header.timetag0_pico);
		fprintf(out_1, "%-s\t\t%d \n", "nsamples", data_flow_1.records[i].header.nsamples);
		fprintf(out_1, "%-s\t\t%.6f \n", "RF_to_CH", data_flow_1.records[i].header.RFtoCHfreq);
		fprintf(out_1, "%-s\t\t%.6f \n", "c0_coeff", data_flow_1.records[i].header.phase_polynomial[0]);
		fprintf(out_1, "%-s\t\t%.6f \n", "c1_coeff", data_flow_1.records[i].header.phase_polynomial[1]);
		fprintf(out_1, "%-s\t\t%.6f \n", "c2_coeff", data_flow_1.records[i].header.phase_polynomial[2]);
		fprintf(out_1, "%-s\t\t%.6f \n", "c3_coeff", data_flow_1.records[i].header.phase_polynomial[3]);
		fprintf(out_1, "%-s\t\t%.6e \n", "dyn coeff0", data_flow_1.records[i].header.dynamics_polynomial[0]);
		fprintf(out_1, "%-s\t\t%.6e \n", "dyn coeff1", data_flow_1.records[i].header.dynamics_polynomial[1]);
		fprintf(out_1, "%-s\t\t%.6e \n", "dyn coeff2", data_flow_1.records[i].header.dynamics_polynomial[2]);
		

		fprintf(out_2, "\n----- Record %d Header -----\n", i+1);
		fprintf(out_2, "%-s\t\t%d \n", "Time Tag Year:", data_flow_2.records[i].header.timetag0_year);
		fprintf(out_2, "%-s\t\t%d \n", "Time Tag DOY:", data_flow_2.records[i].header.timetag0_doy);
		fprintf(out_2, "%-s\t\t%d \n", "Time Tag SOD:", data_flow_2.records[i].header.timetag0_sod);
		fprintf(out_2, "%-s\t\t%.6f \n", "Time Tag PICO:", data_flow_2.records[i].header.timetag0_pico);
		fprintf(out_2, "%-s\t\t%d \n", "nsamples", data_flow_2.records[i].header.nsamples);
		fprintf(out_2, "%-s\t\t%.6f \n", "RF_to_CH", data_flow_2.records[i].header.RFtoCHfreq);
		fprintf(out_2, "%-s\t\t%.6f \n", "c0_coeff", data_flow_2.records[i].header.phase_polynomial[0]);
		fprintf(out_2, "%-s\t\t%.6f \n", "c1_coeff", data_flow_2.records[i].header.phase_polynomial[1]);
		fprintf(out_2, "%-s\t\t%.6f \n", "c2_coeff", data_flow_2.records[i].header.phase_polynomial[2]);
		fprintf(out_2, "%-s\t\t%.6f \n", "c3_coeff", data_flow_2.records[i].header.phase_polynomial[3]);
		fprintf(out_2, "%-s\t\t%.6e \n", "dyn coeff0", data_flow_2.records[i].header.dynamics_polynomial[0]);
		fprintf(out_2, "%-s\t\t%.6e \n", "dyn coeff1", data_flow_2.records[i].header.dynamics_polynomial[1]);
		fprintf(out_2, "%-s\t\t%.6e \n", "dyn coeff2", data_flow_2.records[i].header.dynamics_polynomial[2]);

	}
	*/

	return 0;
}
