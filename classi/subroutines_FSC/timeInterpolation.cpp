//#include "module_FSC.h"
#include "correlator_utils.h"
// Method of Subchunk class
//
// It time aligns signal_2.samples with signal_1.samples
// It calculates 'signal_2.sample_interpolated'
// sample_interpolated has signal_1 size with zero for not processed samples 

int Subchunk::timeInterpolation()
{
	//printf("\n\n --- time interpolation --- \n\n");
	double Fs = signal_1->Fsampling;
	
	//buffer_offset is due to the fact that buffer_2 = 2*buffer_1
	int bo;
	if (ichunk == 0)
	{
		bo = 0;
	}
	else
	{
		
		bo =  int(init->buffer_time*Fs);
	}
	
	//polyphase filter	
	//print number of iterations of loop
	//printf("number of iterations = %d \n", end-start);
	//OpenMP use
	
	omp_set_num_threads(nthreads);
	//omp_set_num_threads(1);

	bool found_problem=false;
	
	#pragma omp parallel for 
	for (int samp=start; samp<end; samp++)
	{
		if (!found_problem) {

			int ind2 = samp + bo;			
			double tau = AP_delay[samp-start] + (set->tau_pre);	//positive or negative 
			int intsamp = floor((double)tau*Fs);		 	//positive or negative           
			double frac_delay = (double)tau*Fs - double(intsamp);	//positive (distance from point of  intsamp and point of tau)
			
			if (ind2+intsamp > signal_2->samples.size())
			{
				printf("PROBLEMA QUI %d \n", samp);
				printf("clock offset = %f \n", set->tau_pre);
				printf(" delay =  %f \n", AP_delay[samp-start]);
				printf("tau = %f \n", tau);
				printf("intsamp = %d \n", intsamp);
				printf("frac_delay = %f \n", frac_delay);
				printf("ind2 = %d \n", ind2);
				//TODO check if performances are worse with this critical section
				#pragma omp critical
				{
					found_problem=true;		
				}
			}	

			if (!found_problem && ( abs(frac_delay) >=  numeric_limits<double>::epsilon()) )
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

		
	}

	// printf("signal_2->samples[start] : %.6f \t %.6f \n", real(signal_2->samples[start]), imag(signal_2->samples[start]));
	// printf("signal_2->samples_interpolated [start] : %.6f \t %.6f \n", real(signal_2->samples_interpolated[start]), imag(signal_2->samples_interpolated[start]));
	// printf("signal_2->samples[end] : %.6f \t %.6f \n", real(signal_2->samples[end-1]), imag(signal_2->samples[end-1]));
	// printf("signal_2->samples_interpolated [end] : %.6f \t %.6f \n", real(signal_2->samples_interpolated[end-1]), imag(signal_2->samples_interpolated[end-1]));
	if (found_problem)  {
		printf("Found a problem of type: <<PROBLEMA QUI>> \n");
		return 666;
	}

	//printf("\n--- time interpolation done --- \n");
	return 0;	
}

