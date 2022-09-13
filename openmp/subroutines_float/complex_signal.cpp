#include "giulia_module.h"

//create the complex signal from in phase and in quadrature samples 
int complex_signal(int num, vector<float> &i, vector<float> &q, vector< complex<float> > &complex_signal)
{
	complex_signal.resize(num);
	#pragma omp parallel for schedule (dynamic,1000000)
	for (int sample=0; sample<num; sample++)
	{
	   complex<float>  cs (i[sample],q[sample]);
	   complex_signal[sample] = cs*float(0.5);
        }
return 0;
}
