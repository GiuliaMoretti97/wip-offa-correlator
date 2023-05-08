//#include "module_FSC.h"
#include "correlator_utils.h"
//Method of Subchunk class
//
//It combines samples of s1 with the aligned samples of s2
//it combines only samples from 'start' to 'end' (processed)
//where samples are not processed it puts zero

int weighted_sum(complex<double> w1, complex<double> w2, vector< complex<float> > &s1, vector< complex<float> > &s2, int start, int end, vector< complex<float> > &s_comb)
{
	
	s_comb.resize(s1.size());

	//OpenMP use
        omp_set_num_threads(nthreads);
	
	#pragma omp parallel
	{
		
		complex<float> w1a = complex<float>(w1);
		complex<float> w2a = complex<float>(w2);
	
		#pragma omp parallel for
		for (int samp=start; samp<end; samp++)
		{

			s_comb[samp] = w1a*(s1[samp])  + w2a*(s2[samp]);	
		}	
	}
	
	
	return 0;
}
