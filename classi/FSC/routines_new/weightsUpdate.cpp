#include "module_FSC.h"

// Method of Subchunk class
//
// It calculates 'w1' and 'w2'
// It updates 'set.w1_pre' and 'set.w2_pre' for next operation

int Subchunk :: weightsUpdate()
{
	//weigths
	w1=(amp1/N1)/((amp1/N1)+(amp2/N2));
 	w2=(amp2/N2)/((amp1/N1)+(amp2/N2));
	
	set->w1_pre = w1;
	set->w2_pre = w2;	

	return 0;
}
