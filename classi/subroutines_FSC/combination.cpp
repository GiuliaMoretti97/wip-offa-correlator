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
		
		float w1a = float(signal_1->w);
		float w2a = float(signal_2->w);
	
		#pragma omp parallel for
		for (int samp=start; samp<end; samp++)
		{

			signal_c->samples[samp] = w1a*(signal_1->samples[samp])  + w2a*(signal_2->samples_rotated[samp]);	
		}
		
	}
	
	
	return 0;
}
