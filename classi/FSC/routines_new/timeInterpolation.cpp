#include "module_FSC.h"

// sample_interpolated is inside signal_2
// sample_interpolated has signal_1 size with zero for not processed samples 

int Subchunk::timeInterpolation()
{
	double Fs = signal_1->Fsampling;

	//buffer_offset is due to the fact that buffer_2 = 2*buffer_1
	int buffer_offset;
	if (ichunk == 0)
	{
		buffer_offset = 0;
	}
	else
	{
		
		buffer_offset =  int(init->buffer_time*Fs);
	}
	
	//polyphase filter	
	
	//OpenMP use
        omp_set_num_threads(init->nthreads);
	#pragma omp parallel for
	for (int samp=start; samp<end; samp++)
	{
		
		int ind2 = samp + buffer_offset;			
		double tau = AP_delay[samp-start] + (set->tau_pre);	//positive or negative 
		int intsamp = floor((double)tau*Fs);		 	//positive or negative           
		double frac_delay = (double)tau*Fs - double(intsamp);	//positive (distance from point of  intsamp and point of tau)
								
			/*	
			if (samp == start)
			{
				//printf("delay_res at samp %d  = %e \n", samp, delay_res);
				printf("ind2 at  samp %d  = %d \n", samp, ind2);
				printf("int_samp at  samp %d  = %d \n", samp, intsamp);
				cout <<"s2 preso = " <<signal_2->samples[ind2] <<endl;
			}
			*/

		if ( abs(frac_delay) >=  numeric_limits<double>::epsilon() )
		{
			//large frac delay
			int Row = round(frac_delay*128);
			if (Row == 128)
			{
				//next sample
				signal_2->samples_interpolated[samp] = signal_2->samples[ind2+intsamp+1];
			}
			else
			{
				//interpolate
				complex<float> sum = 0;
				for (int col=0; col<64; col++)
				{
					sum += (signal_2->samples[ind2+intsamp-31+col])*(set->C_polyphase[Row*64+63-col]);
				}
				signal_2->samples_interpolated[samp] = sum;
			}

		}
		else
		{
			//same sample
			signal_2->samples_interpolated[samp] = signal_2->samples[ind2+intsamp];
		}
		
	}


	
	return 0;	
}

