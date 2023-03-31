#include "correlator_utils.h"

// Method of FSC class
// Process the list of SubChunks obj(:) 

int FSC::processSubChunks(int START, int STOP, int num_subchunks)
{
	// ---- initial usefull variables ----------------------------------------------------------------------
	
       	auto t0_1  = chrono::steady_clock::now();
	printf(" DENTRO PROCESS SUBCHUNK \n");

        double Fs = signal_1.Fsampling;

        //int  subchunk_length, num_subchunks;

	int process_length = STOP - START;

	//subchunk_organization(init.corr_time, Fs, process_length, subchunk_length, num_subchunks);
	
	//printf(" START = %d, STOP = %d , subchunk_length = %d, num_subchunks = %d \n", START, STOP, subchunk_length, num_subchunks);
	auto t0_2  = chrono::steady_clock::now();
	auto elapsed_0= std::chrono::duration_cast<std::chrono::microseconds>(t0_2- t0_1).count();
	printf(" Time for subchunk organization ---> %.6f micros \n", double(elapsed_0));
	//-------------------------------------------------------------------------------------------------------
	// ----- cycle on subchunks ------------------------------------------------------------------------------
	
	double align_time = 0.0;
	double combine_time = 0.0;
	double correlate_time = 0.0;
	double weight_time = 0.0 ;
	for (int sub_iter=0; sub_iter<num_subchunks; sub_iter++)
	{	
		
		//printf("sub_iter = %d, start = %d, stop = %d  \n", sub_iter, subchunk[sub_iter].start, subchunk[sub_iter].end);

		auto t1  = chrono::steady_clock::now();
		// time alignment
		subchunk[sub_iter].signalsAlignment();
		//printf("... signals alignemnt with AP_delay done \n");
		auto t2  = chrono::steady_clock::now();
		auto elapsed_21 = std::chrono::duration_cast<std::chrono::microseconds>(t2- t1).count();
		align_time += double(elapsed_21);

                //combine
                subchunk[sub_iter].combination();
		//printf("... combination done \n");
		auto t3  = chrono::steady_clock::now();
		auto elapsed_32 = std::chrono::duration_cast<std::chrono::microseconds>(t3- t2).count();
		combine_time += double(elapsed_32);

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
		
		
		auto t4  = chrono::steady_clock::now();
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
		auto t5  = chrono::steady_clock::now();
		auto elapsed_54 = std::chrono::duration_cast<std::chrono::microseconds>(t5 - t4).count();
		correlate_time += double(elapsed_54);
	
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
		auto t6  = chrono::steady_clock::now();
		auto elapsed_65 = std::chrono::duration_cast<std::chrono::microseconds>(t6 - t5).count();
		weight_time += double(elapsed_65);
	
	
	}
	

	printf(" \n ***** ELAPSED TIME IN PROCESS SUBCHUNK ***** \n");
	printf("alignment time -> 	%.6f \n", align_time);
	printf("combine time   -> 	%.6f \n", combine_time);
	printf("correlate time -> 	%.6f \n", correlate_time);
	printf("weight time    -> 	%.6f \n", weight_time);


	return 0;

}
