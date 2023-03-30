// TO CHECK

#include "correlator_utils.h"

int symbolData_quantize(vector<float> &sig, double Qf, int nbits, vector<int> &sig_quantized)
{
	
	//OpenMP use
        omp_set_num_threads(nthreads);
	
	int max = pow(2,nbits) - 1;
	int min = - pow(2,nbits);
	
	sig_quantized.resize(sig.size());
	
	// abs values mean
	float mean;
	mean = 0;
	for (int ind=0; ind<sig.size(); ind++)
	{
		mean += abs(sig[ind])/float(sig.size());
	}
	
	#pragma omp parallel for 
	for (int ind=0; ind<sig.size(); ind++)
	{
		// to check
		int sample = round(Qf*sig[ind]/mean);
		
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
