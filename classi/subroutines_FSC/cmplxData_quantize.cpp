#include "correlator_utils.h"

int cmplxData_quantize(vector< complex<float> > &sig, complex<double> sigma, int nbits, vector< complex<int8_t> >  &sig_quantized)
{
	
	//OpenMP use
	omp_set_num_threads(nthreads);
	int max = pow(2,nbits-1) - 1;
	int min = - pow(2,nbits-1);
	int sup = max;
	int inf = min;
	
	/*	
	if (nbits == 2)
	{
		sup = 0.9816;
	}
	*/

	sig_quantized.resize(sig.size());

	#pragma omp parallel for 
	for (int ind=0; ind<sig.size(); ind++)
	{
		
		int8_t real_sample;
		int8_t img_sample;
		if (nbits == 2)
		{
			real_sample = round( real(sig[ind])/real(sigma));
                	img_sample = round( imag(sig[ind])/imag(sigma));
		}
		else
		{
			real_sample = round( real(sig[ind])*pow(2, nbits-1)/4/real(sigma));
			img_sample = round( imag(sig[ind])*pow(2, nbits-1)/4/imag(sigma));
		}

		if (real_sample > sup)
		{
			real_sample = max;
		}
		if (real_sample < inf)
		{
			real_sample = min;
		}


		if (img_sample > sup)
		{
			img_sample = max;
		}
		if (img_sample < inf)
		{
			img_sample = min;
		}
		
		sig_quantized[ind] = complex<int8_t>( real_sample, img_sample);

	}
		
	return 0;

}
