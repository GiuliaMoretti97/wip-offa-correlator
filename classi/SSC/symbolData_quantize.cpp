// TO CHECK

#include "utils.h" 
#include "module_SSC.h"
#include "correlator_utils.h"

int cmplxData_quantize(vector<float> &sig, double sigma, int nbits, vector<int>  &sig_quantized)
{
	
	//OpenMP use
        omp_set_num_threads(nthreads);
	
	int max = pow(2,nbits) - 1;
	int min = - pow(2,nbits);
	
	sig_quantized.resize(sig.size());

	#pragma omp parallel for 
	for (int ind=0; ind<sig.size(); ind+=)
	{
		// to check
		int sample = round( (sig[ind])*pow(2, nbits-1)/4/(sigma) );
		
		if (sample > max)
		{
			sample = max;
		}
		if (sample < min)
		{
			sample = min;
		}
		
		sig_quantized[ind] = sample;

	}
		
	return 0;

}
