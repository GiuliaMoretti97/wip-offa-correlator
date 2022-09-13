#include "giulia_module.h"

//create the complex signal from in phase and in quadrature samples 
int complex_signal(int num, vector<double> &i, vector<double> &q, vector< complex<double> > &complex_signal)
{
	complex_signal.resize(num);
	#pragma omp parallel for schedule (dynamic,1000000)
	for (int sample=0; sample<num; sample++)
	{
	   complex<double>  cs (i[sample],q[sample]);
	   complex_signal[sample] = cs*0.5;
        }
return 0;
}
