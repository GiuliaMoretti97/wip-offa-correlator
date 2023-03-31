#include "correlator_utils.h"

int Subchunk::computeSNRs()
{	
	//EsN0 compute 
	
	// sigma1 computed in SignalsAlignemnt
	standard_deviation(signal_1->samples, start, end, sigma1);

	// sigma2 computed in SignalsAlignemnt
	standard_deviation(signal_2->samples_aligned, start, end, sigma2);
	
	// sigmaC
	standard_deviation(signal_c->samples, start, end, sigmaC);

	//printf(" Sigma into ComputeSNRs ...\n");
	//printf(" sigma_1 = %f, sigma_2 = %f , sigma_c = %f \n", sigma1, sigma2, sigmaC);
	

	
	return 0;
}
