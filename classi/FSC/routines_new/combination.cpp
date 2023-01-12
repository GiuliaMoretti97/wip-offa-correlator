#include "module_FSC.h"

//combines s1 with the aligned s2
//it combines only the processed samples
//where samples are not processed it puts zero

int Subchunk::combination()
{
	
	//OpenMP use
        omp_set_num_threads(init->nthreads);

	#pragma omp parallel for
	for (int samp=start; samp<end; samp++)
	{
		complex<float> s1 = signal_1->samples[samp];
		complex<float> s2 = signal_2->samples_rotated[samp];
		float w1 = float(w1);
		float w2 = float(w2);
		

	}
	
	
	return 0;
}
