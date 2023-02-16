#include "module_FSC.h"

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

	//set signals according to chunks
	set_signals(data_flow_1, data_flow_2);
	printf("--- set signals done ---\n");
	printf("signal_1 sample size = %d, signal 2 sample size = %d \n", signal_1.samples.size(), signal_2.samples.size());
	printf("signal 1 T0 = %.10f, signal 2 T0 = %.10f \n", signal_1.T0, signal_2.T0);
	
	//merge buffers and update buffers for next step
	merge_buffers();
	printf("--- merge buffer done ---\n");
	printf("signal_1 + buffer sample size = %d, signal 2 + buffer  sample size = %d \n", signal_1.samples.size(), signal_2.samples.size());
	printf("fd records + buffer size = %d \n", fd.T0.size());
	printf("phase records + buffer size = %d , %d \n", signal_1.phaseLO_T0.size(), signal_2.phaseLO_T0.size());
	
	//----------------------------------------------------------------------------------------------------------------------
	//	Subchunk logic
		
	double Fs = signal_1.Fsampling;

	//set START and END of the entire process (on the chunk)
	int START, STOP;
	STOP = signal_1.samples.size() - int(init.buffer_time*signal_1.Fsampling);
	if (ichunk == 0)
	{
		START = int(init.buffer_time*signal_1.Fsampling); //can not process first part
	}
	else
	{
		START = 0;
	}
	int process_length = STOP - START;
	int minimum_subchunk = ceil(init.corr_time*signal_1.Fsampling);
	printf("Initial allcoated corr time = %d \n", minimum_subchunk);
	if (minimum_subchunk > process_length)
	{
		minimum_subchunk = process_length;
	}
	else
	{
	//algoritmo da controllare
	while ((double(process_length)/double(minimum_subchunk)) - floor(double(process_length)/double(minimum_subchunk)) != 0)
	{
		minimum_subchunk++;
	}
	if (minimum_subchunk > process_length)
	{
		minimum_subchunk = process_length;
	}
	}
	int num_subchunks = process_length/minimum_subchunk;
	
	printf("calculated subchunk length = %d \n", minimum_subchunk);
	printf("START = %d, STOP = %d \n", START, STOP);
	printf(" num_subchunks = %d \n", num_subchunks);


	//-------------------------------------------------------------------------------------------------------------------------
	
	//initSubchunks 
	initSubChunks();
	printf("--- init Sub Chunks done ---\n");
	printf("list of %d subchunks of %d length inizialized into FSC class\n", num_subchunks, minimum_subchunk);
	
	//inizialize processSuchunk outputs
	signal_2.samples_interpolated.resize(signal_1.samples.size());	//dove non processa mette zeri
	signal_2.samples_rotated.resize(signal_1.samples.size());	//dove non processa mette zeri
	//signal_1.Phi.resize(signal_1.samples.size());			//dove non processa mette zeri
	//signal_2.Phi.resize(signal_1.samples.size());			//dove non processa mette zeri
	signal_c.samples.resize(signal_1.samples.size());		//dove non processa mette zeri
		
	//processSubChunks
	//processSubChunks();
	processSubChunks_alternative();
	printf("--- process sub chunks done ---\n");


	//Save Reference time = time0 of first record of first chunk  
	TimeTag TimeTag0;
	if (ichunk == 0)
	{
		TimeTag0.year = data_flow_1.records[0].header.timetag0_year;
		TimeTag0.doy = data_flow_1.records[0].header.timetag0_doy;
		TimeTag0.sod = data_flow_1.records[0].header.timetag0_sod;
		TimeTag0.pico = data_flow_1.records[0].header.timetag0_pico;
	
	}
	       
	//getMonitor
        MonitorObject * tm = new MonitorObject[num_subchunks];
       	getMonitor(tm, TimeTag0);
        monitoring = tm;
	printf("--- get Monitor done ---\n");


	//getCombinedSignal
	DataFlow * dfc = new DataFlow;
	getCombinedSignal(dfc, TimeTag0);
	data_flow_c = *dfc;
	printf("--- get Combined signal done ---\n");

	
	//	 Check files and variables  //////////////////////////////////////////////////////////////////////////////
	
	

	//inizialize output files 
	//ofstream s_interpolated ("./s_interpolated.txt");
	//ofstream s_rotated ("./s_rotated.txt");
	//ofstream s_combined ("./s_combined.txt");
	//ofstream chunk_d ("./chunk_delay.txt");
	//ofstream phi_check ("./phi_check");
	//ofstream weights ("./weights.txt");
	ofstream fft_1_filtered ("./output_txt/fft_1_filtered");
	ofstream fft_2_filtered ("./output_txt/fft_2_filtered");
	//s_interpolated.precision(10);
	//s_rotated.precision(10);
	//s_combined.precision(10);
	//chunk_d.precision(16);
	//phi_check.precision(16);
	//weights.precision(8);
	fft_1_filtered.precision(6);
	fft_2_filtered.precision(6);
	
	//not processed samples are set to zero
		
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
			fft_1_filtered << real(signal_1.fft_filtered[ind]) <<"," <<imag(signal_1.fft_filtered[ind]) <<endl;
			fft_2_filtered << real(signal_2.fft_filtered[ind]) <<"," <<imag(signal_2.fft_filtered[ind]) <<endl;
			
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
			//s_rotated <<signal_2.samples_rotated[ind]  <<endl;
			//s_combined <<signal_c.samples[ind]  <<endl;
			
			//phi_check<<signal_1.Phi[ind] <<"          " <<signal_2.Phi[ind] <<"          "  <<(signal_2.Phi[ind]-signal_1.Phi[ind]) <<endl;
		}
		
		
	}	
	

	return 0;

}
