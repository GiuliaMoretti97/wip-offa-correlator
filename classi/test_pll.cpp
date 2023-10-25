#include "RDEFFiles_module.h"
#include "TransferClasses.h"
#include "correlator_utils.h"

#include "PLL.h"
// #include "RCDemod_pll.h"
// #include "NCO_pll.h"
// #include "CICM2_pll.h"
// #include "LoopFilter2_pll.h"
// #include "PhaseRotator_pll.h"


const double clight = 299792.458; //Km/s

int main()
{
	
	FILE * out_1 = fopen("./output/pll_output.txt", "w");
	FILE * out_2 = fopen("./output/fft_pll_bb.txt", "w");
	FILE * out_3 = fopen("./output/fft_pll_sig.txt", "w");
	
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
	int DR = 100;

	// Inizialize DataFlow (1 and 2)
	DataFlow data_flow_1;
	DataFlow data_flow_2;
	
	// INPUT SETTING -------------------------------------------------------------------------------------------- 
	
	
	string path_1 = "/home/giulia/SIMULATOR/sub-cor-02_03/SIMSn001tSsCB11r00c01-23019101010.prd";		 //50kHz
	string path_2 = "/home/giulia/SIMULATOR/sub-cor-02_03/SIMSn001tSsMG11r00c01-23019101010.prd";		 //50kHz

	printf("Testing PLL on RDEF files: \n");
	printf("RDEF_1 : %s", path_1.c_str());
	printf("RDEF_2 : %s", path_2.c_str());
	
	fstream file_1 (path_1, std::ios::in | std::ios::binary);
	fstream file_2 (path_2, std::ios::in | std::ios::binary);
	int nrecords =0;
	RDEF_align(file_1, file_2, init, data_flow_1, data_flow_2, nrecords);
	int chunks = init.total_time_span/init.time_span;

	// RDEF READER (FUNCTION CALL) -----------------------------------------------------------------------------	
	file_1.seekg(0,file_1.beg);
	file_2.seekg(0,file_2.beg);
	int flag_1, flag_2;
	int fi_1, fi_2;
	// --------------------------------------------------------------------------------------------------------
	// data_flow_1 is empty 
	// data_flow_2 is empty

	// INIT REMANENT CARRIER DEMODULATOR

	double CarrierAcqBWHz = init.acquisition_bw;        	// my input carrier acquisition bw
        int InBits = init.sample_size;				// quantization bits
	double BitRateHz = init.sym_rate;			// symbol rate
        int InFormat = 2;                       		// ok two complement
        double FRate = 0;  					// Carrier Rate 
        double Fc = 0; 						// Carrier Offset
        double BW = init.tracking_bw;				// my input tracking bw
	double s_n0 = 39.34;	//simulated
    	double CN0dB = s_n0 + 20*log10(cos(init.mod_idx));

	//RCDemod remantent_carrier(init.sampling_rate);			//Inti with sampling rate
	RCDemod remantent_carrier(init.sampling_rate);
        remantent_carrier.SetCarrierAcqLoopBWHz(CarrierAcqBWHz);	//!< @param BW Carrier Loop Bandwidth used during acquisition in Hertz
        //remantent_carrier.SetCarrierLoopDF(DF);			//!< @param DF sets the desired nominal Carrier loop Damping Factor
        remantent_carrier.SetCarrierPreditedRate(FRate);		//!< @param FRate is predicted carrier rate in Hertz/sec
        remantent_carrier.SetCarrierRestFrequency(Fc);			//!< @param  Fc Nominal Carrier Rest frequency in Hertz.
        remantent_carrier.SetCarrierTrackLoopBWHz(BW);			//!< @param BW Carrier Loop Bandwidth used during tracking in Hertz
        remantent_carrier.SetInputType(InBits, InFormat);		//!  @param  InBits Number of input bits, @param InFormat 1 for Ones complement, 2 for twos Complement
        remantent_carrier.SetLoopFilterDecimation(DR);			//!< @param DR Decimation Ratio, Number of samples between each iteration of Carrier Loop Filters, Fs/DR should be at least 50 times the loop bandwidth.
	remantent_carrier.SetAssumedCNodB(CN0dB);
	//remantent_carrier.SetUseDemodCNoEstimate(true);
	remantent_carrier.SetCarrierLockThreshold(-0.10);
	remantent_carrier.SetCarrierUnLockThreshold(-0.20);
	
	printf("\n----- INIT OBJECT -----\n");
	init.print();
	printf("\n-----------------------\n");
	std::cout << "********** DEMOD SETTINGS *********" << std::endl;
	std::cout << "CarrierAcqBWHz	"<< CarrierAcqBWHz << std::endl;
	std::cout << "InBits		"<< InBits << std::endl;
	std::cout << "BitRateHz		"<< BitRateHz << std::endl;
	std::cout << "InFormat		"<< InFormat << std::endl;
	std::cout << "DR		"<< DR << std::endl;
	std::cout << "FRate		"<< FRate << std::endl;
	std::cout << "Fc		"<< Fc << std::endl;
	std::cout << "BW		"<< BW << std::endl;

	// PRINT RC INFO
	std::cout << "********** INITIAL REMANENT CARRIER DEMODULATOR (BEFORE PLL) *********" << std::endl;
    	std::cout << "Carrier frequency Now [Hz]		"<< std::setprecision(5) << remantent_carrier.GetCarrierFrequencyNow()	<< std::endl;
    	std::cout << "Carrier Loop Bandwidth [Hz]		"<< std::setprecision(5) << remantent_carrier.GetCarrierLoopBWHz()	<< std::endl;
    	std::cout << "Carrier Lock Quality			"<< std::setprecision(5) << remantent_carrier.GetCarrierLockQuality()	<< std::endl;
	std::cout << "Carrier Loop Acquisition BW [Hz]		"<< std::setprecision(5) << remantent_carrier.GetCarrierAcqLoopBWHz()	<< std::endl;
	std::cout << "Carrier Lock Threshold			"<< std::setprecision(5) << remantent_carrier.GetCarrierLockThreshold() << std::endl;
	std::cout << "Carrier Loop Dumping Factor		"<< std::setprecision(5) << remantent_carrier.GetCarrierLoopDF()	<< std::endl;
	std::cout << "Carrier Narrow Status			"<< std::setprecision(5) << remantent_carrier.GetCarrierNarrowStatus()  << std::endl;
	std::cout << "Carrier Lock Status			"<< std::setprecision(5) << remantent_carrier.GetCarrierLockStatus()	<< std::endl;
	std::cout << "Carrier Phase Increment cycles/sample	"<< std::setprecision(5) << remantent_carrier.GetCarrierNCOPhaseInc()	<< std::endl;
	std::cout << "Carrier Offset Freq [Hz]			"<< std::setprecision(5) << remantent_carrier.GetCarrierOffsetFreq()	<< std::endl;
	std::cout << "Carrier Predicted Freq [Hz]		"<< std::setprecision(5) << remantent_carrier.GetCarrierPreditedFreq()	<< std::endl;
	std::cout << "Carrier Predicted Rate [Hz/s]		"<< std::setprecision(5) << remantent_carrier.GetCarrierPreditedRate() 	<< std::endl;
	std::cout << "Carrier Rest Freq [Hz]			"<< std::setprecision(5) << remantent_carrier.GetCarrierRestFrequency()	<< std::endl;
	std::cout << "C/N0 Est [dB]				"<< std::setprecision(5) << remantent_carrier.GetCNoEstdB() 		<< std::endl;
	std::cout << "Input Format				"<< std::setprecision(5) << remantent_carrier.GetInputFormat() 		<< std::endl;
	std::cout << "Input Gain				"<< std::setprecision(5) << remantent_carrier.GetInputGain() 		<< std::endl;
	std::cout << "Integrated Doppler Phase (revs)		"<< std::setprecision(5) << remantent_carrier.GetIntegratedDopplerPhase() << std::endl;
	std::cout << "Current number of carrier cycles		"<< std::setprecision(5) << remantent_carrier.GetIntegratedDopplerRevs() << std::endl;
	std::cout << "Loop Filter Decimation			"<< std::setprecision(5) << remantent_carrier.GetLoopFilterDecimation()	<< std::endl;
	std::cout << "Quantization input Bits			"<< std::setprecision(5) << remantent_carrier.GetNosInputBits() << std::endl;
	std::cout << "Sampling rate [Hz]			"<< std::setprecision(5) << remantent_carrier.GetSamplingRate()<< std::endl;
	std::cout << "SNR Est [dB]				"<< std::setprecision(5) << remantent_carrier.GetSNREstdB() << std::endl;
	std::cout << "Using Demod C/N0 Estimate ?		"<< std::setprecision(5) << remantent_carrier.GetUseUseDemodCNoEstimate() << std::endl;

	int tot_samples = init.time_span*init.sampling_rate;
	printf("\nTotal number of samples : %d\n", tot_samples);

	// FIRS RDEF ONLY
	flag_1 = 0;
	fi_1 = 0;
	// AUXILIARY INPUT TO TEST 1 RECORD
	int plot_rec = 5;
	vector< complex<float> > signal; //input signal
	vector< complex<float> > signal_1; //to do fft
	vector< complex<float> > BBsignal; //output signal
	vector< complex<float> > BBsignal_1; //to do fft
	vector<float> pll_phase_list; //output carrier phase
	float carrier_offset, carrier_fr_now; //carrier offset , carrier frequency
	int current_record;
	float mean = 0.0;
	float BBmean = 0.0;
	
	for (int iter=0; iter<5; iter++)
	{
		printf("Processsing iteration number %d, Read RDEF flag : %d\n", iter, flag_1);
		data_flow_1 = {};	
		RDEF_read_pro(file_1, init.seconds2skip_A, init.time_span, data_flow_1, flag_1, fi_1);
		
		printf("\n... PLL Started ...\n");
		// ---------------------------------------------------------------------------------------------------------
		for (int rec=0; rec<data_flow_1.chunk_header.nrecords; rec++)
		{
			current_record=iter*init.time_span + rec;
			// AUXILIARY INPUT TO TEST 1 RECORD
			signal = {};
			signal_1 = {};
			for (int ind=0; ind<2*data_flow_1.records[rec].header.nsamples; ind+=2)
			{
				float i = float(data_flow_1.records[rec].data.samples[ind]) + 0.5;
				float q = float(data_flow_1.records[rec].data.samples[ind+1]) + 0.5;
				signal.push_back( complex<float> (i,q));
				
				if (current_record==plot_rec) { signal_1.push_back( complex<float> (i,q)); }
			}

			// LOOP TO TEST 1 RECORD
			BBsignal.resize(data_flow_1.records[rec].header.nsamples);
			BBsignal_1.resize(data_flow_1.records[rec].header.nsamples);
			pll_phase_list.resize(data_flow_1.records[rec].header.nsamples);
			float carrier_offset, carrier_fr_now, carrier_lock_quality;
			bool old_lock, new_lock, carrier_lock;
			// check values before clock
			carrier_offset = remantent_carrier.GetCarrierOffsetFreq();
			carrier_fr_now = remantent_carrier.GetCarrierFrequencyNow();
			carrier_lock = remantent_carrier.GetCarrierLockStatus();
			carrier_lock_quality = remantent_carrier.GetCarrierLockQuality();
        		for (int ind=0; ind<data_flow_1.records[rec].header.nsamples; ind++)
        		{
				float i_in, q_in, i_bb, q_bb;

                		i_in = real(signal[ind]);
                		q_in = imag(signal[ind]);

				old_lock = remantent_carrier.GetCarrierLockStatus();
                		pll_phase_list[ind] = remantent_carrier.Clock(i_in, q_in, i_bb, q_bb); 
				new_lock = remantent_carrier.GetCarrierLockStatus();
				if (!old_lock && new_lock) {
					printf("\n LOCKED AT SAMPLE %d OF RECORD %d, chunk\n", ind, rec, iter);
				}

                		BBsignal[ind] = complex<float>(i_bb, q_bb);  
                		if (current_record==plot_rec) { BBsignal_1[ind] = BBsignal[ind]; }

				mean+= sqrt(norm(signal[ind]));
				BBmean+= sqrt(norm(BBsignal[ind]));
        		}
			fprintf(out_1, "%-.6e\t\t%.6e\t%d\t%.6f\n", carrier_offset, carrier_fr_now, carrier_lock, carrier_lock_quality);

			if (current_record==plot_rec)
			{	
				printf("Making FFT of record %d", current_record);
				// SPECTRUM --------------------------------------------------------------
				int N;
				int tot_samples = data_flow_1.records[rec].header.nsamples;
				vector< complex<float> > fft_s;
				vector< complex<float> > fft_bb;
				vector<float> fft_norm_s;
				vector<float> fft_norm_bb;
				vector<float> X;
				closestPow2(tot_samples, N);
				float dx = float(init.sampling_rate)/float(N);	
				for (int i=0; i<N; i++)
				{
					X.push_back( -float(init.sampling_rate)/2.0 + dx*i );
				}
				for (int ind=tot_samples; ind<N; ind++)
				{
					signal_1.push_back(0.0);
					BBsignal_1.push_back(0.0);
				}

				printf("tot nsamples = %d, N = %d \n", tot_samples, N);
				fft(1, BBsignal_1, N, fft_bb);	// FFT of Base Band Signal
				fft(1, signal_1, N, fft_s);	// FFT of Original Signal	
				fft_norm_s.resize(N);
				fft_norm_bb.resize(N);
				for (int ind=0; ind<N; ind++)
				{

					if (ind< N/2)
					{       	
						fft_norm_s[ind] = norm( fft_s[ind+N/2] )/float(N);
						fft_norm_bb[ind] = norm( fft_bb[ind+N/2] )/float(N);
					}
					else
					{
						fft_norm_s[ind] = norm( fft_s[ind-N/2] )/float(N);
						fft_norm_bb[ind] = norm( fft_bb[ind-N/2] )/float(N);
					}
				}

				int ind_max_ss = max_element(fft_norm_s.begin(), fft_norm_s.end()) - fft_norm_s.begin();
				int ind_max_bb = max_element(fft_norm_bb.begin(), fft_norm_bb.end()) - fft_norm_bb.begin();
				double max_ss = fft_norm_s[ind_max_ss];
				double max_bb = fft_norm_s[ind_max_bb];

				for (int ind=0; ind<N; ind++)
				{
					fprintf(out_2, "%-f\t\t%f\n", X[ind], fft_norm_bb[ind]);
					fprintf(out_3, "%-f\t\t%f\n", X[ind], fft_norm_s[ind]);
				} 

        			printf("Max of FFT norm of the Signal is %.6f at index %d, corresponding to f = %.6f\n", max_ss, ind_max_ss, X[ind_max_ss]);
        			printf("Max of FFT norm of the BB-Signal is %.6f at index %d, corresponding to f = %.6f\n", max_bb, ind_max_bb, X[ind_max_bb]);

			}

			
		}

		printf("\n... PLL Finished ...\n");

	}

	printf("\nMean of the signal : %.6f\n", mean/float(tot_samples));
	printf("\nMean of the BB signal : %.6f\n", BBmean/float(tot_samples));

	// OUTPUT
	std::cout << "********** REMANENT CARRIER DEMODULATOR AT THE END OF PLL*********" << std::endl;
    	std::cout << "Carrier frequency Now [Hz]		"<< std::setprecision(5) << remantent_carrier.GetCarrierFrequencyNow() << std::endl;
    	std::cout << "Carrier Loop Bandwidth [Hz]		"<< std::setprecision(5) << remantent_carrier.GetCarrierLoopBWHz()     << std::endl;
    	std::cout << "Carrier Lock Quality			"<< std::setprecision(5) << remantent_carrier.GetCarrierLockQuality()  << std::endl;
	std::cout << "Carrier Loop Acquisition BW [Hz]		"<< std::setprecision(5) << remantent_carrier.GetCarrierAcqLoopBWHz()  << std::endl;
	std::cout << "Carrier Lock Threshold			"<< std::setprecision(5) << remantent_carrier.GetCarrierLockThreshold() << std::endl;
	std::cout << "Carrier Loop Dumping Factor		"<< std::setprecision(5) << remantent_carrier.GetCarrierLoopDF()<< std::endl;
	std::cout << "Carrier Narrow Status			"<< std::setprecision(5) << remantent_carrier.GetCarrierNarrowStatus()  << std::endl;
	std::cout << "Carrier Lock Status			"<< std::setprecision(5) << remantent_carrier.GetCarrierLockStatus()  << std::endl;
	std::cout << "Carrier Phase Increment cycles/sample	"<< std::setprecision(5) << remantent_carrier.GetCarrierNCOPhaseInc() << std::endl;
	std::cout << "Carrier Offset Freq [Hz]			"<< std::setprecision(5) << remantent_carrier.GetCarrierOffsetFreq() << std::endl;
	std::cout << "Carrier Predicted Freq [Hz]		"<< std::setprecision(5) << remantent_carrier.GetCarrierPreditedFreq()<< std::endl;
	std::cout << "Carrier Predicted Rate [Hz/s]		"<< std::setprecision(5) << remantent_carrier.GetCarrierPreditedRate() << std::endl;
	std::cout << "Carrier Rest Freq [Hz]			"<< std::setprecision(5) << remantent_carrier.GetCarrierRestFrequency()<< std::endl;
	std::cout << "C/N0 Est [dB]				"<< std::setprecision(5) << remantent_carrier.GetCNoEstdB() << std::endl;
	std::cout << "Input Format				"<< std::setprecision(5) << remantent_carrier.GetInputFormat() << std::endl;
	std::cout << "Input Gain				"<< std::setprecision(5) << remantent_carrier.GetInputGain() << std::endl;
	std::cout << "Integrated Doppler Phase (revs)		"<< std::setprecision(5) << remantent_carrier.GetIntegratedDopplerPhase() << std::endl;
	std::cout << "Current number of carrier cycles		"<< std::setprecision(5) << remantent_carrier.GetIntegratedDopplerRevs() << std::endl;
	std::cout << "Loop Filter Decimation			"<< std::setprecision(5) << remantent_carrier.GetLoopFilterDecimation()<< std::endl;
	std::cout << "Quantization input Bits			"<< std::setprecision(5) << remantent_carrier.GetNosInputBits() << std::endl;
	std::cout << "Sampling rate [Hz]			"<< std::setprecision(5) << remantent_carrier.GetSamplingRate()<< std::endl;
	std::cout << "SNR Est [dB]				"<< std::setprecision(5) << remantent_carrier.GetSNREstdB() << std::endl;
	std::cout << "Using Demod C/N0 Estimate ?		"<< std::setprecision(5) << remantent_carrier.GetUseUseDemodCNoEstimate() << std::endl;

 	/* printf("\nMaking FFT of last record\n");
	// SPECTRUM --------------------------------------------------------------
	int N;
	int tot_samples = data_flow_1.records[plot_rec-1].header.nsamples;
	vector< complex<float> > fft_s;
	vector< complex<float> > fft_bb;
	vector<float> fft_norm_s;
	vector<float> fft_norm_bb;
	vector<float> X;
	closestPow2(tot_samples, N);
	float dx = float(init.sampling_rate)/float(N);	
	for (int i=0; i<N; i++)
	{
		X.push_back( -float(init.sampling_rate)/2.0 + dx*i );
	}
	for (int ind=tot_samples; ind<N; ind++)
	{
		signal_1.push_back(0.0);
		BBsignal_1.push_back(0.0);
	}

	printf("tot nsamples = %d, N = %d \n", tot_samples, N);
	fft(1, BBsignal_1, N, fft_bb);	// FFT of Base Band Signal
	fft(1, signal_1, N, fft_s);	// FFT of Original Signal	
	fft_norm_s.resize(N);
	fft_norm_bb.resize(N);
	for (int ind=0; ind<N; ind++)
	{
		
		if (ind< N/2)
		{       	
			fft_norm_s[ind] = norm( fft_s[ind+N/2] )/float(N);
			fft_norm_bb[ind] = norm( fft_bb[ind+N/2] )/float(N);
		}
		else
		{
			fft_norm_s[ind] = norm( fft_s[ind-N/2] )/float(N);
			fft_norm_bb[ind] = norm( fft_bb[ind-N/2] )/float(N);
		}
	}
 */
/* 	int ind_max_ss = max_element(fft_norm_s.begin(), fft_norm_s.end()) - fft_norm_s.begin();
	int ind_max_bb = max_element(fft_norm_bb.begin(), fft_norm_bb.end()) - fft_norm_bb.begin();
	double max_ss = fft_norm_s[ind_max_ss];
	double max_bb = fft_norm_s[ind_max_bb];

        printf("Max of FFT norm of the Signal is %.6f at index %d, corresponding to f = %.6f\n", max_ss, ind_max_ss, X[ind_max_ss]);
        printf("Max of FFT norm of the BB-Signal is %.6f at index %d, corresponding to f = %.6f\n", max_bb, ind_max_bb, X[ind_max_bb]); */


/* 	// print on file
	for (int ind=0; ind<N; ind++)
	{
		fprintf(out_2, "%-f\t\t%f\n", X[ind], fft_norm_bb[ind]);
		fprintf(out_3, "%-f\t\t%f\n", X[ind], fft_norm_s[ind]);
	}  */

	printf("\nexecute: plot_spectrum.x ./output/fft_pll_sig.txt and ./output/fft_pll_bb.txt\n");
	// CLOSE FILES ---------------------------------------------------------------------------------------------
	file_1.close();	
	file_2.close();	
	
	return 0;
}
