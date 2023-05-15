#include "correlator_utils.h"

// Method of FSC class
// Process the list of SubChunks obj(:) 

int FSC::process(int START, int STOP)
{
	// ---- initial usefull variables ----------------------------------------------------------------------
	
       	//printf(" DENTRO PROCESS SUBCHUNK \n");

        double Fs = signal_1.Fsampling;
	int process_length = STOP - START;
	int subchunk_length = int(init.corr_time*Fs);
	int num_subchunks = process_length/subchunk_length;
	

	//-------------------------------------------------------------------------------------------------------
	// ----- cycle on subchunks ------------------------------------------------------------------------------
	
	
	for (int sub_iter=0; sub_iter<num_subchunks; sub_iter++)
	{	
		
		
		// COMPUTE DELAY + POLY FILTER + FRINGE ROTATION
		subchunk[sub_iter].signalsAlignment();
		
		//printf("... signals alignemnt with AP_delay done \n");
		subchunk[sub_iter].combination();

		// FILTERDE FSC
		if (type == filtered)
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

				//printf(" correlation done \n ");
                	}

   			if (sub_iter < num_subchunks -1)
                        {
                                subchunk[sub_iter+1].delay_res = subchunk[sub_iter].delay_res;
                                subchunk[sub_iter+1].phase_res = subchunk[sub_iter].phase_res;
                        }


		}
		
		
		
		// STANDARD
		if (type == standard)
		{
			//tau and phase update (cross correlation)
			if (subchunk[sub_iter].correlate_TF)
			{	
				subchunk[sub_iter].tauphaseUpdate();
				//printf("... tau and phase update done \n");
			}

			if (sub_iter < num_subchunks -1)
			{
				subchunk[sub_iter+1].delay_res = subchunk[sub_iter].delay_res;	
				subchunk[sub_iter+1].phase_res = subchunk[sub_iter].phase_res;	
			}
			
		}                       
		
	}
	
		
		// WEIGHTS UPDATE
		double tchunk = double(ichunk)*init.time_span;
		int nintervals = 100;
		if ( init.weights_mode == Tool && tchunk/init.weight_update_rate == floor(tchunk/init.weight_update_rate) )
		{
			
			vector<double> W1(100);
			vector<double> W2(100);
			vector<double> SNR1(100);
			vector<double> SNR2(100);
			for (int sub_iter=0; sub_iter<100; sub_iter++)
			{
				subchunk[sub_iter].computeSNRs();	// estimate SNR1,SNR2
				W1[sub_iter] = subchunk[sub_iter].w1;
				W2[sub_iter] = subchunk[sub_iter].w2;
				SNR1[sub_iter] = subchunk[sub_iter].SNR_1;
				SNR2[sub_iter] = subchunk[sub_iter].SNR_2;
			}			
					
			double SNR1_median, SNR2_median;
			double w1_median, w2_median;
			double PN1_median, PN2_median;
			sort(SNR1.begin(), SNR1.end());
			sort(SNR2.begin(), SNR2.end());
			sort(W1.begin(), W1.end());
			sort(W2.begin(), W2.end());
			SNR1_median = (SNR1[nintervals/2 - 1] + SNR1[nintervals/2])/2.0;
			SNR2_median = (SNR2[nintervals/2 - 1] + SNR2[nintervals/2])/2.0;
			w1_median = (W1[nintervals/2 - 1] + W1[nintervals/2])/2.0;
			w2_median = (W2[nintervals/2 - 1] + W2[nintervals/2])/2.0;
			printf("MEDIAN OF SNR AND W: \n");
			printf("SNR1 = %.6f, SNR2 = %.6f \n", SNR1_median, SNR2_median);	
			printf("w1 = %.6f, w2 = %.6f \n", w1_median, w2_median);

			set.w1_pre = w1_median;	
			set.w2_pre = w2_median;
			signal_1.w = w1_median;	
			signal_2.w = w2_median;	
		}
		
		for (int sub_iter=0; sub_iter<num_subchunks; sub_iter++)
		{
			subchunk[sub_iter].combination();

		}

	
	return 0;

}
