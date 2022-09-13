#include "giulia_module.h"
//standard deviation (assume mean = 0)
int standard_deviation( vector< complex<double> >  &v, complex<double> &sigma)
{
	double real_sos = 0;
	double imag_sos = 0;
	#pragma omp parallel for reduction(+:real_sos, imag_sos) 
        for (int sample=0; sample< v.size(); sample++)
        {
		 real_sos+= pow(real(v[sample]),2);
		 imag_sos+= pow(imag(v[sample]),2);
        }
	double real_sigma = sqrt(real_sos/(v.size()));
	double imag_sigma = sqrt(imag_sos/(v.size()));
	sigma = complex<double>(real_sigma, imag_sigma);

	return 0;
}
