#include "giulia_module.h"

//autocorrelation function
int auto_correlation(vector< complex<float> > &s, float &ac)
{
	ac = 0;
	#pragma omp parallel for reduction(+:ac)
	for (int k=0; k< s.size(); k++)
	{
		ac+=  real(s[k]*conj(s[k]))/s.size() ;
	}

	return 0;
}
