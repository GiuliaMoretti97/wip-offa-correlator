#include "correlator_utils.h"

int Subchunk::computeSNRs()
{	
	// per chunk o per record?? 
	//EsN0 compute
	
	int now_1 = get_record(start, signal_1->_framesize);
	int now_2 = get_record(start, signal_2->_framesize);

	EsN0_1 = signal_1->EsN0[now_1];
	EsN0_2 = signal_2->EsN0[now_2];
	
	EsN0_c = 0.0 //TO DO	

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
