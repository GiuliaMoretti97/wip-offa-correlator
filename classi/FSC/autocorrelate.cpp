#include "module_FSC.h"

int Signal::autocorrelate(vector <complex<float> > &s, double &ac)
{	
	//autocorrelation function
        ac = 0;
        #pragma omp parallel for reduction(+:ac)
        for (int k=0; k< s.size(); k++)
        {
                ac+=  real(s[k]*conj(s[k]))/s.size() ;
        }

	
	return 0;
}
