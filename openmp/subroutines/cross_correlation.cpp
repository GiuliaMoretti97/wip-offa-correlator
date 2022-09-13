#include "giulia_module.h"

//cross correlation
int cross_correlation(int nthreads, int &ampcorr, vector< complex<double> > &s1, vector< complex<double> > &s2, complex<double> &sigma1, complex<double> &sigma2,  vector< complex<double> > &CC, vector<double> &nc)
{
	vector<double> CCmodule;
	int L = s2.size() - (2*ampcorr);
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
		for (int k=0; k<L; k++)
		{	
			int ID = omp_get_thread_num();
	 		c[ID] += (s1[ampcorr+k]*conj(s2[k+j]));
		}

		for (int k = 0; k<nthreads;k++)
		{
			c_sum += c[k] ;
		}
	
		CC.push_back(c_sum/(dL*sigma1*conj(sigma2)));
        	CCmodule.push_back(norm(CC[j]));
		nc.push_back(-ampcorr+j);
	}

	return 0;
}		  
