//#include "module_FSC.h"
#include "correlator_utils.h"

//Method of Signal class
//Autocorrelate a given number of samples (from start to end)  of the signal
//	INPUT: 
//	start, end  
//	OUTPUT:
//	ac

int Signal::autocorrelate(int start, int end, double &ac)
{	
	//autocorrelation function
        ac = 0.0;
        #pragma omp parallel for reduction(+:ac)
        for (int samp = start; samp<end; samp++)
        {
                ac +=  real( complex<double>(samples[samp])*complex<double>(conj(samples[samp])))/double(end-start) ;
        }

	
	return 0;
}
