//#include "module_FSC.h"
#include "correlator_utils.h"

//Method of FSC class
//
//INPUT:
// 	DataFlow &data_flow_1			reference to DataFlow obj of S1
// 	DataFlow &data_flow_2			reference to DataFlow obj of S2
//OUTPUT:
// 	DataFlow &data_flow_2			reference to DataFlow obj of the combined signal
// 	vector<MonitorObject> &monitoring	reference to a vector of MonitorObject / length of processed subchunk
//
//It calls the following functions:
//	set_signals(...)
//	merge_buffers()
//	nitSubChunks()
//	processSubChunks()
//	getMonitor(...)
//	getCombinedSignal(...)


int FSC::RUN(DataFlow &data_flow_1, DataFlow &data_flow_2, DataFlow &data_flow_c, vector<MonitorObject> &monitoring)
{	
	
	// SINGLE STATION ----------------------------------------------------------------------------------------------------------------
	if (init.single_station)
	{
		printf("\n IN SINGLE STATION CASE \n");
	
		// set data_flow_c = data_flow_1 for the demodulator
		data_flow_c.chunk_header.carrier_offset = data_flow_1.chunk_header.carrier_offset;
		data_flow_c.chunk_header.carrier_rate = data_flow_1.chunk_header.carrier_rate;
		data_flow_c.chunk_header.is_symbolstream = data_flow_1.chunk_header.is_symbolstream;
		data_flow_c.chunk_header.nBitQ_in = data_flow_1.chunk_header.nBitQ_in;
		if (data_flow_c.chunk_header.nBitQ_in == 2) {
			data_flow_c.chunk_header.nBitQ_out = 3; 
		}
		else data_flow_c.chunk_header.nBitQ_out = 8;
		data_flow_c.chunk_header.nrecords = data_flow_1.chunk_header.nrecords;
		

		data_flow_c.records.resize(data_flow_c.chunk_header.nrecords);
		for (int rec=0; rec<data_flow_c.chunk_header.nrecords; rec++)
		{
			data_flow_c.records[rec].header.nsamples = data_flow_1.records[rec].header.nsamples;
			data_flow_c.records[rec].header.timetag0_year = data_flow_1.records[rec].header.timetag0_year;
			data_flow_c.records[rec].header.timetag0_doy = data_flow_1.records[rec].header.timetag0_doy;
			data_flow_c.records[rec].header.timetag0_sod = data_flow_1.records[rec].header.timetag0_sod;
			data_flow_c.records[rec].header.timetag0_pico = data_flow_1.records[rec].header.timetag0_pico;
			data_flow_c.records[rec].data.samples.resize(data_flow_1.records[rec].data.samples.size());
			for (int ind=0; ind<data_flow_1.records[rec].data.samples.size(); ind++)
			{
				data_flow_c.records[rec].data.samples[ind] = data_flow_1.records[rec].data.samples[ind];
			}

		}

		// UPDATE ICHUNK -------------------------
		ichunk++;
		// --------------------------------------
		return 0;

	}
	// -----------------------------------------------------------------------------------------------------------------------------------

	//printf("\n IN DOUBLE STATION CASE \n");
	auto t1 = chrono::steady_clock::now();	
	
	//set signals according to chunks
	this->set_signals(data_flow_1, data_flow_2);
	printf("--- set signals done ---\n");
	auto t2 = chrono::steady_clock::now();
	//merge buffers and update buffers for next step
	this->merge_buffers();
	std::cout << "Signal stats after merge buffers" << std::endl;
	std::cout << "signal_1.samples.size() = " << signal_1.samples.size() << std::endl;
	std::cout << "signal_2.samples.size() = " << signal_2.samples.size() << std::endl;
	printf("--- merge buffer done ---\n");
	auto t3 = chrono::steady_clock::now();

	// FREE memory from input data flow
	for (int rec=0; rec<data_flow_1.chunk_header.nrecords; rec++) {
		vector<int8_t>().swap(data_flow_1.records[rec].data.samples);
	}
	for (int rec=0; rec<data_flow_2.chunk_header.nrecords; rec++) {
		vector<int8_t>().swap(data_flow_2.records[rec].data.samples);
	}

	//----------------------------------------------------------------------------------------------------------------------
	// Subchunk logic
	double Fs = signal_1.Fsampling;
	int SL = signal_1.samples.size();
	int bL = int(init.buffer_time*Fs);
	
	int START, STOP;
	if (ichunk == 0)
	{
		START = bL;
	}
	else
	{
		START = 0;
	}

	STOP = SL - bL;
	int process_length = STOP - START;
	int subchunk_length = int(init.corr_time*Fs);
	int num_subchunks = process_length/subchunk_length;
		
	//printf("START = %d, STOP = %d, subchunk_length = %d, num_subchunks = %d \n", START, STOP, subchunk_length, num_subchunks);
	//-------------------------------------------------------------------------------------------------------------------------
	auto t4 = chrono::steady_clock::now();
	
	//initSubchunks 
	this->initSubChunks(START, STOP);
	printf("--- init Sub Chunks done ---\n");
	auto t5 = chrono::steady_clock::now();
	
	//inizialize processSuchunk outputs : zero where not processed beacuse of buffer
	signal_2.samples_interpolated.resize(signal_1.samples.size());	
	signal_2.samples_rotated.resize(signal_1.samples.size());		
	signal_2.samples_rot_requantized.resize(signal_1.samples.size()); //TODO : test, it will be deleted		
	signal_c.samples.resize(signal_1.samples.size());
	//! warning : use of a lot of memory					
	if (init.comb_is_FFSC()) {
		signal_1.samples_stopped.resize(signal_1.samples.size());
		signal_2.samples_stopped.resize(signal_1.samples.size());
	}

	/*
	std::cout << "********************* REMANENT CARRIER DEMODULATOR BEFORE PROCESS FUNCTION (signal 1) ********************" << std::endl;
    	std::cout << "Carrier frequency Now [Hz]		"<< std::setprecision(5) << signal_1.rem_carr_demod.GetCarrierFrequencyNow()	<< std::endl;
    	std::cout << "Carrier Loop Bandwidth [Hz]		"<< std::setprecision(5) << signal_1.rem_carr_demod.GetCarrierLoopBWHz()	<< std::endl;
    	std::cout << "Carrier Lock Quality			"<< std::setprecision(5) << signal_1.rem_carr_demod.GetCarrierLockQuality()	<< std::endl;
	std::cout << "Carrier Loop Acquisition BW [Hz]		"<< std::setprecision(5) << signal_1.rem_carr_demod.GetCarrierAcqLoopBWHz()	<< std::endl;
	std::cout << "Carrier Lock Threshold			"<< std::setprecision(5) << signal_1.rem_carr_demod.GetCarrierLockThreshold() << std::endl;
	//std::cout << "Carrier Loop Dumping Factor		"<< std::setprecision(5) << signal_1.rem_carr_demod.GetCarrierLoopDF()	<< std::endl;
	//std::cout << "Carrier Narrow Status			"<< std::setprecision(5) << signal_1.rem_carr_demod.GetCarrierNarrowStatus()  << std::endl;
	std::cout << "Carrier Lock Status			"<< std::setprecision(5) << signal_1.rem_carr_demod.GetCarrierLockStatus()	<< std::endl;
	//std::cout << "Carrier Phase Increment cycles/sample	"<< std::setprecision(5) << signal_1.rem_carr_demod.GetCarrierNCOPhaseInc()	<< std::endl;
	std::cout << "Carrier Offset Freq [Hz]			"<< std::setprecision(5) << signal_1.rem_carr_demod.GetCarrierOffsetFreq()	<< std::endl;
	std::cout << "Carrier Predicted Freq [Hz]		"<< std::setprecision(5) << signal_1.rem_carr_demod.GetCarrierPreditedFreq()	<< std::endl;
	std::cout << "Carrier Predicted Rate [Hz/s]		"<< std::setprecision(5) << signal_1.rem_carr_demod.GetCarrierPreditedRate() 	<< std::endl;
	std::cout << "Carrier Rest Freq [Hz]			"<< std::setprecision(5) << signal_1.rem_carr_demod.GetCarrierRestFrequency()	<< std::endl;
	std::cout << "C/N0 Est [dB]				"<< std::setprecision(5) << signal_1.rem_carr_demod.GetCNoEstdB() 		<< std::endl;
	//std::cout << "Input Format				"<< std::setprecision(5) << signal_1.rem_carr_demod.GetInputFormat() 		<< std::endl;
	//std::cout << "Input Gain				"<< std::setprecision(5) << signal_1.rem_carr_demod.GetInputGain() 		<< std::endl;
	//std::cout << "Integrated Doppler Phase (revs)		"<< std::setprecision(5) << signal_1.rem_carr_demod.GetIntegratedDopplerPhase() << std::endl;
	//std::cout << "Current number of carrier cycles		"<< std::setprecision(5) << signal_1.rem_carr_demod.GetIntegratedDopplerRevs() << std::endl;
	std::cout << "Loop Filter Decimation			"<< std::setprecision(5) << signal_1.rem_carr_demod.GetLoopFilterDecimation()	<< std::endl;
	//std::cout << "Quantization input Bits			"<< std::setprecision(5) << signal_1.rem_carr_demod.GetNosInputBits() << std::endl;
	std::cout << "Sampling rate [Hz]			"<< std::setprecision(5) << signal_1.rem_carr_demod.GetSamplingRate()<< std::endl;
	std::cout << "SNR Est [dB]				"<< std::setprecision(5) << signal_1.rem_carr_demod.GetSNREstdB() << std::endl;
	std::cout << "Using Demod C/N0 Estimate ?		"<< std::setprecision(5) << signal_1.rem_carr_demod.GetUseUseDemodCNoEstimate() << std::endl;
    	std::cout << "********************* REMANENT CARRIER DEMODULATOR BEFORE PROCESS FUNCTION (signal 2) ********************" << std::endl;
    	std::cout << "Carrier frequency Now [Hz]		"<< std::setprecision(5) << signal_2.rem_carr_demod.GetCarrierFrequencyNow()	<< std::endl;
    	std::cout << "Carrier Loop Bandwidth [Hz]		"<< std::setprecision(5) << signal_2.rem_carr_demod.GetCarrierLoopBWHz()	<< std::endl;
    	std::cout << "Carrier Lock Quality			"<< std::setprecision(5) << signal_2.rem_carr_demod.GetCarrierLockQuality()	<< std::endl;
	std::cout << "Carrier Loop Acquisition BW [Hz]		"<< std::setprecision(5) << signal_2.rem_carr_demod.GetCarrierAcqLoopBWHz()	<< std::endl;
	std::cout << "Carrier Lock Threshold			"<< std::setprecision(5) << signal_2.rem_carr_demod.GetCarrierLockThreshold() << std::endl;
	//std::cout << "Carrier Loop Dumping Factor		"<< std::setprecision(5) << signal_2.rem_carr_demod.GetCarrierLoopDF()	<< std::endl;
	//std::cout << "Carrier Narrow Status			"<< std::setprecision(5) << signal_2.rem_carr_demod.GetCarrierNarrowStatus()  << std::endl;
	std::cout << "Carrier Lock Status			"<< std::setprecision(5) << signal_2.rem_carr_demod.GetCarrierLockStatus()	<< std::endl;
	//std::cout << "Carrier Phase Increment cycles/sample	"<< std::setprecision(5) << signal_2.rem_carr_demod.GetCarrierNCOPhaseInc()	<< std::endl;
	std::cout << "Carrier Offset Freq [Hz]			"<< std::setprecision(5) << signal_2.rem_carr_demod.GetCarrierOffsetFreq()	<< std::endl;
	std::cout << "Carrier Predicted Freq [Hz]		"<< std::setprecision(5) << signal_2.rem_carr_demod.GetCarrierPreditedFreq()	<< std::endl;
	std::cout << "Carrier Predicted Rate [Hz/s]		"<< std::setprecision(5) << signal_2.rem_carr_demod.GetCarrierPreditedRate() 	<< std::endl;
	std::cout << "Carrier Rest Freq [Hz]			"<< std::setprecision(5) << signal_2.rem_carr_demod.GetCarrierRestFrequency()	<< std::endl;
	std::cout << "C/N0 Est [dB]				"<< std::setprecision(5) << signal_2.rem_carr_demod.GetCNoEstdB() 		<< std::endl;
	//std::cout << "Input Format				"<< std::setprecision(5) << signal_2.rem_carr_demod.GetInputFormat() 		<< std::endl;
	//std::cout << "Input Gain				"<< std::setprecision(5) << signal_2.rem_carr_demod.GetInputGain() 		<< std::endl;
	//std::cout << "Integrated Doppler Phase (revs)		"<< std::setprecision(5) << signal_2.rem_carr_demod.GetIntegratedDopplerPhase() << std::endl;
	//std::cout << "Current number of carrier cycles		"<< std::setprecision(5) << signal_2.rem_carr_demod.GetIntegratedDopplerRevs() << std::endl;
	std::cout << "Loop Filter Decimation			"<< std::setprecision(5) << signal_2.rem_carr_demod.GetLoopFilterDecimation()	<< std::endl;
	//std::cout << "Quantization input Bits			"<< std::setprecision(5) << signal_2.rem_carr_demod.GetNosInputBits() << std::endl;
	std::cout << "Sampling rate [Hz]			"<< std::setprecision(5) << signal_2.rem_carr_demod.GetSamplingRate()<< std::endl;
	std::cout << "SNR Est [dB]				"<< std::setprecision(5) << signal_2.rem_carr_demod.GetSNREstdB() << std::endl;
	std::cout << "Using Demod C/N0 Estimate ?		"<< std::setprecision(5) << signal_2.rem_carr_demod.GetUseUseDemodCNoEstimate() << std::endl;
	*/

	//processSubChunks
	int res=this->process(START, STOP);
	if (res!=0) {
		return res;
	}
 	auto t6 = chrono::steady_clock::now();
	
	// free useless memory into signal_1 and signal_2
	this->signal_1.free_useless_vectors();
	this->signal_2.free_useless_vectors();
	printf("--- process sub chunks done ---\n");

	//getMonitor
	this->getMonitor(START, STOP, monitoring);
	printf("--- get Monitor done ---\n");
	auto t7 = chrono::steady_clock::now();

	//getCombinedSignal
	DataFlow * dfc = new DataFlow;
	dfc->chunk_header.nBitQ_in = data_flow_1.chunk_header.nBitQ_out; 
	dfc->chunk_header.nBitQ_out = 8; //fsc 
	this->getCombinedSignal(START, STOP, dfc);
	data_flow_c = *dfc;
	data_flow_c.chunk_header.carrier_rate = data_flow_1.chunk_header.carrier_rate;
	data_flow_c.chunk_header.carrier_offset = data_flow_1.chunk_header.carrier_offset;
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
	
	/*
	// print elapsed times only for second chunk (as reference)
	if (ichunk < 2)
	{
		printf(" \n ****Elapsed Time distributiuon **** \n");
		printf(" set signals + unpacking time = 	%.6f micros\n", double(set_signals_time)); 
		printf(" merge_buffer_time = 			%.6f micros\n", double(merge_buffer_time));
        	printf(" auxiliary time = 			%.6f micros\n",	double(auxiliary_time));
		printf(" init_sub_time = 			%.6f micros\n", double(init_sub_time));
		printf(" process_time = 			%.6f micros\n", double(process_time));
		printf(" monitor_time = 			%.6f micros\n", double(monitor_time));
		printf(" getCombiend signal + packing  = 	%.6f micros\n", double(combined_time));
		printf(" Core time   = 				%.6f micros\n", double(core_time));
		printf(" Internal TOT time = 			%.6f micros \n", double(internal_tot));
	}
	*/
	//	 Check files and variables  //////////////////////////////////////////////////////////////////////////////

	//inizialize output files 
	//ofstream weights ("./weights.txt");
	//ofstream fft_1_filtered ("./output_txt/fft_1_filtered");
	//ofstream fft_2_filtered ("./output_txt/fft_2_filtered");
	//ofstream snr1_file ("./output_txt/snr1");
	//ofstream pn1_file ("./output_txt/pn1");
	//ofstream snr2_file ("./output_txt/snr2");
	//ofstream pn2_file ("./output_txt/pn22");
	//ofstream snrc_file ("./output_txt/snrc");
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

		}
		
		
		
	}	
	*/

	// UPDATE ICHUNK -------------------------
		ichunk++;
	// ---------------------------------------
	//destroy dataflow created before (dfc)
	delete dfc;

	// free useless memory into signal_c
	this->signal_c.free_useless_vectors();

	
	return 0;

}
