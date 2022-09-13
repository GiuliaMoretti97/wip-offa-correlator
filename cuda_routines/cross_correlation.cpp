#include "routines.h"
//cross correlation
int cross_correlation(int span, int ampcorr, float *i1, float *q1, float *i2, float *q2, complex<float> sigma1, complex<float> sigma2, complex<float> *CC)
{
	int L = span - (2*ampcorr);
	for (int i=0; i<(2*ampcorr+1); i++)
	{ 	
		complex<float> c=0;
		for (int j=0; j<L; j++)
		{
			int s1_ind = j+ampcorr;
			int s2_ind = j+i;
			complex<float> s1 (i1[s1_ind], q1[s1_ind]);
			complex<float> s2 (i2[s2_ind], -q2[s2_ind]);
			c += s1*s2/((float)L*sigma1*conj(sigma2));
		}
		CC[i] = c;
	}

		
	return 0;
}		  
