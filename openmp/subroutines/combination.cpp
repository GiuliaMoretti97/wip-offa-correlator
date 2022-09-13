#include "giulia_module.h"

//combination
int combination(vector< complex<double> > &s1, vector< complex<double> > &s2, double &w1, double &w2, vector< complex<double> > &combined_signal)
{	
	combined_signal.resize(s1.size());
	#pragma omp parallel
	{
		double w1a = w1;
		double w2a = w2;
		#pragma omp for
		for (int sample=0; sample<s2.size(); sample++)
		{
			combined_signal[sample] = (w1a*s1[sample]) + (w2a*s2[sample]);
		}
	}
	return 0;
}  
