#include "module_FSC.h"

// Method of FSC class
// Process the list of SubChunks obj(:) 

int FSC::processSubChunks()
{
	// ---- initial usefull variables ----------------------------------------------------------------------
	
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
	int subchunk_length = subchunk[0].end - subchunk[0].start; //the difference is always the same
	int num_subchunks = process_length/subchunk_length; 

	//-------------------------------------------------------------------------------------------------------
	//cycle on subchunks ------------------------------------------------------------------------------
	
	for (int sub_iter=0; sub_iter<num_subchunks; sub_iter++)
	{	
		
		//printf(" sub_iter = %d, start = %d end = %d \n", sub_iter, subchunk[sub_iter].start, subchunk[sub_iter].end);
		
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
			printf("... stop signals done\n");
			
			//calculate signal.fft_filtered
			// FFT + band pass filter
			subchunk[sub_iter].bandPassFilter();
			printf(" ... FFT pass band done \n");
			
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


			//compute SNR
                        subchunk[sub_iter].filtered_computeSNRs();
                        signal_c.SNR =  subchunk[sub_iter].SNR_c;
                        //printf("... compute SNRs done \n");


			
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
