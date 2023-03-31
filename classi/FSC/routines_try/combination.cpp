#include "correlator_utils.h"

//Method of Subchunk class
//
//It combines samples of s1 with the aligned samples of s2
//it combines only samples from 'start' to 'end' (processed)
//where samples are not processed it puts zero

int Subchunk::combination()
{
	
	//OpenMP use
        omp_set_num_threads(nthreads);
	
	#pragma omp parallel
	{
		
		//float w1a = float(set->w1_pre);
		//float w2a = float(set->w2_pre);
		
		float w1a = float(w1);
		float w2a = float(w2);
	
		#pragma omp parallel for
		for (int samp=start; samp<end; samp++)
		{

			signal_c->samples[samp] = w1a*(signal_1->samples[samp])  + w2a*(signal_2->samples_rotated[samp]);	
			//signal_c->samples[samp] = w1*(signal_1->samples[samp])  + w2*(signal_2->samples_rotated[samp]);	
		}	
	}
	
	
	return 0;
}
