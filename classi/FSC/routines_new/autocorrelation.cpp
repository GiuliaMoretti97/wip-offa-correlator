#include "module_FSC.h"

// not normalized autocorrelation function

int autocorrelation(vector< complex<float> > &v, int start, int end, float &ac)
{
	//autocorrelation function
        
	ac = 0.0;
        #pragma omp parallel for reduction(+:ac)
        for (int samp = start; samp<end; samp++)
        {
                ac +=  real(v[samp]*conj(v[samp]))/float(end-start) ;
        }


        return 0;
}
