#include "module_FSC.h"

//standard_deviation 
//It assumes mean = 0
//
// INPUT:
// 	vector< complex<float> >  &v		reference to the vector of signal samples
// 	int start				starting index (from start...)
// 	int end					final index (... to end)
// OUTPUT:
// 	complex<float> &sigma		computed standard deviation  


int standard_deviation( vector< complex<float> >  &v, int start, int end, complex<double> &sigma)
{
        double real_sos = 0;
        double imag_sos = 0;
	int L = end-start;

        #pragma omp parallel for reduction(+:real_sos, imag_sos)
        for (int sample=start; sample<end; sample++)
        {
                 real_sos+= pow(real( complex<double>(v[sample])), 2);
                 imag_sos+= pow(imag( complex<double>(v[sample])) ,2);
        }
        
       	double real_sigma = sqrt(real_sos/double(L));
        double imag_sigma = sqrt(imag_sos/double(L));
        sigma = complex<double>(real_sigma, imag_sigma);



        return 0;
}

