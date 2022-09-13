#include "giulia_module.h"
//standard deviation (assume mean = 0)
int standard_deviation( vector< complex<float> >  &v, complex<float> &sigma)
{
	float real_sos = 0;
	float imag_sos = 0;
	#pragma omp parallel for reduction(+:real_sos, imag_sos) 
        for (int sample=0; sample< v.size(); sample++)
        {
		 real_sos+= pow(real(v[sample]),2);
		 imag_sos+= pow(imag(v[sample]),2);
        }
	float real_sigma = sqrt(real_sos/(v.size()));
	float imag_sigma = sqrt(imag_sos/(v.size()));
	sigma = complex<float>(real_sigma, imag_sigma);

	return 0;
}
