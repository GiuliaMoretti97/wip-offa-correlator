#include "module_FSC.h"

int Subchunk::compute_delay()
{
	double Fs = signal_1->Fsampling;
	//compute delay with FD polynomials
	for (int samp=start; samp<=end; samp++)
	{
		int now = floor(samp/Fs);

		double d_t0 = fd->t0[now];
		double t = (signal_1->T0) + (double)samp/Fs;
		double d_d0 = fd->d0[now];
		double d_d1 = fd->d1[now];
		double d_d2 = fd->d2[now];
		AP_delay[samp] = ( d_d0 + d_d1*(t-d_t0) + d_d2*(t-d_t0)*(t-d_t0) );
	}

	//printf("AP_delay length = %d \n", AP_delay.size());	
	return 0;
}



