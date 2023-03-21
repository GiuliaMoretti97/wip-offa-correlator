//#include "module_SSC.h"
#include "correlator_utils.h"

//standard_deviation 
//It assumes mean = 0
//
//INPUT:
// 	ector<float>  &v			reference to the vector of signal samples
// 	int start				starting index (from start...)
// 	int end					final index (... to end)
// OUTPUT:
// 	double &sigma				computed standard deviation  


int standard_deviation( vector<float> &v, int start, int end, double &sigma)
{ 
        double sos = 0.0;
	int L = end-start;

        #pragma omp parallel for reduction(+:sos)
        for (int sample=start; sample<end; sample++)
        {
                 sos += pow(double(v[sample]), 2);
        }
        
       	sigma = sqrt(sos/double(L));

        return 0;
}

