#include "correlator_utils.h"
// Alternativa processSubchunk() -> to change
//
// Method of FSC class
// Process the list of SubChunks obj(:) 

int FSC::process(int START, int STOP)
{
	// ---- initial usefull variables ----------------------------------------------------------------------
	
    	double Fs = signal_1.Fsampling;
	int process_length = STOP - START;
	int subchunk_length = ceil(init.corr_time*Fs);
	int num_subchunks = ceil((double)process_length/(double)subchunk_length);
	double tchunk = double(ichunk)*init.time_span;
	bool w_time = false;
	bool iterative_fft = false;
	if (init.corr_time>1) {
		printf("Iterative FFT flag true!\n");
		iterative_fft = true;
	}

	if (init.time_span <= 100)
	{
		if (tchunk/init.weight_update_rate == floor(tchunk/init.weight_update_rate))
		{
			w_time = true;
		}
	}
	else
	{

		w_time = true;
	}
	
	int nintervals = min(100, num_subchunks);
	double SNR1_median, SNR2_median, SNRc_median;
	double w1_median, w2_median;
	vector<double> W1(nintervals);
	vector<double> W2(nintervals);
	vector<double> SNR1(nintervals);
	vector<double> SNR2(nintervals);
	vector<double> SNRc(nintervals);
	double snr_1, snr_2, snr_c, gain;
	
       	printf(" DENTRO PROCESS SUBCHUNK , num_subchunk = %d , tchunk = %.6f\n", num_subchunks, tchunk);
	// ----- cycle on subchunks ------------------------------------------------------------------------------
	
	int alignment_res=0;
	//printf("\n-------- List of computed SNRs ----------\n");
	//printf("%-s\t%s\t%s\t%s\t%s\t%s\t%s\t%s\t%s\n", "SNR_1 [dB]", "SNR_2 [dB]", "SNR_c [dB]", "Gain [dB]", "w_1", "w_2", "N1","N2","ac");
	for (int sub_iter=0; sub_iter<num_subchunks; sub_iter++)
	{	
		
		printf("SUB ITER = %d, start = %d end = %d \n", sub_iter, subchunk[sub_iter].start, subchunk[sub_iter].end);

		// COMPUTE DELAY + POLY FILTER + FRINGE ROTATION
		alignment_res=subchunk[sub_iter].signalsAlignment();
		if (alignment_res!=0) return alignment_res;
		
		// update correction factor only at the beginning of the chunk
		autocorrelation(signal_2.samples, subchunk[sub_iter].start, subchunk[sub_iter].end, subchunk[sub_iter].ac_2);
		autocorrelation(signal_2.samples_rotated, subchunk[sub_iter].start, subchunk[sub_iter].end, subchunk[sub_iter].ac_2_rot);
		autocorrelation(signal_1.samples, subchunk[sub_iter].start, subchunk[sub_iter].end, subchunk[sub_iter].ac_1);
		double alpha = 1/sqrt(subchunk[sub_iter].ac_2_rot/subchunk[sub_iter].ac_2);
		subchunk[sub_iter].ac_2_rot = subchunk[sub_iter].ac_2; //overwrite
		for (int ind=subchunk[sub_iter].start; ind<subchunk[sub_iter].end; ind++)
		{
			signal_2.samples_rotated[ind] = float(alpha)*signal_2.samples_rotated[ind]; // correction
		}
				
		printf("... signals alignemnt with AP_delay done, res=%d\n", alignment_res);
		subchunk[sub_iter].combination();
		printf("... combination done\n");
		// FILTERDE FSC
		if (init.comb_is_FFSC())
		{	
			printf("Into Filtered FSC\n");
			// PLL: calculate signal.samples_stopped
			subchunk[sub_iter].stopSignals();

			//std::cout<<"Subchunk:" <<sub_iter <<"Carrier Lock Status of sig 1 :" << subchunk[sub_iter].carrier_locked_1 <<endl;
			//std::cout<<"Subchunk:" <<sub_iter <<"Carrier Lock Status of sig 2 :" << subchunk[sub_iter].carrier_locked_2 <<endl;
			if (sub_iter>0) {
				if (!subchunk[sub_iter-1].carrier_locked_1 && subchunk[sub_iter].carrier_locked_1) {
					printf(" >>> Carrier of signal_1 locked at chunk %d, subchunk %d", ichunk, sub_iter);
					printf("Carrier Fr Now [Hz] : %f\n", subchunk[sub_iter].signal_1->rem_carr_demod.GetCarrierFrequencyNow());
					printf("Carrier Offste Now [Hz] : %f\n", subchunk[sub_iter].signal_1->rem_carr_demod.GetCarrierOffsetFreq());
				}
				if (!subchunk[sub_iter-1].carrier_locked_2 && subchunk[sub_iter].carrier_locked_2) {
					printf(" >>> Carrier of signal_2 locked at chunk %d, subchunk %d", ichunk, sub_iter);
					printf("Carrier Fr Now [Hz] : %f\n", subchunk[sub_iter].signal_1->rem_carr_demod.GetCarrierFrequencyNow());
					printf("Carrier Offste Now [Hz] : %f\n", subchunk[sub_iter].signal_1->rem_carr_demod.GetCarrierOffsetFreq());
				}
				if (!subchunk[sub_iter-1].carrier_locked_1 || !subchunk[sub_iter-1].carrier_locked_2){
					printf(">>> Carrier was not locked at subchunk %d, chunk %d\n", sub_iter-1, ichunk);
				}
			}
			else {
				if (subchunk[sub_iter].carrier_locked_1) {
					printf("Signal 1 Locked after 1 subchunk !\n");
				}
				if (subchunk[sub_iter].carrier_locked_2) {
					printf("Signal 2 Locked after 1 subchunk !\n");
				}
			} 
			printf("... stop signals done \n ");
			
			auto t0 = chrono::steady_clock::now();
			// FFT + band pass filter + correlation
			subchunk[sub_iter].bandPassFilter(START, STOP, iterative_fft);
			printf("... band pass Filter done \n ");			
			// save delay and phase in next subchunk
   			if (sub_iter < num_subchunks -1)
            		{
                		subchunk[sub_iter+1].delay_res = subchunk[sub_iter].delay_res;
                		subchunk[sub_iter+1].phase_res = subchunk[sub_iter].phase_res;
            		}
			auto t1 = chrono::steady_clock::now();
                	auto process_time = std::chrono::duration_cast<std::chrono::microseconds>(t1- t0).count();
                	printf("process_time\t%.6e\n", double(process_time));

			// WEIGHTS UPDATE
			if ( init.weights_mode == Tool && w_time)
			{
				// if SPL make GMSK way
				if (init.mod_is_PCM_PM_SP_L())
				{
					printf("Into SNR computation for SPL mode\n");
					// as standard FSC
					if (sub_iter < nintervals)
					{
						subchunk[sub_iter].computeSNRs();
						W1[sub_iter] = subchunk[sub_iter].w1;
						W2[sub_iter] = subchunk[sub_iter].w2;
						SNR1[sub_iter] = subchunk[sub_iter].SNR_1;
						SNR2[sub_iter] = subchunk[sub_iter].SNR_2;
						SNRc[sub_iter] = subchunk[sub_iter].SNR_c;

						snr_1 = 10*log10(SNR1[sub_iter]);
						snr_2 = 10*log10(SNR2[sub_iter]);
						snr_c = 10*log10(SNRc[sub_iter]);
						gain = snr_c - snr_1;
						//printf("%-.8f\t%.8f\t%.8f\t%.8f\t%.8f\t%.8f\t%.8f\t%.8f\t%.8f\n", snr_1, snr_2, snr_c, gain, W1[sub_iter], W2[sub_iter], subchunk[sub_iter].N1, subchunk[sub_iter].N2, subchunk[sub_iter].ac);
						
						if (sub_iter == nintervals-1)
						{
						
							sort(SNR1.begin(), SNR1.end());
							sort(SNR2.begin(), SNR2.end());
							sort(SNRc.begin(), SNRc.end());
							sort(W1.begin(), W1.end());
							sort(W2.begin(), W2.end());
							SNR1_median = (SNR1[nintervals/2 - 1] + SNR1[nintervals/2])/2.0;
							SNR2_median = (SNR2[nintervals/2 - 1] + SNR2[nintervals/2])/2.0;
							SNRc_median = (SNRc[nintervals/2 - 1] + SNRc[nintervals/2])/2.0;
							w1_median = (W1[nintervals/2 - 1] + W1[nintervals/2])/2.0;
							w2_median = (W2[nintervals/2 - 1] + W2[nintervals/2])/2.0;

							set.w1_pre = w1_median;
							set.w2_pre = w2_median;
							signal_1.w = w1_median;
							signal_2.w = w2_median;
							signal_1.SNR = SNR1_median;
							signal_2.SNR = SNR2_median;
							signal_c.SNR = SNRc_median;

							printf("\n***PESI CALOCLATI***\n");
							printf("SNR_1 = %.6f = %.6f dB\n", SNR1_median, 10*log10(SNR1_median));
							printf("SNR_2 = %.6f = %.6f dB\n", SNR2_median, 10*log10(SNR2_median));
							printf("SNR_c = %.6f = %.6f dB\n", SNRc_median, 10*log10(SNRc_median));
							printf("W_1 = %.6f , W_2 = %.6f \n", w1_median, w2_median);

						}
					}
						
					//update with new snrs 
					subchunk[sub_iter].SNR_1 = signal_1.SNR;
					subchunk[sub_iter].SNR_2 = signal_2.SNR;
					subchunk[sub_iter].SNR_c = signal_c.SNR;

				}
				else if (init.mod_is_PCM_PSK_PM()) //BPSK
				{
					printf("SNR computation BPSK: computed into bandPassFilter() function\n");
					//subchunk[sub_iter].filtered_computeSNRs();
				}

			} //end weights
		} //endif FFSC
		
		// STANDARD
		if (init.comb_is_SFSC())
		{
			printf("Into Standard FSC\n");
			//tau and phase update (cross correlation)
			if (subchunk[sub_iter].correlate_TF)
			{	
				subchunk[sub_iter].tauphaseUpdate();
				printf("... tau and phase update done ... \n");
			}

			if (sub_iter < num_subchunks -1)
			{
				subchunk[sub_iter+1].delay_res = subchunk[sub_iter].delay_res;	
				subchunk[sub_iter+1].phase_res = subchunk[sub_iter].phase_res;	
			}
			
			// WEIGHTS UPDATE
			if ( init.weights_mode == Tool && w_time)
			{
				printf("Into SNR computation for GMKS mode\n");
				if (sub_iter < nintervals)
				{
					subchunk[sub_iter].computeSNRs();
					W1[sub_iter] = subchunk[sub_iter].w1;
					W2[sub_iter] = subchunk[sub_iter].w2;
					SNR1[sub_iter] = subchunk[sub_iter].SNR_1;
					SNR2[sub_iter] = subchunk[sub_iter].SNR_2;
					SNRc[sub_iter] = subchunk[sub_iter].SNR_c;
					
					snr_1 = 10*log10(SNR1[sub_iter]);
					snr_2 = 10*log10(SNR2[sub_iter]);
					snr_c = 10*log10(SNRc[sub_iter]);
					gain = snr_c - snr_1;
					//printf("%-.8f\t%.8f\t%.8f\t%.8f\t%.8f\t%.8f\t%.8f\t%.8f\t%.8f\n", snr_1, snr_2, snr_c, gain, W1[sub_iter], W2[sub_iter], subchunk[sub_iter].N1, subchunk[sub_iter].N2, subchunk[sub_iter].ac);

					if (sub_iter == nintervals-1)
					{
						
						sort(SNR1.begin(), SNR1.end());
						sort(SNR2.begin(), SNR2.end());
						sort(SNRc.begin(), SNRc.end());
						sort(W1.begin(), W1.end());
						sort(W2.begin(), W2.end());
						SNR1_median = (SNR1[nintervals/2 - 1] + SNR1[nintervals/2])/2.0;
						SNR2_median = (SNR2[nintervals/2 - 1] + SNR2[nintervals/2])/2.0;
						SNRc_median = (SNRc[nintervals/2 - 1] + SNRc[nintervals/2])/2.0;
						w1_median = (W1[nintervals/2 - 1] + W1[nintervals/2])/2.0;
						w2_median = (W2[nintervals/2 - 1] + W2[nintervals/2])/2.0;

						set.w1_pre = w1_median;
						set.w2_pre = w2_median;
						signal_1.w = w1_median;
						signal_2.w = w2_median;
						signal_1.SNR = SNR1_median;
						signal_2.SNR = SNR2_median;
						signal_c.SNR = SNRc_median;

						// update previous snr with new values
						for (int ss=0; ss<sub_iter; ss++)
						{
							subchunk[ss].SNR_1 = signal_1.SNR;
							subchunk[ss].SNR_2 = signal_2.SNR;
							subchunk[ss].SNR_c = signal_c.SNR;

						}

						printf(" PESI CALOCLATI : \n");
						printf("SNR_1 = %.6f , SNR_2 = %.6f \n", SNR1_median, SNR2_median);
						printf("W_1 = %.6f , W_2 = %.6f \n", w1_median, w2_median);

					}

				}
			
			} //endif weights

			//update with new snrs
			subchunk[sub_iter].SNR_1 = signal_1.SNR;
			subchunk[sub_iter].SNR_2 = signal_2.SNR;
			subchunk[sub_iter].SNR_c = signal_c.SNR;

		} //end SFSC                    
		
	} //end for num_subchunks
	
	return 0;

}
