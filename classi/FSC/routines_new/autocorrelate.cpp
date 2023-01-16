#include "module_FSC.h"

int Signal::autocorrelate(int start, int end, float &ac)
{	
	//autocorrelation function
        ac = 0.0;
        #pragma omp parallel for reduction(+:ac)
        for (int samp = start; samp<end; samp++)
        {
                ac +=  real(samples[samp]*conj(samples[samp]))/float(end-start) ;
        }

	
	return 0;
}
