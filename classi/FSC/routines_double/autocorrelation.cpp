#include "correlator_utils.h"

// It computes the not normalized autocorrelation function of a complex signal
//
// INPUT:
// vector< complex<float> > &v
// int start
// int end
//
// OUTPUT:
// double &ac
int autocorrelation(vector< complex<float> > &v, int start, int end, double &ac)
{
	//autocorrelation function
        
	ac = 0.0;
        #pragma omp parallel for reduction(+:ac)
        for (int samp = start; samp<end; samp++)
        {

                //ac +=  sqrt( norm( complex<double>(v[samp])* complex<double>(conj(v[samp])) ))/double(end-start) ;
                ac +=  norm(v[samp]);
        }
        ac = ac/double(end-start);


        return 0;
}
