#include "correlator_utils.h"

int cmplxData_quantize(vector< complex<float> > &sig, complex<double> sigma, int nbits, vector< complex<int> >  &sig_quantized)
{
	
	//OpenMP use
        omp_set_num_threads(nthreads);
	int max = pow(2,nbits-1) - 1;
	int min = - pow(2,nbits-1);
	
	/*
	if (nbits == 2)
	{
		max = 0.981;
	}
	*/
	
	sig_quantized.resize(sig.size());

	#pragma omp parallel for 
	for (int ind=0; ind<sig.size(); ind++)
	{
		int real_sample = round( real(sig[ind])*pow(2, nbits-1)/4/real(sigma));
		int img_sample = round( imag(sig[ind])*pow(2, nbits-1)/4/imag(sigma));
		
		if (real_sample > max)
		{
			real_sample = max;
		}
		if (real_sample < min)
		{
			real_sample = min;
		}


		if (img_sample > max)
		{
			img_sample = max;
		}
		if (img_sample < min)
		{
			img_sample = min;
		}
		
		sig_quantized[ind] = complex<int>( real_sample, img_sample);

	}
		
	return 0;

}
