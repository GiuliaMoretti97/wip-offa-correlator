#include "module_FSC.h"

int Subchunk::compute_delay()
{	
	// AP_delay is defined into a subchunk
	// AP_delay has subchunk length
	
	double Fs = signal_1->Fsampling;
	double bt = init->buffer_time; //effective buffer time
	double br = ceil(init->buffer_time); //entire records in a buffer

	//int sec_per_chunk = init->
	//compute delay with FD polynomials
	
	for (int samp=start; samp<end; samp++)
	{

		double t = double(samp)/Fs + double((br-bt)*Fs) + fd->T0[0]; //from START + buffer_offset + t0 of chunk 
		int now = floor(double(samp)/Fs + double((br-bt)*Fs)); //index of the record into the chunk
		
		//printf("time = %.10f \n", t);

		double t0 = fd->T0[now];
		double d0 = fd->polynomial[now][0];
		double d1 = fd->polynomial[now][1];
		double d2 = fd->polynomial[now][2];
		AP_delay.push_back( d0 + d1*(t-t0) + d2*(t-t0)*(t-t0) );
		//printf("at time %.10f delay %.10f is .. s\n",t,  d0 + d1*(t-t0) + d2*(t-t0)*(t-t0));
		
	}

	//printf("AP_delay length = %d \n", AP_delay.size());	
	return 0;
}



