#include "module_FSC.h"

//standard_deviation 
//It assumes mean = 0
//
//INPUT:
// vector< complex<float> >  &v		reference to the vector of signal samples
// int start				starting index (from start...)
// int end				final index (... to end)
// OUTPUT:
// complex<float> &sigma		computed standard deviation  


int standard_deviation( vector< complex<float> >  &v, int start, int end, complex<float> &sigma)
{
        float real_sos = 0;
        float imag_sos = 0;
	int L = end-start;
        #pragma omp parallel for reduction(+:real_sos, imag_sos)
        for (int sample=start; sample<end; sample++)
        {
                 real_sos+= pow(real(v[sample]),2);
                 imag_sos+= pow(imag(v[sample]),2);
        }
        float real_sigma = sqrt(real_sos/double(L));
        float imag_sigma = sqrt(imag_sos/double(L));
        sigma = complex<float>(real_sigma, imag_sigma);



        return 0;
}

