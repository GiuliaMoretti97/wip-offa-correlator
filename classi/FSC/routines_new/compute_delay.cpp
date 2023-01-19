#include "module_FSC.h"

int Subchunk::compute_delay()
{	
	// AP_delay is defined into a subchunk
	// AP_delay has subchunk length
		
	double Fs = signal_1->Fsampling;
	double bt = init->buffer_time;	//effective buffer time
	int br = ceil(bt);		//number of entire records (seconds)  in a buffer
	AP_delay.resize(end-start);
	
	
	omp_set_num_threads(init->nthreads);
	#pragma omp parallel for 	
	for (int samp=start; samp<end; samp++)
	{	
		//t relative to T0 
		//double(( double(br)-bt)) : because the buffer_time can be a fraction of second(s) but .... 
		//...fd->T0[0] is the time_zero of the record corresponding to the initiall buffer in signal_1
		double t = double(samp)/Fs + double(( double(br)-bt)) + fd->T0[0];
		
		//index of the record into the chunk
		int now = floor(double(samp)/Fs + (double(br)-bt));
		
		/*
		if (samp == start)
		{
			cout<< "nowwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwww "<< now <<endl;
			printf("fd_t0_abs = %.16f \n", fd->T0[0]);
			printf("fd_t0 = %.16f \n", fd->T0[now]);
			printf("t  = %.16f \n", t );
			printf("[d0,d1,d2]  = %.16f, %.16f, %.16f \n", fd->polynomial[now][0], fd->polynomial[now][1], fd->polynomial[now][2]);
		}
		*/

		double t0 = fd->T0[now];
		double d0 = fd->polynomial[now][0];
		double d1 = fd->polynomial[now][1];
		double d2 = fd->polynomial[now][2];
		
		//A priori delay vector 
		AP_delay[samp-start] = ( d0 + d1*(t-t0) + d2*(t-t0)*(t-t0) );
		
	}

	return 0;
}



