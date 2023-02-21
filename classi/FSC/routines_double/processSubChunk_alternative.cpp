#include "module_FSC.h"

// Method of FSC class
// Process the list of SubChunks obj(:) 

int FSC::processSubChunks_alternative()
{
	// ---- initial usefull variables ----------------------------------------------------------------------
	
	int START, STOP;
        STOP = signal_1.samples.size() - int(init.buffer_time*signal_1.Fsampling);
        if (ichunk == 0)
        {
                START = int(init.buffer_time*signal_1.Fsampling); //can not process first part
        }
        else
        {
                START = 0;
        }
        int process_length = STOP - START;
	int subchunk_length = subchunk[0].end - subchunk[0].start; //the difference is always the same
	int num_subchunks = process_length/subchunk_length; 

	//-------------------------------------------------------------------------------------------------------
	// ----- cycle on subchunks ------------------------------------------------------------------------------
	
	for (int sub_iter=0; sub_iter<num_subchunks; sub_iter++)
	{	
		
		//printf(" sub_iter = %d, start = %d end = %d \n", sub_iter, subchunk[sub_iter].start, subchunk[sub_iter].end);
		
		// time alignment
		subchunk[sub_iter].signalsAlignment();
		//printf("... signals alignemnt with AP_delay done \n");
		
	
		//filtered type
		if (type == filtered)
		{	
			// calculate signal.samples_stopped
			// PLL
			subchunk[sub_iter].stopSignals();
			
			//calculate signal.fft_filtered
			// FFT + band pass filter
			subchunk[sub_iter].bandPassFilter();
			
			// is it time to correlate?	
                	if (subchunk[sub_iter].correlate_TF)
                	{
                        	subchunk[sub_iter].filtered_tauphaseUpdate();
                	}

   			if (sub_iter < num_subchunks -1)
                        {
                                subchunk[sub_iter+1].delay_res = subchunk[sub_iter].delay_res;
                                subchunk[sub_iter+1].phase_res = subchunk[sub_iter].phase_res;
                        }

	
		}
				
		//standard type
		if (type == standard)
		{
			//tau and phase update (cross correlation)
			if (subchunk[sub_iter].correlate_TF)
			{	
				subchunk[sub_iter].tauphaseUpdate();
			}

			if (sub_iter < num_subchunks -1)
			{
				subchunk[sub_iter+1].delay_res = subchunk[sub_iter].delay_res;	
				subchunk[sub_iter+1].phase_res = subchunk[sub_iter].phase_res;	
			}

		}                       
		
	}
		
	// ---------- finita tutta la fase di allineamento di s1 con s2 (aggiornando progressivamente tau and phase)
	
	
	// calcolo r12 e r21 su tutti i segnali allineati bene
	complex<double> r12 (0,0);
	complex<double> r21 (0,0);
	for (int ind=START; ind<STOP; ind++)
	{	
		r12 += complex<double>(signal_1.samples[ind])/complex<double>(signal_2.samples_rotated[ind]);
		r21 += complex<double>(signal_2.samples_rotated[ind])/complex<double>(signal_1.samples[ind]);
	}
	r12 = r12/double(process_length);
	r21 = r21/double(process_length);
	
	printf(" \n Avarage of s1/s2 and s2/s1 on chunk i = %d \n", ichunk);
	printf(" r12 = (%e, %e)	, r21 = (%e, %e) \n", real(r12), imag(r12), real(r21), imag(r21));

	// faccio il check sull'ultimo subchunk
	// s1 = subchunk[num_subchunks-1]->sigmal_1.samples
	// s2 = subchunk[num_subchunks-1]->sigmal_2.samples_rotated
	
	//allocate start and end indeces for last subchunk
	int start = subchunk[num_subchunks-1].start;
	int end = subchunk[num_subchunks-1].end;
		
	// autocorrelate last subchunk
	double ac_1, ac_2;
	autocorrelation(subchunk[num_subchunks-1].signal_1->samples, start, end, ac_1); 	
	autocorrelation(subchunk[num_subchunks-1].signal_2->samples_rotated, start, end, ac_2);

	// C12 from last subchunk
	complex<double> C12;
	C12 = subchunk[num_subchunks-1].maxcorr_complex;
	
	// evaluate weights
	PowerData low;
	PowerData high;
	check_pesi(double(ac_1), double(ac_2), C12, complex<double>(r12), complex<double>(r21), low, high);
	
	// combine s1 with s2 in low and high case
	vector< complex<float> > low_Scomb;
	vector< complex<float> > high_Scomb;
	weighted_sum(low.w1, low.w2, subchunk[num_subchunks-1].signal_1->samples, subchunk[num_subchunks-1].signal_2->samples_rotated, start, end, low_Scomb);	
	weighted_sum(high.w1, high.w2, subchunk[num_subchunks-1].signal_1->samples, subchunk[num_subchunks-1].signal_2->samples_rotated, start, end, high_Scomb);	
	
	// correlate s1 with low_Scomb and high_Scomb;
	vector< complex<double> > low_R1c;
	vector< complex<double> > high_R1c;
	vector<int> low_n1c;
	vector<int> high_n1c;
	int amp = 0; //sono allineati
	double low_r1c;
	double high_r1c;
	cross_correlation(nthreads, amp, subchunk[num_subchunks-1].signal_1->samples, low_Scomb, start, end, low_R1c, low_n1c);		
	cross_correlation(nthreads, amp, subchunk[num_subchunks-1].signal_1->samples, high_Scomb, start, end, high_R1c, high_n1c);		
	low_r1c = norm(low_R1c[amp]);
	high_r1c = norm(high_R1c[amp]);

	//standard deviation
	complex<double> sigma_1;
	complex<double> Lsigma_c;
	complex<double> Hsigma_c;
	standard_deviation(subchunk[num_subchunks-1].signal_1->samples, start, end, sigma_1);
	standard_deviation(low_Scomb, start, end, Lsigma_c);
	standard_deviation(high_Scomb, start, end, Hsigma_c);
	double normalize_LC = sqrt(norm(sigma_1*conj(Lsigma_c)));
	double normalize_HC = sqrt(norm(sigma_1*conj(Hsigma_c)));
	

	printf("\n ***** controllo se sono in LOW o in HIGH ***** \n");
	printf("C12 = (%.6f, %.6f) , modulo =  %.6f \n", real(C12), imag(C12), sqrt(norm(C12))); 
	printf("ac_1 = %.6f, ac_2 = %.6f \n", ac_1, ac_2);
	printf("r21 = (%.6f, %.6f) \n ", real(r21), imag(r21) );
	printf("r12 = (%.6f, %.6f) \n ", real(r12), imag(r12) );
	
	printf(" LOW: \n");
	printf(" w1 = (%e, %e) , w2 = (%f, %f) \n", real(low.w1), imag(low.w1), real(low.w2), imag(low.w2));
	printf(" p1 = %e, p2 = %e \n", low.p1, low.p2);
	printf(" n1 = %e, n2 = %e \n", low.n1, low.n2);
	printf(" r1c = %e \n", low_r1c);
	printf(" r1c normalized = %e \n", low_r1c/normalize_LC);
	printf(" SNR_1 = %.6f dB \n", 10*log10(low.p1/low.n1));
	printf(" SNR_2 = %.6f dB \n", 10*log10(low.p2/low.n2));
	
	printf(" HIGH: \n");
	printf(" w1 = (%e, %e) , w2 = (%f, %f) \n", real(high.w1), imag(high.w1), real(high.w2), imag(high.w2));
	printf(" p1 = %e, p2 = %e \n", high.p1, high.p2);
	printf(" n1 = %e, n2 = %e \n", high.n1, high.n2);
	printf(" r1c = %e \n", high_r1c);
	printf(" r1c normalized = %e \n", high_r1c/normalize_HC);
	printf(" SNR_1 = %.6f dB \n", 10*log10(high.p1/high.n1));
        printf(" SNR_2 = %.6f dB \n", 10*log10(high.p2/high.n2));





	for (int sub_iter=0; sub_iter<num_subchunks; sub_iter++)
	{	
		// ricomincio il ciclo sui subchunk dove
		// calcolo pesi
		// combino
		// calcolo snr
	}
	


	
		
	/*
		//update weights
		if (subchunk[sub_iter].update_w_TF)
		{
			subchunk[sub_iter].weightsUpdate();
			//printf("... weights updated \n");
		}
		if (sub_iter < num_subchunks -1)
		{
			subchunk[sub_iter+1].w1 = subchunk[sub_iter].w1;
			subchunk[sub_iter+1].w2 = subchunk[sub_iter].w2;
		}

				
	*/

	

	return 0;

}
