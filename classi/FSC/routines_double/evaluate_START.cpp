#include "correlator_utils.h"

// called only for ichunk=0
// it evaluates if it is necessary to cut an initial buffer or not

int evaluate_START(FD fd, double Fs, int bL, int &START)
{
	
	START = 0;	//assume to have a positive delay
	

	vector<double> dt;
	dt.resize(bL);

	omp_set_num_threads(nthreads);
		
	#pragma omp parallel for
        for (int samp=0; samp<bL; samp++)
        {
		

		double t = double(samp)/Fs + fd.T0[0];

<<<<<<< HEAD
                int now = floor(double(samp)/Fs);

		if (now > 0)
		printf(" samp = %d, now = %d \n", samp, now);
		
=======
                int now = floor( double(samp)/Fs );
>>>>>>> branch_pc

	
		//Flight Dynamics polynomial coefficients
                double t0 = fd.T0[now];
                double d0 = fd.polynomial[now][0];
                double d1 = fd.polynomial[now][1];
                double d2 = fd.polynomial[now][2];
		
		dt[samp] = ( d0 + d1*(t-t0) + d2*(t-t0)*(t-t0) );
		
		if (dt[samp] < 0)
		{
			START = bL;		//if one is negative, cut a buffer
			exit(0);
		}
			
	}

	return 0;
}
