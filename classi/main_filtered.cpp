#include "RDEFFiles_module.h"
#include "FDD_classes.h"
#include "TransferClasses.h"
#include "module_FSC.h"
#include "read_utils.h"

int main()
{
	
	// Inizialize Init Object 
	
	InitObject init;
	init.weights_mode = Wmode::Tool;	 //input
	init.comb_scheme = COMB_SCHEME::FFSC;	 //input 
	init.mod_scheme = {};			 //input
	init.mod_idx = 0.982;			 //input
	init.sc_freq = 263157.9;			 //input
	init.sym_rate = 2055.92;		 	 //input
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
	init.ES_N0_t = -7.81; 			 //input [-1.66 -5.74 -7.81] //RS+CC -1.3
	init.Frequency_Band = {};		 //computed [X-Ka]
	init.single_station = false;
		
	// Inizialize DataFlow (1 and 2)
	DataFlow data_flow_1;
	DataFlow data_flow_2;

	//output inizialization
	vector<MonitorObject> monitoring;
	DataFlow data_flow_c;

	// INPUT Files-------------------------------------------------------------------------------------------- 
	
	// RDEF path
	string rdef_1 = "/home/giulia/SIMULATOR/scenario13_1000/SIMFn001tSsES01r00c01-20023073800.prd";		 
	string rdef_2 = "/home/giulia/SIMULATOR/scenario13_1000/SIMFn001tSsES02r00c01-20023073800.prd";		 
													 
	// FD paht
	//string fd_1 = "/home/giulia/SIMULATOR/scenario13_1000/ES01_SIMF_NONE1_2020_023_073750_FD"; 
	//string fd_2 = "/home/giulia/SIMULATOR/scenario13_1000/ES02_SIMF_NONE1_2020_023_073750_FD"; 
	
	string pf = "/home/giulia/correlatore_nuovo/data/Polyphase_Filter.txt";

	// PRINT DI CHECK
	printf("RDEF_1 = \t %s \n", rdef_1.c_str());
	printf("RDEF_2 = \t %s \n", rdef_2.c_str());
	//printf("FD_1 = 	 \t %s \n", fd_1.c_str());
	//printf("FD_2 = 	 \t %s \n", fd_2.c_str());
	
	// OUTPUT FILES --------------------------------------------------------------------------------------------
	FILE * out_1;
	FILE * out_2;
	FILE * out_3;
	FILE * out_4;
	FILE * out_5;
	FILE * out_6;
	FILE * out_7;
	FILE * out_8;
	FILE * out_9;
	FILE * out_10;
	
	
	out_1 = fopen("./output/fft_1.txt","w");	
	out_2 = fopen("./output/fft_2.txt","w");
	out_3 = fopen("./output/InitObj.txt","w");
	out_4 = fopen("./output/elapsed.txt","w");
	out_5 = fopen("./output/latency.txt","w");
	out_6 = fopen("./output/signal_1.txt","w");
	out_7 = fopen("./output/signal_2.txt","w");
	out_8 = fopen("./output/snr.txt", "w");
	out_9 = fopen("./output/noise.txt", "w");
	out_10 = fopen("./output/monitor_filtered.txt", "w");
	
	
	// RDEF align function --------------------------------------------------------------------------------------
		
	fstream rdef_file_1 (rdef_1, std::ios::in | std::ios::binary);
	fstream rdef_file_2 (rdef_2, std::ios::in | std::ios::binary);
	int nrecords;
	RDEF_align(rdef_file_1, rdef_file_2, init, data_flow_1, data_flow_2, nrecords);
	init.weight_update_rate = init.corr_update_rate;	
	rdef_file_1.seekg(0,rdef_file_1.beg);
	rdef_file_2.seekg(0,rdef_file_2.beg);
	
	// print init object info
		
	string s = init.time_tag0.printDate();
	fprintf(out_3, "%-s \n", " --- INIT OBJECT --- ");
	fprintf(out_3, "%-27s\t\t%c \n", "Comb. Scheme:", init.comb_scheme);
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
	//myFSC.type = filtered;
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
	
	int chunks = int(init.total_time_span - init.time_span - 2)/init.time_span + 1;
	int ts = init.time_span;
	printf(" ------------------------------------------------------------------------- \n");
	printf("Totoal time span = %d \n", init.total_time_span);
	printf("Time span = %d \n", init.time_span);
	printf("Corr Time = %f \n", init.corr_time);
	printf("NUMBER OF CHUNSK: %d \n", chunks);
	printf(" ------------------------------------------------------------------------- \n");
	double Elapsed_time[chunks] = {};
	double Lat_time[chunks] = {};
	double tot_elapsed_time = 0.0;
	double tot_latency = 0.0;
	
	// CICLO SUI CHUNK ------------------------------------------------------------------------------------------------- 	
	
	for (int j=0; j<chunks; j++)
	{
		
		data_flow_1 = {};
		data_flow_2 = {};

		auto T01 = chrono::steady_clock::now();
		// RDEF read function --------------------------------------------------------------------------------------
	
		if (j == 0)
			init.time_span = ts + 2;
		else 	init.time_span = ts;
		
		int flag = 0;
		int file_iterator = 0;
		RDEF_read_pro(rdef_file_1, init.seconds2skip_A, init.time_span, data_flow_1, flag, file_iterator);	
		RDEF_read_pro(rdef_file_2, init.seconds2skip_B, init.time_span, data_flow_2, flag, file_iterator);
		
		// FD handler ---------------------------------------------------------------------------------------------
		//FDD_File FD1;
		//FDD_File FD2;
		//FDFile_interpolator_bis(FD1, FD2, init, data_flow_1, data_flow_2);
		
		// dynamics, set a static case	
		for (int sec=0; sec<init.time_span; sec++)
		{
			data_flow_1.records[sec].header.dynamics_polynomial[0] = 0.0;	
			data_flow_1.records[sec].header.dynamics_polynomial[1] = 0.0;	
			data_flow_1.records[sec].header.dynamics_polynomial[2] = 0.0;

			data_flow_2.records[sec].header.dynamics_polynomial[0] = 0.0;	
			data_flow_2.records[sec].header.dynamics_polynomial[1] = 0.0;	
			data_flow_2.records[sec].header.dynamics_polynomial[2] = 0.0;
		}	
		
		data_flow_1.chunk_header.carrier_offset = 0.0;	
		data_flow_1.chunk_header.carrier_rate = 0.0;	
		data_flow_2.chunk_header.carrier_offset = 0.0;	
		data_flow_2.chunk_header.carrier_rate = 0.0;
		// weights by G/T table
		//TODO
		data_flow_1.chunk_header.weight = sqrt(2.0)/2.0; 
		data_flow_2.chunk_header.weight = sqrt(2.0)/2.0;
       	
		// -------------------------------------------------------------------------------------------------------
			
		auto T02 = chrono::steady_clock::now();
		auto elapsed_0 = std::chrono::duration_cast<std::chrono::microseconds>(T02- T01).count();
		Lat_time[j] = elapsed_0;
		tot_latency += elapsed_0;
		fprintf(out_5, "%-3d\t\t%.6f \n", j, Lat_time[j]);
		
		//FSC class update
		myFSC.signal_1.T0 = 0.0; //zero
		myFSC.signal_2.T0 = 0.0; //zero
			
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
			
		fprintf(out_8, "%-3d\t\t%.6f\t\t%.6f || %.6f\t\t%.6f\n", j, myFSC.signal_1.SNR, myFSC.signal_2.SNR, myFSC.signal_1.w, myFSC.signal_2.w);
		fprintf(out_9, "%-3d\t\t%.6f\t\t%.6f \n", j, myFSC.signal_1.N, myFSC.signal_2.N);
		
		if ( j == 0)
		{

			
			for (int ind=0; ind<myFSC.signal_1.fft_norm.size(); ind++)
			{		
				fprintf(out_1, "%-3.4f\n", myFSC.signal_1.fft_norm[ind]);
				fprintf(out_2, "%-3.4f\n", myFSC.signal_2.fft_norm[ind]);
			}

			for (int ind=0; ind<myFSC.signal_1.samples.size(); ind++)
			{		
				fprintf(out_6, "%-3.4f\t%3.4f \n", real(myFSC.signal_1.samples[ind]), imag(myFSC.signal_1.samples[ind]));
			}

			for (int ind=0; ind<myFSC.signal_2.samples.size(); ind++)
			{		
				fprintf(out_7, "%-3.4f\t%3.4f \n", real(myFSC.signal_2.samples[ind]), imag(myFSC.signal_2.samples[ind]));
			}

		}
		
			
		
		/*	
		// print data flow info in a file
		fprintf(out_1, "%-22s %d \n", " --- CHUNK HEADER --- ",j);
		fprintf(out_1, "%-22s \t %d \n", "nrecords", data_flow_1.chunk_header.nrecords);
		fprintf(out_1, "%-22s \t %.6f \n", "carrier offset", data_flow_1.chunk_header.carrier_offset);	
		fprintf(out_1, "%-22s \t %.6f \n", "carrier rate", data_flow_1.chunk_header.carrier_rate);	
	

		fprintf(out_2, "%-22s %d \n", " --- CHUNK HEADER --- ",j);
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
	}

	int ns = monitoring.size();
	for (int ind=0; ind<ns; ind++)
	{
		fprintf(out_10, "%-d\t%d\t%d\t%d\t\t%3.6f\t\t%3.4e\t\t%3.4e\t\t%3.4e\t\t%3.4f\t\t%3.4f\t\t%3.4f\n", ind, monitoring[ind].timetag_year, monitoring[ind].timetag_doy, monitoring[ind].timetag_sod, monitoring[ind].timetag_pico, monitoring[ind].maxcorr, monitoring[ind].res_phase, monitoring[ind].res_delay,  monitoring[ind].SNR_1, monitoring[ind].SNR_2, monitoring[ind].SNR_c);
	}	


	fprintf(out_4, "%-3s\t\t%.6f \n", "TOT", tot_elapsed_time);
	fprintf(out_5, "%-3s\t\t%.6f \n", "MEAN", tot_latency/double(chunks));

	rdef_file_1.close();
	rdef_file_2.close();	


	return 0;
}
