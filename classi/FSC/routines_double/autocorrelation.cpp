//#include "module_FSC.h"
#include "correlator_utils.h"
// not normalized autocorrelation function

int autocorrelation(vector< complex<float> > &v, int start, int end, double &ac)
{
	//autocorrelation function
        
	ac = 0.0;
        #pragma omp parallel for reduction(+:ac)
        for (int samp = start; samp<end; samp++)
        {
                ac +=  real( complex<double>(v[samp])* complex<double>(conj(v[samp])) )/double(end-start) ;
        }


        return 0;
}
