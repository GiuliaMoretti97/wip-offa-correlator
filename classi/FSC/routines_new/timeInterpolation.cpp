#include "module_FSC.h"

// sample_interpolated is inside signal_2


int Subchunk::timeInterpolation()
{
	//OpenMP use
	omp_set_num_threads(init->nthreads);
	
	double Fs = signal_1->Fsampling;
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
	#pragma omp parallel for
	
	for (int samp=start; samp<end; samp++)
	{

		
		int ind2 = samp + buffer_offset;
		if (samp == start)
		{
			printf("delay_res at samp %d  = %e \n", samp, delay_res);
		}
		double tau = AP_delay[samp-start] + (set->tau_pre);	//positive or negative 
		int intsamp = floor((double)tau*Fs);		//positive or negative           
		double frac_delay = (double)tau*Fs - double(intsamp);	//positive (distance from point of  intsamp and point of tau)
								
		if ( abs(frac_delay) >=  numeric_limits<double>::epsilon() )
		{
			//frac delay grande 
			int Row = round(frac_delay*128);
			if (Row == 128)
			{
				//prendi quello dopo
				signal_2->samples_interpolated[samp] = signal_2->samples[ind2+intsamp+1];
			}
			else
			{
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
			//frac delay piccolissimo
			signal_2->samples_interpolated[samp] = signal_2->samples[ind2+intsamp];
		}
		
	}

	//printf("signal 2 samples interpolated length = %d \n", signal_2->samples_interpolated.size());
	//printf("last samp = %d \n", end-1);

	
	return 0;	
}

