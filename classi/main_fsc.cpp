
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
	init.weights_mode = Wmode::Tables;	 //input
	init.comb_scheme = COMB_SCHEME::SFSC;	 //input 
	init.mod_scheme = {};			 //input
	init.mod_idx = asin(1);			 //input
	init.sc_freq = {};			 //input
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
	init.filter_bandwidth = {};              //filled in RDEF_align (RsX2)
	init.acquisition_bw = {};		 //input
	init.tracking_bw = {};			 //input
	init.coding_scheme = {};		 //input  [1/2 1/4 1/6]
	init.n_iterations = {};			 //input
	init.ES_N0_t = -1.3; 			 //input [-1.66 -5.74 -7.81] //RS+CC -1.3
	init.Frequency_Band = {};		 //computed by RDEF_align [X-Ka]
	init.single_station = false;		
	// Inizialize DataFlow (1 and 2)
	DataFlow data_flow_1;
	DataFlow data_flow_2;

	//output inizialization
	//MonitorObject * monitoring;
	vector<MonitorObject> monitoring;
	DataFlow data_flow_c;

	// INPUT Files-------------------------------------------------------------------------------------------- 
	
	// RDEF path
	string rdef_1 = "/home/off-a/OFF-A-input-files/rdef/EXMO/18157/EXMOn001tSsMG11rOPc01-18157073903.prd"; 	  //8Mhz
	string rdef_2 = "/home/off-a/OFF-A-input-files/rdef/EXMO/18157/EXMOn001tSsCB11rOPc01-18157073905.prd"; 	 //8Mhz
	//string rdef_1 = "/home/giulia/RDEFFILES/EXMO32MHZ_65s/EXMOn001tSsMG11rOPc01-18157073903.prd";		 //32Mhz
	//string rdef_2 = "/home/giulia/RDEFFILES/EXMO32MHZ_65s/EXMOn001tSsCB11rOPc01-18157073905.prd";		 //32Mhz

	// FD paht
	//string fd_1 = "/home/giulia/FDFILES/MG11_EXMO_S0542_2018_157_073800_FD";
	string fd_1 = "/home/giulia/FDFILES/MG_modified";
	//string fd_2 = "/home/giulia/FDFILES/CB11_EXMO_S0542_2018_157_073800_FD";
	string fd_2 = "/home/giulia/FDFILES/CB_modified";
	
	string pf = "/home/giulia/correlatore_nuovo/data/Polyphase_Filter.txt";

	// PRINT DI CHECK
	printf("RDEF_1 = \t %s \n", rdef_1.c_str());
	printf("RDEF_2 = \t %s \n", rdef_2.c_str());
	printf("FD_1 = 	 \t %s \n", fd_1.c_str());
	printf("FD_2 = 	 \t %s \n", fd_2.c_str());
	
	// OUTPUT FILES --------------------------------------------------------------------------------------------
	FILE * out_1;
	FILE * out_2;
	//FILE * out_3;
	FILE * out_4;
	FILE * out_5;
	FILE * out_6;
	//FILE * out_7;
	//FILE * out_8;
	//FILE * out_9;
	//FILE * out_10;
	//FILE * out_11;
	
	out_1 = fopen("./output/MG_DF.txt","w");	
	out_2 = fopen("./output/CB_DF.txt","w");
	//out_3 = fopen("./output/InitObj.txt","w");
	out_4 = fopen("./output/elapsed.txt","w");
	out_5 = fopen("./output/latency.txt","w");
	out_6 = fopen("./output/monitor.txt","w");
	//out_7 = fopen("./output/signal_2.txt","w");
	//out_8 = fopen("./output/s2_interpolated_bis.txt", "w");
	//out_9 = fopen("./output/s2_rotated_bis.txt", "w");
	//out_10 = fopen("./output/s1ok.txt", "w");
	//out_11 = fopen("./output/s2ok.txt", "w");
	
	// RDEF align function --------------------------------------------------------------------------------------
	
	DataFlow df1;	
	DataFlow df2;	
	fstream rdef_file_1 (rdef_1, std::ios::in | std::ios::binary);
	fstream rdef_file_2 (rdef_2, std::ios::in | std::ios::binary);
	int nrecords;
	RDEF_align(rdef_file_1, rdef_file_2, init, df1, df2, nrecords);

	rdef_file_1.seekg(0,rdef_file_1.beg);
	rdef_file_2.seekg(0,rdef_file_2.beg);
	
	// ------------------------------------------------------------------------------------------------------------
		
	// Polyphase filter matrix	
	ifstream pf_file(pf);
	vector<float> Fvec;
	read_polyphase_filter_matrix(pf_file, Fvec);

	//settings (known)	
	Settings settings;
	settings.C_polyphase = Fvec;
	settings.tau_pre = 0;
	settings.phi_pre = 0;		
	settings.w1_pre = 0.5;
	settings.w2_pre = 0.5;
	
	//init FSC
	FSC myFSC;
	//myFSC.type = standard;
       	myFSC.ichunk = 0;
	myFSC.signal_1 = {};	
	myFSC.signal_2 = {};
	myFSC.buffer_1 = {};
	myFSC.buffer_2 = {};
	myFSC.fd = {};
	myFSC.fd_buffer = {};	
	myFSC.init = init;
	myFSC.set = settings;
	myFSC.time0 = init.time_tag0;
	
	int TOT = 60; //per sicurezza
	int chunks = int(TOT/init.time_span);
	int ts = init.time_span;
	printf("Time span: %d \n", init.time_span);
	printf("NUMBER OF CHUNSK: %d \n", chunks);

	double Elapsed_time[chunks] = {};
	double Lat_time[chunks] = {};
	double tot_elapsed_time = 0.0;
	double tot_latency = 0.0;
	
	
	// CICLO SUI CHUNK ------------------------------------------------------------------------------------------------- 	
	
	for (int j=0; j<2; j++)
	{
		
		DataFlow data_flow_1;
		DataFlow data_flow_2;

		auto T01 = chrono::steady_clock::now();
		// RDEF read function --------------------------------------------------------------------------------------
	
		if (j == 0)
			init.time_span = ts + 2;
		else init.time_span = ts;

		int flag = 0;
		int file_iterator = 0;
		RDEF_read_pro(rdef_file_1, init.seconds2skip_A, init.time_span, data_flow_1, flag, file_iterator);	
		RDEF_read_pro(rdef_file_2, init.seconds2skip_B, init.time_span, data_flow_2, flag, file_iterator);
		printf("RDEF done \n");

		// FD handler ---------------------------------------------------------------------------------------------
		
		// manually fill table
		//
		
		FDD_File FD1(fd_1);	
		FDD_File FD2(fd_2);

		// X band CD=90%	
		FD1.tw.El_Loss = {5.0, 10.0, 15.0, 20.0, 30.0, 35.0, 50.0, 90.0};
		FD2.tw.El_Loss = {5.0, 10.0, 15.0, 20.0, 30.0, 35.0, 50.0, 90.0};
		FD1.tw.El_Temp = {5.0, 10.0, 15.0, 20.0, 30.0, 35.0, 50.0, 90.0};
		FD2.tw.El_Temp = {5.0, 10.0, 15.0, 20.0, 30.0, 35.0, 50.0, 90.0};
		FD1.tw.Loss = {0.625, 0.275, 0.174, 0.127, 0.084, 0.072, 0.053, 0.040};
		FD2.tw.Loss = {0.799, 0.357, 0.228, 0.168, 0.112, 0.097, 0.072, 0.055};
		FD1.tw.Temp = {59.5, 44.1, 38.1, 35.1, 32.0, 32.2, 30.0, 29.2};
		FD2.tw.Temp = {62.0, 42.3, 34.8, 31.0, 27.1, 26.1, 24.5, 23.5};
		FD1.tw.Gain = 69.0;
		FD2.tw.Gain = 69.0;

		FDFile_interpolator_bis(FD1, FD2, init, data_flow_1, data_flow_2);
	
		printf("FD done \n");

		// -------------------------------------------------------------------------------------------------------
			
		auto T02 = chrono::steady_clock::now();
		auto elapsed_0 = std::chrono::duration_cast<std::chrono::microseconds>(T02- T01).count();
		Lat_time[j] = elapsed_0;
		tot_latency += elapsed_0;
		fprintf(out_5, "%-3d\t\t%.6f \n", j, Lat_time[j]);
		
		//FSC class update
		//myFSC.ichunk = j;
		//myFSC.signal_1.T0 = 0.0; //zero
		//myFSC.signal_2.T0 = 0.0; //zero
			
		// FSC RUN
		
		printf("**************** RUN CHUNK %d *****************\n", j);
	  
		auto T1 = chrono::steady_clock::now(); 
		
		myFSC.RUN(data_flow_1, data_flow_2, data_flow_c, monitoring);
		
		auto T2 = chrono::steady_clock::now();
		
		auto elapsed_21 = std::chrono::duration_cast<std::chrono::microseconds>(T2- T1).count();
		
		Elapsed_time[j] = elapsed_21;
		tot_elapsed_time += elapsed_21;

		printf("************************************************\n");
		
		fprintf(out_4, "%-3d\t\t%.6f \n", j, Elapsed_time[j]);

		int ns = monitoring.size();
		for (int ind=0; ind<ns; ind++)
		{
			fprintf(out_6, "%-d\t%d\t%d\t%d\t\t%3.6f\t\t%3.4f\t\t%3.4e\t\t%3.4e\t\t%3.4f\t\t%3.4f\t\t%3.4f\n", ind, monitoring[ind].timetag_year, monitoring[ind].timetag_doy, monitoring[ind].timetag_sod, monitoring[ind].timetag_pico, monitoring[ind].maxcorr, monitoring[ind].res_phase, monitoring[ind].res_delay,  monitoring[ind].SNR_1, monitoring[ind].SNR_2, monitoring[ind].SNR_c);
		}	
		
		
			
			
		// print data flow info in a file
		fprintf(out_1, "%-22s %d \n", " --- CHUNK HEADER --- ",j);
		fprintf(out_1, "%-22s \t %d \n", "nrecords", data_flow_1.chunk_header.nrecords);
		fprintf(out_1, "%-22s \t %.6f \n", "carrier offset", data_flow_1.chunk_header.carrier_offset);	
		fprintf(out_1, "%-22s \t %.6f \n", "carrier rate", data_flow_1.chunk_header.carrier_rate);	
		fprintf(out_1, "%-22s \t %d \n", "nBitQ_in", data_flow_1.chunk_header.nBitQ_in);	
		fprintf(out_1, "%-22s \t %d \n", "nBitQ_out", data_flow_1.chunk_header.nBitQ_out);	
	

		fprintf(out_2, "%-22s %d \n", " --- CHUNK HEADER --- ",j);
		fprintf(out_2, "%-22s \t %d \n", "nrecords", data_flow_2.chunk_header.nrecords);
		fprintf(out_2, "%-22s \t %.6f \n", "carrier offset", data_flow_2.chunk_header.carrier_offset);	
		fprintf(out_2, "%-22s \t %.6f \n", "carrier rate", data_flow_2.chunk_header.carrier_rate);	
		fprintf(out_2, "%-22s \t %d \n", "nBitQ_in", data_flow_2.chunk_header.nBitQ_in);	
		fprintf(out_2, "%-22s \t %d \n", "nBitQ_out", data_flow_2.chunk_header.nBitQ_out);	
		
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
		
		printf(" --- CHUNK HEADER of combined signal  --- ",j);
		printf("%-22s \t %d \n", "nrecords", data_flow_c.chunk_header.nrecords);
		printf("%-22s \t %.6f \n", "carrier offset", data_flow_c.chunk_header.carrier_offset);	
		printf("%-22s \t %.6f \n", "carrier rate", data_flow_c.chunk_header.carrier_rate);	
		printf("%-22s \t %d \n", "nBitQ_in", data_flow_c.chunk_header.nBitQ_in);	
		printf("%-22s \t %d \n", "nBitQ_out", data_flow_c.chunk_header.nBitQ_out);	
		for (int i=0; i<data_flow_c.records.size(); i++)
		{

			printf("\n----- Record %d Header of Combined Signal -----\n", i+1);
			printf("%-s\t\t%d \n", "Time Tag Year:", data_flow_c.records[i].header.timetag0_year);
			printf("%-s\t\t%d \n", "Time Tag DOY:", data_flow_c.records[i].header.timetag0_doy);
			printf("%-s\t\t%d \n", "Time Tag SOD:", data_flow_c.records[i].header.timetag0_sod);
			printf("%-s\t\t%.6f \n", "Time Tag PICO:", data_flow_c.records[i].header.timetag0_pico);
			printf("%-s\t\t%d \n", "nsamples", data_flow_c.records[i].header.nsamples);
			printf("%-s\t\t%.6f \n", "RF_to_CH", data_flow_c.records[i].header.RFtoCHfreq);
			printf("%-s\t\t%.6f \n", "c0_coeff", data_flow_c.records[i].header.phase_polynomial[0]);
			printf("%-s\t\t%.6f \n", "c1_coeff", data_flow_c.records[i].header.phase_polynomial[1]);
			printf("%-s\t\t%.6f \n", "c2_coeff", data_flow_c.records[i].header.phase_polynomial[2]);
			printf("%-s\t\t%.6f \n", "c3_coeff", data_flow_c.records[i].header.phase_polynomial[3]);
			printf("%-s\t\t%.6e \n", "dyn coeff0", data_flow_c.records[i].header.dynamics_polynomial[0]);
			printf("%-s\t\t%.6e \n", "dyn coeff1", data_flow_c.records[i].header.dynamics_polynomial[1]);
			printf("%-s\t\t%.6e \n", "dyn coeff2", data_flow_c.records[i].header.dynamics_polynomial[2]);
		}

	}
	

	fprintf(out_4, "%-3s\t\t%.6f \n", "TOT", tot_elapsed_time);
	fprintf(out_5, "%-3s\t\t%.6f \n", "MEAN", tot_latency/double(chunks));

	rdef_file_1.close();
	rdef_file_2.close();	
	
	return 0;
}
