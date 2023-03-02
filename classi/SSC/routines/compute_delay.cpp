//#include "module_SSC.h"
#include "correlator_utils.h"

int Subchunk::compute_delay()
{
	//compute delay with FD polynomials
	
	double SymRate = signal_1->symbol_rate;

        double bt;
	if (ichunk == 0 && start == 0)
	{
		bt = 0;
	}
	else
	{
		bt = init->buffer_time;  //effective buffer time
	}

        int br = ceil(bt);              //number of entire records (seconds)  in a buffer

        AP_delay.resize(end-start);

	omp_set_num_threads(nthreads);
        #pragma omp parallel for
        for (int samp=start; samp<end; samp++)
        {
                //t relative to T0
                //double(( double(br)-bt)) : because the buffer_time can be a fraction of second(s) but ....
                //...fd->T0[0] is the time_zero of the record corresponding to the initiall buffer in signal_1

                double t = double(samp)/SymRate + double(( double(br)-bt)) + fd->T0[0];

                //index of the record into the chunk
                int now = floor(double(samp)/SymRate + (double(br)-bt));

                //Flight Dynamics polynomial coefficients
                double t0 = fd->T0[now];
                double d0 = fd->polynomial[now][0];
                double d1 = fd->polynomial[now][1];
                double d2 = fd->polynomial[now][2];

                //A priori delay vector
		AP_delay[samp-start]  =(d0) + (d1*(t-t0)) + (d2*(t-t0)*(t-t0));

        }

	
	return 0;
}



