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
	int subchunk_length = int(init.corr_time*Fs);
	int num_subchunks = process_length/subchunk_length;
		
	double tchunk = double(ichunk)*init.time_span;
	int nintervals = min(100, num_subchunks);

	double SNR1_median, SNR2_median;
	double w1_median, w2_median;
	vector<double> W1(nintervals);
	vector<double> W2(nintervals);
	vector<double> SNR1(nintervals);
	vector<double> SNR2(nintervals);

	
       	//printf(" DENTRO PROCESS SUBCHUNK , num_subchunk = %d , tchunk = %.6f\n", num_subchunks, tchunk);
	
	//-------------------------------------------------------------------------------------------------------
	// ----- cycle on subchunks ------------------------------------------------------------------------------
	
	
	for (int sub_iter=0; sub_iter<num_subchunks; sub_iter++)
	{	
		
		//printf(".......... SUB ITER= %d \n", sub_iter);

		// COMPUTE DELAY + POLY FILTER + FRINGE ROTATION
		subchunk[sub_iter].signalsAlignment();
		
		//printf("... signals alignemnt with AP_delay done \n");
		subchunk[sub_iter].combination();

		// FILTERDE FSC
		if (init.comb_is_FFSC())
		{	
			// calculate signal.samples_stopped
			// PLL
			subchunk[sub_iter].stopSignals();

			//printf(" stop signals done \n ");
			
			//calculate signal.fft_filtered
			// FFT + band pass filter
			subchunk[sub_iter].bandPassFilter();

			//printf(" band pass Filter done \n ");
			
			// is it time to correlate?	
            		if (subchunk[sub_iter].correlate_TF)
            		{
                		subchunk[sub_iter].filtered_tauphaseUpdate();

            		}

   			if (sub_iter < num_subchunks -1)
            		{
                		subchunk[sub_iter+1].delay_res = subchunk[sub_iter].delay_res;
                		subchunk[sub_iter+1].phase_res = subchunk[sub_iter].phase_res;
            		}

			// WEIGHTS UPDATE
			if ( init.weights_mode == Tool && tchunk/init.weight_update_rate == floor(tchunk/init.weight_update_rate) )
			{
				// if SPL make GMSK way
				if (init.mod_is_PCM_PM_SP_L())
				{
					// as standard FSC
					if (sub_iter < nintervals)
					{
						subchunk[sub_iter].computeSNRs();
						W1[sub_iter] = subchunk[sub_iter].w1;
						W2[sub_iter] = subchunk[sub_iter].w2;
						SNR1[sub_iter] = subchunk[sub_iter].SNR_1;
						SNR2[sub_iter] = subchunk[sub_iter].SNR_2;

						if (sub_iter == nintervals-1)
						{
						
							sort(SNR1.begin(), SNR1.end());
							sort(SNR2.begin(), SNR2.end());
							sort(W1.begin(), W1.end());
							sort(W2.begin(), W2.end());
							SNR1_median = (SNR1[nintervals/2 - 1] + SNR1[nintervals/2])/2.0;
							SNR2_median = (SNR2[nintervals/2 - 1] + SNR2[nintervals/2])/2.0;
							w1_median = (W1[nintervals/2 - 1] + W1[nintervals/2])/2.0;
							w2_median = (W2[nintervals/2 - 1] + W2[nintervals/2])/2.0;

							set.w1_pre = w1_median;
							set.w2_pre = w2_median;
							signal_1.w = w1_median;
							signal_2.w = w2_median;
							signal_1.SNR = SNR1_median;
							signal_2.SNR = SNR2_median;

							printf(" PESI CALOCLATI : \n");
							printf("SNR_1 = %.6f , SNR_2 = %.6f \n", SNR1_median, SNR2_median);
							printf("W_1 = %.6f , W_2 = %.6f \n", w1_median, w2_median);

						}
					}	

				}
				else if (init.mod_is_PCM_PSK_PM()) //PSK
				{
					// new 
					subchunk[sub_iter].filtered_computeSNRs();
					set.w1_pre = subchunk[sub_iter].w1;
					set.w2_pre = subchunk[sub_iter].w2;
					signal_1.w = subchunk[sub_iter].w1;
					signal_2.w = subchunk[sub_iter].w2;
					signal_1.SNR = subchunk[sub_iter].SNR_1;
					signal_2.SNR = subchunk[sub_iter].SNR_2;
				}

			}
			else if (init.weights_mode == Tool)
			{
				// SNR not available
				subchunk[sub_iter].SNR_1 = std::numeric_limits<double>::quiet_NaN();
				subchunk[sub_iter].SNR_2 = std::numeric_limits<double>::quiet_NaN();
				subchunk[sub_iter].SNR_c = std::numeric_limits<double>::quiet_NaN();
				signal_1.SNR = std::numeric_limits<double>::quiet_NaN();
				signal_2.SNR = std::numeric_limits<double>::quiet_NaN();
				signal_c.SNR = std::numeric_limits<double>::quiet_NaN();
			}
		}
		
		// STANDARD
		if (init.comb_is_SFSC())
		{
			//tau and phase update (cross correlation)
			if (subchunk[sub_iter].correlate_TF)
			{	
				subchunk[sub_iter].tauphaseUpdate();
				//printf("... tau and phase update done ... \n");
			}

			if (sub_iter < num_subchunks -1)
			{
				subchunk[sub_iter+1].delay_res = subchunk[sub_iter].delay_res;	
				subchunk[sub_iter+1].phase_res = subchunk[sub_iter].phase_res;	
			}
			
			
			// WEIGHTS UPDATE
			if ( init.weights_mode == Tool && tchunk/init.weight_update_rate == floor(tchunk/init.weight_update_rate) )
			{
				

				if (sub_iter < nintervals)
				{
					subchunk[sub_iter].computeSNRs();
					W1[sub_iter] = subchunk[sub_iter].w1;
					W2[sub_iter] = subchunk[sub_iter].w2;
					SNR1[sub_iter] = subchunk[sub_iter].SNR_1;
					SNR2[sub_iter] = subchunk[sub_iter].SNR_2;

					if (sub_iter == nintervals-1)
					{
						
						sort(SNR1.begin(), SNR1.end());
						sort(SNR2.begin(), SNR2.end());
						sort(W1.begin(), W1.end());
						sort(W2.begin(), W2.end());
						SNR1_median = (SNR1[nintervals/2 - 1] + SNR1[nintervals/2])/2.0;
						SNR2_median = (SNR2[nintervals/2 - 1] + SNR2[nintervals/2])/2.0;
						w1_median = (W1[nintervals/2 - 1] + W1[nintervals/2])/2.0;
						w2_median = (W2[nintervals/2 - 1] + W2[nintervals/2])/2.0;

						set.w1_pre = w1_median;
						set.w2_pre = w2_median;
						signal_1.w = w1_median;
						signal_2.w = w2_median;
						signal_1.SNR = SNR1_median;
						signal_2.SNR = SNR2_median;

						printf(" PESI CALOCLATI : \n");
						printf("SNR_1 = %.6f , SNR_2 = %.6f \n", SNR1_median, SNR2_median);
						printf("W_1 = %.6f , W_2 = %.6f \n", w1_median, w2_median);

					}
				}
			
			}
			else if (init.weights_mode == Tool)
			{
				// SNR not available
				subchunk[sub_iter].SNR_1 = std::numeric_limits<double>::quiet_NaN();
				subchunk[sub_iter].SNR_2 = std::numeric_limits<double>::quiet_NaN();
				subchunk[sub_iter].SNR_c = std::numeric_limits<double>::quiet_NaN();
				signal_1.SNR = std::numeric_limits<double>::quiet_NaN();
				signal_2.SNR = std::numeric_limits<double>::quiet_NaN();
				signal_c.SNR = std::numeric_limits<double>::quiet_NaN();
			}		


		}                       
		
	}
	
	return 0;

}
