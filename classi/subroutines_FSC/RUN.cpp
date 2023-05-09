//#include "module_FSC.h"
#include "correlator_utils.h"

//Method of FSC class
//
//INPUT:
// DataFlow &data_flow_1		reference to DataFlow obj of S1
// DataFlow &data_flow_2		reference to DataFlow obj of S2
//OUTPUT:
// DataFlow &data_flow_2		reference to DataFlow obj of the combined signal
// MonitorObject *&monitoring		reference to a list of MonitorObject [] / one for each processed subchunk
//
//It calls the following functions:
//	set_signals(...)
//	merge_buffers()
//	nitSubChunks()
//	processSubChunks()
//	getMonitor(...)
//	getCombinedSignal(...)


int FSC::RUN(DataFlow &data_flow_1, DataFlow &data_flow_2, DataFlow &data_flow_c, MonitorObject *&monitoring)
{	
	
	auto t1 = chrono::steady_clock::now();	
	//set signals according to chunks
	set_signals(data_flow_1, data_flow_2);
	printf("--- set signals done ---\n");
	//printf("signal_1 sample size = %d, signal 2 sample size = %d \n", signal_1.samples.size(), signal_2.samples.size());
	//printf("signal 1 T0 = %.10f, signal 2 T0 = %.10f \n", signal_1.T0, signal_2.T0);
	auto t2 = chrono::steady_clock::now();
	
	//merge buffers and update buffers for next step
	merge_buffers();
	printf("--- merge buffer done ---\n");
	//printf("signal_1 + buffer sample size = %d, signal 2 + buffer  sample size = %d \n", signal_1.samples.size(), signal_2.samples.size());
	//printf("fd records + buffer size = %d \n", fd.T0.size());
	//printf("phase records + buffer size = %d , %d \n", signal_1.phaseLO_T0.size(), signal_2.phaseLO_T0.size());
	/*
	printf("Phase in s1: \n");
	for (int i=0; i<signal_1.phaseLO_T0.size(); i++)
	{
			printf("%f \t %.6f \t %.6f \t %.6f \t %.6f \t %.6f \n", signal_1.phaseLO_T0[i], signal_1.phaseLO_polynomial[i][0], signal_1.phaseLO_polynomial[i][1], signal_1.phaseLO_polynomial[i][2], signal_1.phaseLO_polynomial[i][3], signal_1.phaseLO_polynomial[i][4]);
	}
		
	printf("Phase in s2: \n");
	for (int i=0; i<signal_2.phaseLO_T0.size(); i++)
	{
			printf("%f \t %.6f \t %.6f \t %.6f \t %.6f \t %.6f \n", signal_2.phaseLO_T0[i], signal_2.phaseLO_polynomial[i][0], signal_2.phaseLO_polynomial[i][1], signal_2.phaseLO_polynomial[i][2], signal_2.phaseLO_polynomial[i][3], signal_2.phaseLO_polynomial[i][4]);
	}
	*/		
	auto t3 = chrono::steady_clock::now();
	
	
	//----------------------------------------------------------------------------------------------------------------------
	//	Subchunk logic
		
	
	double Fs = signal_1.Fsampling;
        int SL = signal_1.samples.size();
        int bL = int(init.buffer_time*Fs);

        int START, STOP;
        if (ichunk == 0)
	{
		START = evaluate_START(fd, signal_1, bL);
	}
	else
	{
		START = 0;
	}

        STOP = SL - bL;
        int process_length = STOP - START;
	int subchunk_length = int(init.corr_time*Fs);
	int num_subchunks = process_length/subchunk_length;
	//subchunk_organization(init.corr_time, Fs, process_length, subchunk_length, num_subchunks);
		
	printf("START = %d, STOP = %d, num_subchunks = %d \n", START, STOP, num_subchunks);

	
	//-------------------------------------------------------------------------------------------------------------------------
	
	auto t4 = chrono::steady_clock::now();
	//initSubchunks 
	initSubChunks(START, STOP);
	printf("--- init Sub Chunks done ---\n");
	//printf("list of %d subchunks of %d length inizialized into FSC class\n", num_subchunks, subchunk_length);
	auto t5 = chrono::steady_clock::now();
	
	//inizialize processSuchunk outputs
	signal_2.samples_interpolated.resize(signal_1.samples.size());	//dove non processa mette zeri
	signal_2.samples_rotated.resize(signal_1.samples.size());	//dove non processa mette zeri
	signal_c.samples.resize(signal_1.samples.size());		//dove non processa mette zeri
		
	//processSubChunks
	processSubChunks(START, STOP);
	printf("--- process sub chunks done ---\n");
 	auto t6 = chrono::steady_clock::now();
	/*	
	//getMonitor
        MonitorObject * tm = new MonitorObject[num_subchunks];
       	getMonitor(START, STOP, tm);
        monitoring = tm;
	printf("--- get Monitor done ---\n");
	auto t7 = chrono::steady_clock::now();


	//getCombinedSignal
	DataFlow * dfc = new DataFlow;
	getCombinedSignal(START, STOP, dfc);
	data_flow_c = *dfc;
	printf("--- get Combined signal done ---\n");
	auto t8 = chrono::steady_clock::now();

	// ----- Elapsed Times ----------------------------------------------------------------------------------------
	
       	auto set_signals_time = std::chrono::duration_cast<std::chrono::microseconds>(t2- t1).count();
       	auto merge_buffer_time = std::chrono::duration_cast<std::chrono::microseconds>(t3- t2).count();
	auto auxiliary_time = std::chrono::duration_cast<std::chrono::microseconds>(t4- t3).count();
	auto init_sub_time = std::chrono::duration_cast<std::chrono::microseconds>(t5- t4).count();
	auto process_time = std::chrono::duration_cast<std::chrono::microseconds>(t6- t5).count();
	auto monitor_time = std::chrono::duration_cast<std::chrono::microseconds>(t7- t6).count();
	auto combined_time = std::chrono::duration_cast<std::chrono::microseconds>(t8- t7).count();
	auto core_time =   std::chrono::duration_cast<std::chrono::microseconds>(t7- t2).count();
	auto internal_tot =  std::chrono::duration_cast<std::chrono::microseconds>(t8- t1).count();
	

	printf(" \n **** Elapsed Time distributiuon **** \n");
	printf(" set signals + unpacking time = 	%.6f micros\n", double(set_signals_time)); 
	printf(" merge_buffer_time = 			%.6f micros\n", double(merge_buffer_time));
        printf(" auxiliary time = 			%.6f micros\n",	double(auxiliary_time));
	printf(" init_sub_time = 			%.6f micros\n", double(init_sub_time));
	printf(" process_time = 			%.6f micros\n", double(process_time));
	printf(" monitor_time = 			%.6f micros\n", double(monitor_time));
	printf(" getCombiend signal + packing  = 	%.6f micros\n", double(combined_time));
	printf(" Core time   = 				%.6f micros\n", double(core_time));
	printf(" Internal TOT time = 			%.6f micros \n", double(internal_tot));
	*/
	
	//	 Check files and variables  //////////////////////////////////////////////////////////////////////////////
	
	

	//inizialize output files 
	//ofstream s_interpolated ("./s_interpolated.txt");
	//ofstream s_rotated ("./s_rotated.txt");
	//ofstream s_combined ("./s_combined.txt");
	//ofstream chunk_d ("./chunk_delay.txt");
	//ofstream phi_check ("./phi_check");
	//ofstream weights ("./weights.txt");
	//ofstream fft_1_filtered ("./output_txt/fft_1_filtered");
	//ofstream fft_2_filtered ("./output_txt/fft_2_filtered");
	//ofstream snr1_file ("./output_txt/snr1");
	//ofstream pn1_file ("./output_txt/pn1");
	//ofstream snr2_file ("./output_txt/snr2");
	//ofstream pn2_file ("./output_txt/pn22");
	//ofstream snrc_file ("./output_txt/snrc");
	//s_interpolated.precision(10);
	//s_rotated.precision(10);
	//s_combined.precision(10);
	//chunk_d.precision(16);
	//phi_check.precision(16);
	//weights.precision(8);
	//fft_1_filtered.precision(6);
	//fft_2_filtered.precision(6);
	//snr1_file.precision(6);
	//snr2_file.precision(6);
	//snrc_file.precision(6);
	//pn1_file.precision(6);
	//pn2_file.precision(6);
	
	
	/*	
	for (int sub_iter = 0; sub_iter<num_subchunks; sub_iter++)
	{			
		//weights file
		
		snr1_file <<subchunk[sub_iter].SNR_1 <<endl;
		snr2_file <<subchunk[sub_iter].SNR_2 <<endl;
		snrc_file <<subchunk[sub_iter].SNR_c <<endl;
		pn1_file <<subchunk[sub_iter].N1 <<endl;
		pn2_file <<subchunk[sub_iter].N2 <<endl;
		

	}
	*/
	//not processed samples are set to zero
		
	/*
	if (ichunk == 0) //check the chunk you want 
	{
		
		vector<double> chunk_delay;
		vector<int> int_delay;
		vector<double> frac_delay;
		chunk_delay.resize(signal_1.samples.size());			
		int_delay.resize(signal_1.samples.size());			
		frac_delay.resize(signal_1.samples.size());			
		
		for (int ind=0; ind<signal_1.fft_filtered.size(); ind++)
		{
			//fft_1_filtered << real(signal_1.fft_filtered[ind]) <<"," <<imag(signal_1.fft_filtered[ind]) <<endl;
			//fft_2_filtered << real(signal_2.fft_filtered[ind]) <<"," <<imag(signal_2.fft_filtered[ind]) <<endl;
			
		}
		
		for (int sub_iter = 0; sub_iter<num_subchunks; sub_iter++)
		{
			
			//weights file
			//weights <<subchunk[sub_iter].w1 <<"          " <<subchunk[sub_iter].w2 <<endl;

			//usefull arrays
			for (int ind= subchunk[sub_iter].start; ind<subchunk[sub_iter].end; ind++)
			{
				chunk_delay[ind] = subchunk[sub_iter].AP_delay[ind-subchunk[sub_iter].start];
				int_delay[ind] = floor((double)chunk_delay[ind]*Fs);
				frac_delay[ind] = (double)chunk_delay[ind]*Fs - double(int_delay[ind]);
			}
		}
		
		for (int ind=0; ind<signal_1.samples.size(); ind++)

		{
			//s_interpolated<<signal_2.samples[ind+8000000] <<"          " <<signal_2.samples_interpolated[ind] <<endl;
			//chunk_d <<floor(double(ind)/Fs)+ fd.T0[0]  <<"     "   <<chunk_delay[ind] <<"          " <<int_delay[ind] <<"          " <<frac_delay[ind] <<"          " <<frac_delay[ind]*128 <<endl;
			s_rotated <<signal_2.samples_rotated[ind]  <<endl;
			//s_combined <<signal_c.samples[ind]  <<endl;
			
			//phi_check<<signal_1.Phi[ind] <<"          " <<signal_2.Phi[ind] <<"          "  <<(signal_2.Phi[ind]-signal_1.Phi[ind]) <<endl;
		}
		
		
	}	
	*/

	return 0;

}
