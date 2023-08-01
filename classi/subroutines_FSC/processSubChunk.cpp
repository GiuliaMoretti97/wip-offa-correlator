#include "correlator_utils.h"

// Method of FSC class
// Process the list of SubChunks obj(:) 

int FSC::processSubChunks(int START, int STOP)
{
	// ---- initial usefull variables ----------------------------------------------------------------------
	
       	//printf(" DENTRO PROCESS SUBCHUNK \n");

        double Fs = signal_1.Fsampling;
	int process_length = STOP - START;
	int subchunk_length = int(init.corr_time*Fs);
	int num_subchunks = process_length/subchunk_length;
	
	/*
	//printf(" START = %d, STOP = %d , subchunk_length = %d, num_subchunks = %d \n", START, STOP, subchunk_length, num_subchunks);	
	printf("POL DINAMICA: \n");
	for (int i=0; i<fd.T0.size(); i++)
	{
		printf("%f, %.6f, %.6f, %.6f \n", fd.T0[i], fd.polynomial[i][0], fd.polynomial[i][1], fd.polynomial[i][2]);
	}
	*/

	//-------------------------------------------------------------------------------------------------------
	// ----- cycle on subchunks ------------------------------------------------------------------------------
	
	double align_time = 0.0;
	double combine_time = 0.0;
	double correlate_time = 0.0;
	double weight_time = 0.0 ;

	double w1_mean;
	double w2_mean;
	vector<double> w1_vec;
	vector<double> w2_vec;
	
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

				//printf(" correlation done \n ");
                	}

   			if (sub_iter < num_subchunks -1)
                        {
                                subchunk[sub_iter+1].delay_res = subchunk[sub_iter].delay_res;
                                subchunk[sub_iter+1].phase_res = subchunk[sub_iter].phase_res;
                        }


			//compute SNR
                        subchunk[sub_iter].computeSNRs();
                        signal_c.SNR =  subchunk[sub_iter].SNR_c;
			
		}
		
		
		auto t4  = chrono::steady_clock::now();
		//standard type
		if (init.comb_is_SFSC())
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
                	//subchunk[sub_iter].computeSNRs();
                	signal_c.SNR =  subchunk[sub_iter].SNR_c;
                	//printf("... compute SNRs done \n");
		}                       
		auto t5  = chrono::steady_clock::now();
		auto elapsed_54 = std::chrono::duration_cast<std::chrono::microseconds>(t5 - t4).count();
		correlate_time += double(elapsed_54);
	
		//update weights
		if (subchunk[sub_iter].update_w_TF)
		{
			//subchunk[sub_iter].weightsUpdate();
			//printf("... weights updated \n");
		}
		if (sub_iter < num_subchunks -1)
		{
			subchunk[sub_iter+1].w1 = subchunk[sub_iter].w1;
			subchunk[sub_iter+1].w2 = subchunk[sub_iter].w2;
		}
		w1_mean += subchunk[sub_iter].w1;
		w2_mean += subchunk[sub_iter].w2;
		
		auto t6  = chrono::steady_clock::now();
		auto elapsed_65 = std::chrono::duration_cast<std::chrono::microseconds>(t6 - t5).count();
		weight_time += double(elapsed_65);
	
	
	}
	
	/*
	printf(" \n ***** ELAPSED TIME IN PROCESS SUBCHUNK ***** \n");
	printf("alignment time -> 	%.6f \n", align_time);
	printf("combine time   -> 	%.6f \n", combine_time);
	printf("correlate time -> 	%.6f \n", correlate_time);
	printf("weight time    -> 	%.6f \n", weight_time);
	*/

	return 0;

}
