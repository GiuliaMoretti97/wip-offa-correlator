#include "module_FSC.h"

int Subchunk::filtered_computeSNRs()
{
	// compute SNRs
	
	int ind0 = 0;
	int indN = signal_1->fft_filtered.size();

	//autocorrelation
	float ac1, ac2;
	autocorrelate(signal_1->fft_filtered, ind0, indN, ac1); 
	autocorrelate(signal_2->fft_filtered, ind0, indN, ac2);

		
	

	return 0;
}
