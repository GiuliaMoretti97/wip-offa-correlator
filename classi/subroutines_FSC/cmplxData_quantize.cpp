#include "correlator_utils.h"

/*// Quantize not symmetric quantized input
int scale_quantize(int nbits_in, int nbits_out, vector<int8_t> &samples, vector<int8_t> &quantized_samples)
{
        double in_level = pow(2.0, double(nbits_in-1)) - 0.5;
        double out_level = pow(2.0, double(nbits_out-1)) - 0.5;
        double scale_factor = out_level/in_level;
        quantized_samples.resize(samples.size());
        for (int ind=0; ind<samples.size(); ind++)
        {
                quantized_samples[ind] = floor(scale_factor*(double(samples[ind])+0.5));
        }
        printf("Scale Factor in Pre-Quantization: %f\n", scale_factor);
        return 0;
}
*/

int repeat_quantize(int start, int end, vector< complex<float> > &sig, complex<double> sigma, int nbits, vector< complex<float> >  &sig_quantized)
{	
	//OpenMP use
	omp_set_num_threads(nthreads);
	int max = pow(2,nbits-1) - 1;
	int min = - pow(2,nbits-1);
	int sup = max;
	int inf = min;

	#pragma omp parallel for 
	for (int ind=start; ind<end; ind++)
	{	
		float real_sample;
		float img_sample;
		
		// TODO check sigma
		if (nbits == 2)
		{
			//real_sample = round( real(sig[ind])/real(sigma));
                	//img_sample =  round( imag(sig[ind])/imag(sigma));

			real_sample = floor( real(sig[ind])/real(sigma));
                	img_sample =  floor( imag(sig[ind])/imag(sigma));
		}
		else
		{
			//real_sample = round( real(sig[ind])*pow(2, nbits-1)/4/real(sigma));
			//img_sample = round( imag(sig[ind])*pow(2, nbits-1)/4/imag(sigma));
			real_sample = floor( real(sig[ind])*pow(2, nbits-1)/4/real(sigma));
			img_sample = floor( imag(sig[ind])*pow(2, nbits-1)/4/imag(sigma));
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
		
		sig_quantized[ind] = complex<float>( real_sample + 0.5, img_sample + 0.5);
	}
		
	return 0;

}


int cmplxData_quantize(vector< complex<float> > &sig, complex<double> sigma, int nbits, vector< complex<int8_t> >  &sig_quantized)
{
	
	//std::cout <<"nbits in complex data quantize is" <<nbits <<std::endl;
	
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
		
		//real_sample = round( real(sig[ind])*pow(2, nbits-1)/4/real(sigma));
		//img_sample = round( imag(sig[ind])*pow(2, nbits-1)/4/imag(sigma));

		// TODO check sigma
		if (nbits == 2)
		{
			//real_sample = round( real(sig[ind])/real(sigma));
                	//img_sample = round( imag(sig[ind])/imag(sigma));
			real_sample = floor( real(sig[ind])*pow(2, nbits-1)/4/real(sigma));
			img_sample = floor( imag(sig[ind])*pow(2, nbits-1)/4/imag(sigma));
		}
		else
		{
			//real_sample = round( real(sig[ind])*pow(2, nbits-1)/4/real(sigma));
			//img_sample = round( imag(sig[ind])*pow(2, nbits-1)/4/imag(sigma));
			real_sample = floor( real(sig[ind])*pow(2, nbits-1)/4/real(sigma));
			img_sample = floor( imag(sig[ind])*pow(2, nbits-1)/4/imag(sigma));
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
