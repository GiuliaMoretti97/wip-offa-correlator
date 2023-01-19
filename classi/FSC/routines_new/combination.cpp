#include "module_FSC.h"

//combines s1 with the aligned s2
//it combines only the processed samples
//where samples are not processed it puts zero

int Subchunk::combination()
{
	
	//OpenMP use
        omp_set_num_threads(init->nthreads);
	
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
		}	
	}
	
	
	return 0;
}
