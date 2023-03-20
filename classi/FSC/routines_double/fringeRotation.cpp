#include "correlator_utils.h"

//Method of Subchunk class
//phase adjust 'signal_2.samples_interpolated' with respect to 'signal_1.samples'
//Calculate 'signal_2.samples_rotated' from 'start' to 'end'
//Not processed samples are set to zero

int Subchunk::fringeRotation()
{	
	double Fs = signal_1->Fsampling;
	
	//OpenMP use
	omp_set_num_threads(nthreads);
		
	int record_1 = 0;
	int record_2 = 0;
	int samp_count_1 = signal_1->_recordsize[record_1];
	int samp_count_2 = signal_2->_recordsize[record_2];

	//t0 of the first record in the chunk
	double t01 = signal_1->phaseLO_T0[0];
	double t02 = signal_2->phaseLO_T0[0];

	#pragma omp parallel for schedule(dynamic,1000000)
	for (int samp=start; samp<end; samp++)
	{
			
			
		double t1 = double(samp)/Fs + double(signal_1->buffer_offset)/Fs + t01;		//time wrt chunk0 
		double t2 = t1 + AP_delay[samp-start];						// t+tau
		

		while ( ceil((t1-t01)*Fs) >= samp_count_1 && record_1 < signal_1->_recordsize.size()-1)
                {
                        record_1 ++;
                        samp_count_1 += signal_1->_recordsize[record_1];
                }
		

		while ( ceil((t2-t02)*Fs) >= samp_count_2 && record_2 < signal_2->_recordsize.size()-1)
                {
                        record_2 ++;
                        samp_count_2 += signal_2->_recordsize[record_2];
                }

                int now_1 = record_1;
		int now_2 = record_2;
		
		
		if (samp == end-1)
		{
			printf("primo -> %d \n", int(ceil((t1-t01)*Fs)));
			printf("secondo -> %d \n", int(ceil((t2-t02)*Fs)));
			printf("t1 = %.12f , t2 = %.12f \n", t1, t2);
			printf("end = %d, now_1 = %d, now_2 = %d \n", samp, now_1, now_2);
			printf("samp_count_1 = %d, samp_count_2 = %d \n", samp_count_1, samp_count_2);
			printf(" delay = %f \n", AP_delay[samp-start]);
		}
		

			
		// phaseLO polynomial coefficients of signal_1
		double RFtoCH_1 = signal_1->phaseLO_polynomial[now_1][0];
		double f0_1 = signal_1->phaseLO_polynomial[now_1][1];
		double f1_1 = signal_1->phaseLO_polynomial[now_1][2];
		double f2_1 = signal_1->phaseLO_polynomial[now_1][3];
		double f3_1 = signal_1->phaseLO_polynomial[now_1][4];
		double ft0_1 = signal_1->phaseLO_T0[now_1];
		
		// phaseLO polynomial coefficients of signal_2
		double RFtoCH_2 = signal_2->phaseLO_polynomial[now_2][0];
		double f0_2 = signal_2->phaseLO_polynomial[now_2][1];
		double f1_2 = signal_2->phaseLO_polynomial[now_2][2];
		double f2_2 = signal_2->phaseLO_polynomial[now_2][3];
		double f3_2 = signal_2->phaseLO_polynomial[now_2][4];
		double ft0_2 = signal_2->phaseLO_T0[now_2];


		double phi_1 = (double)(RFtoCH_1*t1) + (double)(f0_1 + f1_1*(t1 - ft0_1) + f2_1*pow((t1 - ft0_1),2) + f3_1*pow((t1 - ft0_1),3));
		double phi_2 = (double)(RFtoCH_2*t2) + (double)(f0_2 + f1_2*(t2 - ft0_2) + f2_2*pow((t2 - ft0_2),2) + f3_2*pow((t2 - ft0_2),3));
		
		double delta_phi = 2.0*pi*(phi_2 - phi_1) + (set->phi_pre);
		
		//save phase (to delete)
		//signal_1->Phi[samp] = phi_1;
		//signal_2->Phi[samp] = phi_2;
		
		//samples rotated 
		signal_2->samples_rotated[samp] = signal_2->samples_interpolated[samp]*complex<float>(exp(img*delta_phi));

		


	}
	
	
	return 0;

}
