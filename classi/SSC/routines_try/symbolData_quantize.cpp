// TO CHECK

#include "correlator_utils.h"

int symbolData_quantize(vector<float> &sig, int nbits, vector<int> &sig_quantized)
{
	
	double qf;
	switch (nbits)
	{
		case 2: qf = Qf[0];
		case 3: qf = Qf[1];
		case 4: qf = Qf[2];
		case 8: qf = Qf[3];
	}
		
	
	//OpenMP use
        omp_set_num_threads(nthreads);
	
	int max = pow(2,nbits-1) - 1;
	int min = - pow(2,nbits-1);

	double mean;
	mean = 0.0;
	for (int ind=0; ind<sig.size(); ind++)
	{
		mean += abs(double(sig[ind]));
	}
	
	sig_quantized.resize(sig.size());

	#pragma omp parallel for 
	for (int ind=0; ind<sig.size(); ind++)
	{
		// to check
		int sample = round( double(sig[ind])*qf/mean);
		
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
