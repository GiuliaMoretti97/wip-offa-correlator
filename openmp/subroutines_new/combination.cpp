#include "module.h"

//combination
int combination(vector< complex<float> > &s1, vector< complex<float> > &s2, float &w1, float &w2, vector< complex<float> > &combined_signal)
{	
	combined_signal.resize(s2.size());
	#pragma omp parallel

	{
		float w1a = w1;
		float w2a = w2;
		//#pragma omp for schedule(dynamic,100000)
		#pragma omp for schedule(static)
		for (int sample=0; sample<s2.size(); sample++ )
		{
			
			combined_signal[sample] = (w1a*s1[sample]) + (w2a*s2[sample]);
		}
	}
	return 0;
} 
