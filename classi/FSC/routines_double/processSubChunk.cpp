//#include "module_FSC.h"
#include "correlator_utils.h"
// Method of FSC class
// Process the list of SubChunks obj(:) 

int FSC::processSubChunks()
{
	// ---- initial usefull variables ----------------------------------------------------------------------
	
       	printf(" DENTRO PROCESS SUBCHUNK \n");

        double Fs = signal_1.Fsampling;
        int SL = signal_1.samples.size();
	int bL = int(init.buffer_time*Fs);

        int START, STOP;
        int  subchunk_length, num_subchunks;

	evaluate_START(fd, Fs, bL, START);
	STOP = SL - bL;
	int process_length = STOP - START;

	subchunk_organization(init.corr_time, Fs, process_length, subchunk_length, num_subchunks);
	
	printf(" START = %d, STOP = %d , subchunk_length = %d, num_subchunks = %d \n", START, STOP, subchunk_length, num_subchunks);

	//-------------------------------------------------------------------------------------------------------
	// ----- cycle on subchunks ------------------------------------------------------------------------------
	
	for (int sub_iter=0; sub_iter<num_subchunks; sub_iter++)
	{	
		
		printf(" sub_iter = %d, start = %d end = %d \n", sub_iter, subchunk[sub_iter].start, subchunk[sub_iter].end);
		
		// time alignment
		subchunk[sub_iter].signalsAlignment();
		//printf("... signals alignemnt with AP_delay done \n");
		
                //combine
                subchunk[sub_iter].combination();
		//printf("... combination done \n");

	
		//filtered type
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


			//compute SNR
                        subchunk[sub_iter].filtered_computeSNRs();
                        signal_c.SNR =  subchunk[sub_iter].SNR_c;


			
		}
		
		
			
		//standard type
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

			//compute SNR
                	subchunk[sub_iter].computeSNRs();
                	signal_c.SNR =  subchunk[sub_iter].SNR_c;
                	//printf("... compute SNRs done \n");
		}                       


	
		//update weights
		if (subchunk[sub_iter].update_w_TF)
		{
			subchunk[sub_iter].weightsUpdate();
			//printf("... weights updated \n");
		}
		if (sub_iter < num_subchunks -1)
		{
			subchunk[sub_iter+1].w1 = subchunk[sub_iter].w1;
			subchunk[sub_iter+1].w2 = subchunk[sub_iter].w2;
		}

				


	}

	return 0;

}
