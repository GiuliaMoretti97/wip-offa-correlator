#include "module_FSC.h"

int Subchunk::timeInterpolation(int buffer_offset)
{
	//start , end = subchunk index in the chunk array
	
	// s_out = signal_2->samples_interpolated;
	double Fs = signal_1->Fsampling;
	//printf("buffer_offset = %d \n", buffer_offset); 
	
	#pragma omp parallel for
	for (int samp=start; samp<=end; samp++)
	{
		double tau = AP_delay[samp-start] + delay_res; //AP_delay cresce 
		int intsamp = floor((double)tau*Fs); 
		double frac_delay = (double)tau*Fs - intsamp;

		if (samp == 39865141)
		{
			cout<<"campione maledetto ----> " <<signal_2->samples[buffer_offset+samp+intsamp] <<endl;
		        cout<<"vado a pescare campione a indice  = " << buffer_offset+samp+intsamp <<endl;
			printf("buffer_offset = %d, intsamp = %d  samp = %d \n", buffer_offset, intsamp, samp);	
		}

		if ( abs(frac_delay) >=  numeric_limits<double>::epsilon() )
		{
			int Row = round(frac_delay*128);
			if (Row == 128)
			{
				//prendi quello dopo
				signal_2->samples_interpolated[samp] = signal_2->samples[buffer_offset+samp+intsamp+1];
			}
			else
			{
				complex<float> s_out_summ = 0;
				for (int col=0; col<64; col++)
				{
					 s_out_summ += (signal_2->samples[buffer_offset+samp+intsamp-31+col])*(set->C_polyphase[Row*64+63-col]);
				}
				signal_2->samples_interpolated[samp] = s_out_summ;

			}

		}
		else
		{
			signal_2->samples_interpolated[samp] = signal_2->samples[buffer_offset+samp+intsamp];
		}
		
		//cout << signal_2->samples_interpolated[samp] <<endl; qui e' pieno


	}
	return 0;	
}

