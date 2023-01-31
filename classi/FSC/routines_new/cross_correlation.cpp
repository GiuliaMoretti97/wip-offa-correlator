#include "module_FSC.h"

// Normalized Cross correlation function
// 
// INPUT:
// int nthreads  			number of threads for OpenMP parallelization
// int ampcorr  			correlation shifts
// vector< complex<float> > &s1  	reference to 1st signal
// vector< complex<float> > &s2  	reference to 2nd signal
// complex<float> &sigma1  		reference to standard deviation of 1st signal
// complex<float> &sigma2  		reference to standard deviation of 2nd signal
// int start  				starting signal index to correlate
// int end  				final signal index to correlate 
// 
// OUTPUT:
// vector< complex<float> > &CC		reference to the CrossCorrelation value, length (2*ampcorr+1)
// vector<int> &nc 			reference to a vector of indeces (-ampcorr, -ampcorr+1, ... 0 ..., +ampcorr-1, ampcorr)

int cross_correlation(int nthreads, int &ampcorr, vector< complex<float> > &s1, vector< complex<float> > &s2, complex<float> &sigma1, complex<float> &sigma2, int start, int end,  vector< complex<float> > &CC, vector<int> &nc)
{
	omp_set_num_threads(nthreads);
	int L = (end-start) - (2*ampcorr);
	float dL = L;
	
	complex<float> c[nthreads] = {0};
        complex<float> c_sum = 0;

	for (int j=0; j <= 2*ampcorr; j++)
        {
                c_sum = 0.0;
                for (int k = 0; k<nthreads;k++)
                {
                        c[k] = 0.0;
                }
                #pragma omp parallel for
                for (int k=start; k<(start+L); k++)
                {
                        int ID = omp_get_thread_num();
                        c[ID] += (s1[ampcorr+k]*conj(s2[k+j]));
                }

                for (int k = 0; k<nthreads;k++)
                {
                        c_sum += c[k] ;
                }

                CC.push_back(c_sum/(dL*sigma1*conj(sigma2)));
                nc.push_back(-ampcorr+j);
        }



	return 0;
}
