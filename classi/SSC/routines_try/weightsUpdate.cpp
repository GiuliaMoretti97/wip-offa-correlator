#include "module_SSC.h"

int Subchunk::weightsUpdate()
{
	
	// temporaneo
	double wnorm = sqrt( pow(EsN0_1,2) + pow(EsN0_2,2) );

	w1 = EsN0_1/wnorm; 	
	w2 = EsN0_2/wnorm;
		
	//update w
	set->w1_pre = w1;
	set->w2_pre = w2;

	return 0;
}
