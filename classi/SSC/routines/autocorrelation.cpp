//#include "module_SSC.h"
#include "correlator_utils.h"

// not normalized autocorrelation function

int autocorrelation(vector<float> &v, int start, int end, double &ac)
{
	//autocorrelation function
        
	ac = 0.0;
        #pragma omp parallel for reduction(+:ac)
        for (int samp = start; samp<end; samp++)
        {
                ac +=  (double(v[samp])*double(v[samp]))/double(end-start) ;
        }


        return 0;
}
