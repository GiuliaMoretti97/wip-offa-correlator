#include "correlator_utils.h"

int Subchunk::computeSNRs()
{	
	// per chunk o per record?? 
	//EsN0 compute
	
	int now_1 = get_record(start, signal_1->_framesize);
	int now_2 = get_record(start, signal_2->_framesize);

	EsN0_1 = signal_1->EsN0[now_1];
	EsN0_2 = signal_2->EsN0[now_2];
	
	//EsN0_c	
	double mean_abs = 0.0;	//mean of abs value of sc
	double mean2 = 0.0;	//mean of square of sc
	double var = 0.0;	//variance of sc
	double sigma;		
	for (int ind=start; ind<end; ind++)
	{
		mean_abs += abs(signal_c->samples[ind]);
		mean2 += pow(signal_c->samples[ind],2);
	}
	mean_abs = mean_abs/double(end-start);
	mean2 = mean2/double(end-start);
	for (int ind=start; ind<end; ind++)
	{
		var += pow( (pow(signal_c->samples[ind],2) - mean2), 2);
	}
	var = var/double(end-start);
	sigma = sqrt( -4.0*pow(mean_abs,2) + sqrt( 16*pow(mean_abs,4) + 8*var))/2.0;
	EsN0_c = 1/(2.0*sigma*sigma);

	// sigma1 computed in SignalsAlignemnt
	standard_deviation(signal_1->samples, start, end, sigma1);

	// sigma2 computed in SignalsAlignemnt
	standard_deviation(signal_2->samples_aligned, start, end, sigma2);
	
	// sigmaC
	standard_deviation(signal_c->samples, start, end, sigmaC);

	//printf(" Sigma into ComputeSNRs ...\n");
	//printf(" sigma_1 = %f, sigma_2 = %f , sigma_c = %f \n", sigma1, sigma2, sigmaC);
	//printf(" EsN0_c = %.6f \n", EsN0_c);

	
	return 0;
}
