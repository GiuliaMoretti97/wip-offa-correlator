#include "correlator_utils.h"

//Method of Subchunk class
//
// It combines samples of s1 with the aligned samples of s2
// it combines only samples from 'start' to 'end' (processed)
// where samples are not processed it puts zero
// 	w1 = signal_1.w1
// 	w2 = signal_2.w2
// 	if BY TABLES	-> w1 and w2 comes from chunk header
// 	if BY TOOL 	-> w1 and w2 are computed and taken from set

int Subchunk::combination()
{
	
	//printf("combination => w1 = %.6e, w2 = %.6e \n", signal_1->w, signal_2->w);
	
	//OpenMP use
        omp_set_num_threads(nthreads);
	
	#pragma omp parallel
	{
		
		float w1a = float(signal_1->w);
		float w2a = float(signal_2->w);
		//printf("Combination => w1 = %.6e, w2 = %.6e \n", w1a, w2a);
		#pragma omp parallel for
		for (int samp=start; samp<end; samp++)
		{
			signal_c->samples[samp] = w1a*(signal_1->samples[samp])  + w2a*(signal_2->samples_rotated[samp]);

			//std::cout <<"s1		" << real(signal_1->samples[samp])         <<"	"<< imag(signal_1->samples[samp]) <<std::endl;
			//std::cout <<"s2		" << real(signal_2->samples_rotated[samp]) <<"	"<< imag(signal_2->samples_rotated[samp]) <<std::endl;
			//std::cout <<"sc		" << real(signal_c->samples[samp])         <<"	"<< imag(signal_c->samples[samp]) <<std::endl;
		}
		
	}
	
	
	return 0;
}
