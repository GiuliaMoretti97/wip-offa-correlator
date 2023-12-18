#include "correlator_utils.h"

// Not normalized COMPLEX Cross correlation function 
// 
// INPUT:
// int nthreads  			number of threads for OpenMP parallelization
// int ampcorr  			correlation shifts
// vector< complex<float> > &s1  	reference to 1st signal
// vector< complex<float> > &s2  	reference to 2nd signal
// int start  				starting signal index to correlate
// int end  				final signal index to correlate 
// 
// OUTPUT:
// vector< complex<float> > &CC		reference to the CrossCorrelation value, length (2*ampcorr+1)
// vector<int> &nc 			reference to a vector of indeces (-ampcorr, -ampcorr+1, ... 0 ..., +ampcorr-1, ampcorr)

int cross_correlation(int nthreads, int &ampcorr, vector< complex<float> > &s1, vector< complex<float> > &s2, int start, int end,  vector< complex<double> > &CC, vector<int> &nc)
{
	omp_set_num_threads(nthreads);
	int L = (end-start) - (2*ampcorr);
	double dL = L;
	
	complex<double> c[nthreads] = {0};
        complex<double> c_sum = 0;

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
                        c[ID] +=  complex<double>(s1[ampcorr+k])*complex<double>(conj(s2[k+j]));

                }

                for (int k = 0; k<nthreads;k++)
                {
                        c_sum += c[k] ;
                }

                CC.push_back(c_sum/dL);
                nc.push_back(-ampcorr+j);
        }
        
	return 0;
}

int correlate_sign_vs_sigal(int nthreads, int &ampcorr, vector< complex<float> > &s1, vector< complex<float> > &s2, int start, int end,  vector< complex<double> > &CC, vector<int> &nc)
{
	omp_set_num_threads(nthreads);
	int L = (end-start) - (2*ampcorr);
	double dL = L;
	
	complex<double> c[nthreads] = {0};
        complex<double> c_sum = 0;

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
                        complex<double> xsig = complex<double> ( sign(real(s1[ampcorr+k])), sign(imag(s1[ampcorr+k])) );
                        c[ID] +=  xsig*complex<double>(conj(s2[k+j]));

                }

                for (int k = 0; k<nthreads;k++)
                {
                        c_sum += c[k] ;
                }

                CC.push_back(c_sum/dL);
                nc.push_back(-ampcorr+j);
        }
        
	return 0;
}
