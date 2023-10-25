#include "RDEFFiles_module.h"
#include "FDD_classes.h"
#include "TransferClasses.h"
#include "module_FSC.h"
#include "read_utils.h"


int main()
{
	
	// Inizialize Init Object 
	InitObject init;
	init.weights_mode = Wmode::Tool;	 	//input
	init.comb_scheme = COMB_SCHEME::FFSC;	 	//input 
	init.mod_scheme = MOD_SCHEME::PCM_PM_SP_L;	 //input
	init.mod_idx = 1.0;			 	//input
	init.sc_freq = 65359.4771;			//input
	init.sym_rate = 65359.4771;		 	//input
	init.buffer_time = 1.0;			 	//input (1s)
	init.acquisition_bw = 20;			// do it later
	init.tracking_bw = init.acquisition_bw/2;	// do it later
	init.coding_scheme = CODING_SCHEME::TC1_6;	//input  [1/2 1/4 1/6]
	init.ES_N0_t = -7.81; 			 	//input [-1.66 -5.74 -7.81] //RS+CC -1.3
		
	// Inizialize DataFlow (1 and 2)
	DataFlow data_flow_1;
	DataFlow data_flow_2;

	//output inizialization
	vector<MonitorObject> monitoring;
	DataFlow data_flow_c;

	// INPUT Files-------------------------------------------------------------------------------------------- 
	
	// RDEF path
	string rdef_1 = "/home/giulia/SIMULATOR/sub-cor-02_03/SIMSn001tSsCB11r00c01-23019101010.prd";		 
	string rdef_2 = "/home/giulia/SIMULATOR/sub-cor-02_03/SIMSn001tSsMG11r00c01-23019101010.prd";		 
													 
	// FD paht
	string fd_1 = "/home/giulia/SIMULATOR/sub-cor-02_03/CB11_SIMS_S2023_2023_019_101000_FD"; 
	string fd_2 = "/home/giulia/SIMULATOR/sub-cor-02_03/MG11_SIMS_S2023_2023_019_101000_FD"; 
	
	string pf = "/home/giulia/correlatore_nuovo/data/Polyphase_Filter.txt";

	// PRINT DI CHECK
	printf("RDEF_1 = \t %s \n", rdef_1.c_str());
	printf("RDEF_2 = \t %s \n", rdef_2.c_str());
	printf("FD_1 = 	 \t %s \n", fd_1.c_str());
	printf("FD_2 = 	 \t %s \n", fd_2.c_str());
	
	// OUTPUT FILES --------------------------------------------------------------------------------------------
	FILE * out_1 = fopen("./output/signal_1.txt","w");
	FILE * out_2 = fopen("./output/signal_2.txt","w");
	FILE * out_3 = fopen("./output/monitor.txt","w");
	FILE * out_4 = fopen("./output/fft_sig1.txt","w");
	FILE * out_5 = fopen("./output/fft_sig2.txt","w");
	FILE * out_6 = fopen("./output/filtered_snr.txt","w");
	FILE * out_7 = fopen("./output/maxcorr_complex.txt","w");


	// RDEF align function --------------------------------------------------------------------------------------
		
	fstream rdef_file_1 (rdef_1, std::ios::in | std::ios::binary);
	fstream rdef_file_2 (rdef_2, std::ios::in | std::ios::binary);
	int nrecords;
	RDEF_align(rdef_file_1, rdef_file_2, init, data_flow_1, data_flow_2, nrecords);
	// todo : modify here CORR parameters if you need
	rdef_file_1.seekg(0,rdef_file_1.beg);
	rdef_file_2.seekg(0,rdef_file_2.beg);
	
	
	// print init object info
	printf("\n----- INIT OBJECT -----\n");
	init.print();
	printf("-------------------------\n");
	
	// ------------------------------------------------------------------------------------------------------------
		
	// Polyphase filter matrix	
	ifstream pf_file(pf);
	vector<float> Fvec;
	read_polyphase_filter_matrix(pf_file, Fvec);

	//settings (known)	
	Settings settings;
	settings.C_polyphase = Fvec;
	
	//init FSC
	FSC myFSC;	
	myFSC.init = init;
	myFSC.set = settings;
	myFSC.time0 = init.time_tag0;
	myFSC.signal_1.T0 = 0.0; //zero
	myFSC.signal_2.T0 = 0.0; //zero
	
	int chunks = int(init.total_time_span - init.time_span - 2)/init.time_span + 1;
	int ts = init.time_span;
	printf("MAX NUMBER OF CHUNKS: %d \n", chunks);
	double Elapsed_time[chunks] = {};
	double Lat_time[chunks] = {};
	double tot_elapsed_time = 0.0;
	double tot_latency = 0.0;

	int START, STOP;
	// CICLO SUI CHUNK ------------------------------------------------------------------------------------------------- 	
	int flag_1 = 0;
	int flag_2 = 0;
	int fi_1 = 0;
	int fi_2 = 0;
	for (int j=0; j<chunks; j++)
	{
		
		auto T01 = chrono::steady_clock::now();
		// RDEF read function --------------------------------------------------------------------------------------
	
		if (j == 0) {
			init.time_span = ts + 2;
		}
		else {
			init.time_span = ts;
		}
		
		RDEF_read_pro(rdef_file_1, init.seconds2skip_A, init.time_span, data_flow_1, flag_1, fi_1);	
		RDEF_read_pro(rdef_file_2, init.seconds2skip_B, init.time_span, data_flow_2, flag_2, fi_2);

		// FD handler -----------------------------------------------------------------------------------------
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
		// todo : set here carrier offset if you need
		// data_flow_1.chunk_header.carrier_offset = 0.0; 
		// data_flow_2.chunk_header.carrier_offset = 0.0; 
		//-------------------------------------------------------------------------------------------------------
			
		auto T02 = chrono::steady_clock::now();
		auto elapsed_0 = std::chrono::duration_cast<std::chrono::microseconds>(T02- T01).count();
		Lat_time[j] = elapsed_0;
		tot_latency += elapsed_0;
		
		// FSC RUN
		
		printf("**************** RUN CHUNK %d *****************\n", j);
	  
		auto T1 = chrono::steady_clock::now(); 
		
		myFSC.RUN(data_flow_1, data_flow_2, data_flow_c, monitoring);
		
		auto T2 = chrono::steady_clock::now();
		
		auto elapsed_21 = std::chrono::duration_cast<std::chrono::microseconds>(T2- T1).count();
		
		Elapsed_time[j] = elapsed_21;
		tot_elapsed_time += elapsed_21;

		printf("************************************************\n");

		// print signal 1 fft , first chunk -----------------------------------------------------------------
		if (j == 0) {
			float x, fft1_norm, fft2_norm;
			float fft1_stop, fft2_stop;
			int N = myFSC.signal_1.fft_signal.size();
			float dx = float(init.sampling_rate)/float(N);
			for (int ind=0; ind<N; ind++) {
				if (ind<N/2) { 
				fft1_norm = sqrt(norm(myFSC.signal_1.fft_signal[ind+N/2])); 
				fft2_norm = sqrt(norm(myFSC.signal_2.fft_signal[ind+N/2])); }
				else {
					fft1_norm =  sqrt(norm(myFSC.signal_1.fft_signal[ind-N/2]));
					fft2_norm =  sqrt(norm(myFSC.signal_2.fft_signal[ind-N/2]));
				}
	
				x = -float(init.sampling_rate)/2.0 + dx*ind;
				fprintf(out_4, "%-.6f\t%.6f\n", x, fft1_norm);
				fprintf(out_5, "%-.6f\t%.6f\n", x, fft2_norm);
			}
	
		}

		for (int ind=0; ind<myFSC.subchunk.size(); ind++)
		{
			fprintf(out_6, "%d\t%.6f\t%.6f\t%.6f\t%.6f\t%.6f\t%.6f\t%.6f\t%.6f\t%.6f\t%.6f\t%.6f\n", ind, myFSC.subchunk[ind].SNR_1, myFSC.subchunk[ind].SNR_2, myFSC.subchunk[ind].SNR_c, myFSC.subchunk[ind].N1, myFSC.subchunk[ind].N2, myFSC.subchunk[ind].w1, myFSC.subchunk[ind].w2, myFSC.subchunk[ind].ac, myFSC.subchunk[ind].ac_1, myFSC.subchunk[ind].ac_2, myFSC.subchunk[ind].ac_2_rot );
			fprintf(out_7, "%d\t%.6f\t%.6f\t%.6f\t%.6f\n", ind, real(myFSC.subchunk[ind].maxcorr_complex), imag(myFSC.subchunk[ind].maxcorr_complex), myFSC.subchunk[ind].carr_phase_1, myFSC.subchunk[ind].carr_phase_2 );
		}

		// -------------------------------------------------------------------------------------------
		/* // print data flow info in a file
		fprintf(out_1, "%-22s %d \n", " --- CHUNK HEADER --- ",j);
		fprintf(out_1, "%-22s \t %d \n", "nrecords", data_flow_1.chunk_header.nrecords);
		fprintf(out_1, "%-22s \t %.6f \n", "carrier offset", data_flow_1.chunk_header.carrier_offset);	
		fprintf(out_1, "%-22s \t %.6f \n", "carrier rate", data_flow_1.chunk_header.carrier_rate);	
	

		fprintf(out_2, "%-22s %d \n", " --- CHUNK HEADER --- ",j);
		fprintf(out_2, "%-22s \t %d \n", "nrecords", data_flow_2.chunk_header.nrecords);
		fprintf(out_2, "%-22s \t %.6f \n", "carrier offset", data_flow_2.chunk_header.carrier_offset);	
		fprintf(out_2, "%-22s \t %.6f \n", "carrier rate", data_flow_2.chunk_header.carrier_rate);	
	
		int T = init.time_span;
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
		
		int ns = monitoring.size();
		for (int ind=0; ind<ns; ind++)
		{
			fprintf(out_3, "%-d\t%d\t%d\t%d\t\t%3.6f\t\t%3.4e\t\t%3.4e\t\t%3.4e\t\t%3.4f\t\t%3.4f\t\t%3.4f\n", ind, monitoring[ind].timetag_year, monitoring[ind].timetag_doy, monitoring[ind].timetag_sod, monitoring[ind].timetag_pico, monitoring[ind].maxcorr, monitoring[ind].res_phase, monitoring[ind].res_delay,  monitoring[ind].SNR_1, monitoring[ind].SNR_2, monitoring[ind].SNR_c);
			//fprintf(out_3, "%-d\t%d\t%d\t%d\t\t%3.6f\t\t%3.4e\t\t%3.4e\t\t%3.4e\n", ind, monitoring[ind].timetag_year, monitoring[ind].timetag_doy, monitoring[ind].timetag_sod, monitoring[ind].timetag_pico, monitoring[ind].maxcorr, monitoring[ind].res_phase, monitoring[ind].res_delay);
		}

	}	

	rdef_file_1.close();
	rdef_file_2.close();	

	return 0;
}
