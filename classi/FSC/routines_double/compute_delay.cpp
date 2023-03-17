#include "correlator_utils.h"

// Method of Subchunk class
// It computes the AP_delay of the samples from 'start' to 'end'
// AP_delay is defined into a subchunk
// AP_delay has subchunk length

int Subchunk::compute_delay()
{	
		
	double Fs = signal_1->Fsampling;
	int record = 0;
	int samp_count = signal_1->_recordsize[record];

	AP_delay.resize(end-start);
	
	
	omp_set_num_threads(nthreads);
	#pragma omp parallel for 	
	for (int samp=start; samp<end; samp++)
	{	
		//t relative to T0 
		//buffer_offset : because the buffer_time can be a fraction of record(s) but .... 
		//...fd->T0[0] is the time_zero of the record corresponding to the initial buffer in signal_1
		
		double t = double(samp)/Fs + double(signal_1->buffer_offset)/Fs + fd->T0[0];
		
		
		while (samp + signal_1->buffer_offset >= samp_count)
		{
			record ++;
			samp_count += signal_1->_recordsize[record];
		}
		
		if (samp == start)
		{
			printf("start = %d , record = %d \n", start, record);
		}

		int now = record;
				
		//index of the record into the chunk
		//int now = floor(double(samp)/Fs + (double(br)-bt));
		
		//Flight Dynamics polynomial coefficients 
		double t0 = fd->T0[now];
		double d0 = fd->polynomial[now][0];
		double d1 = fd->polynomial[now][1];
		double d2 = fd->polynomial[now][2];
		
		//A priori delay vector 
		AP_delay[samp-start] = ( d0 + d1*(t-t0) + d2*(t-t0)*(t-t0) );
		
	}

	return 0;
}



