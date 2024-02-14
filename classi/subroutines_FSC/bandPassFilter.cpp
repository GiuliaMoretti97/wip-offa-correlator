#include "correlator_utils.h"

int Subchunk::bandPassFilter(int START, int STOP, bool iterative_fft)
{
	
	double BP = (init->filter_bandwidth);		// filter bw
	int T = (int)init->corr_time; 			// correlation time 
	int R = (int)init->sampling_rate;		// record length in number of samples
	int L = end - start; 				// subchunk size in number of samples
	int num_step = ceil(double(L)/double(R));	// number of steps to divide FFT and mediate 
	int r0 = 0;
	int rL = 0;
	vector<double> local_phi_tau;
	vector<double> Phase_list;
	vector<double> Delay_list;
	vector<double> SNR1_list;
	vector<double> SNR2_list;
	vector<double> W1_list;
	vector<double> W2_list;
	double mean_phase = 0.0;
	double mean_delay = 0.0;
	double mean_SNR1 = 0.0;
	double mean_SNR2 = 0.0;
	double mean_w1 = 0.0;
	double mean_w2 = 0.0;

	
	if (!iterative_fft) {

		// samples stopped are subchunk size => 0, 1, .. L
		r0 = 0;
		rL = L;
		// Band pass filter
		signal_1->filter(r0, rL, BP);
		std::cout<<"Filtered FFT on s1 done!" <<std::endl;
		signal_2->filter(r0, rL, BP);
		std::cout<<"Filtered FFT on s2 done!" <<std::endl;
		// Cross Correlation
            	if (correlate_TF)
            	{
			// update delay and phase 
                	local_phi_tau = this->filtered_tauphaseUpdate();	// FFT side bands correlation
			phase_res += local_phi_tau[0];
			delay_res += local_phi_tau[1];
			this->filtered_tauphiCorrection();	               // complex correlation + update
            	}
		else {
			// use old delay and phase 
			delay_res = set->tau_pre;	
			phase_res = set->phi_pre;
		}

		// compute SNRs
		if (init->weights_mode == Tool && update_w_TF) 
		{
			if (init->mod_is_PCM_PSK_PM()) //BPSK
			{
				// compute record SNR
				this->filtered_computeSNRs(iterative_fft, start, end);
				// update
				set->w1_pre = w1;
				set->w2_pre = w2;
				signal_1->w = w1;
				signal_2->w = w2;
				signal_1->SNR = SNR_1;
				signal_2->SNR = SNR_2;
				signal_c->SNR = SNR_c;
			}
			else {
				printf("SNR will be computed outside Subchunk::bandPassFilter()\n");
			}
		}



	}
	else {
		printf("Into Iterative FFT bandPassFilter!\n");
		mean_delay = 0.0;
		mean_phase = 0.0;
		delay_res = set->tau_pre;
		phase_res = set->phi_pre;
		mean_SNR1 = 0.0;
		mean_SNR2 = 0.0;
		mean_w1 = 0.0;
		mean_w2 = 0.0;
		for (int step=0; step<num_step; step++)
		{	

			r0 = step*R;
			rL = r0 + R;
			if (rL>end) {
				rL = end;
				if (r0-rL==0) {
					break;
				}
			}

			//printf("step = %d/%d r0 = %d rL %d\n", step, num_step, r0, rL);

			// do FFT and side bands filter 
			signal_1->filter(r0, rL, BP);
			signal_2->filter(r0, rL, BP);
			//printf("Filtered FFT number %d / %d done!\n", step, num_step);

			// correlate
			local_phi_tau=filtered_tauphaseUpdate(); // FFT cross correlation
			Phase_list.push_back(local_phi_tau[0]);
			Delay_list.push_back(local_phi_tau[1]);

			// mediate res phase
			mean_phase += local_phi_tau[0];
			mean_delay += local_phi_tau[1];

			// Compute local SNR
			update_w_TF = true; //todo hardcoded
			if ( init->weights_mode == Tool && update_w_TF)
			{
				printf("Into Compute SNR %d/%d\n", step, num_step);
				if (init->mod_is_PCM_PSK_PM()) //BPSK
				{
					// compute record SNR
					this->filtered_computeSNRs(iterative_fft, r0, rL);
					SNR1_list.push_back(SNR_1);
					SNR2_list.push_back(SNR_1);
					W1_list.push_back(w1);
					W2_list.push_back(w2);

					mean_SNR1 += SNR_1;
					mean_SNR2 += SNR_2;
					mean_w1 += w1;
					mean_w2 += w2;

				}	

			}
				

		}
		
		mean_phase = mean_phase/double(num_step);
		mean_delay = mean_delay/double(num_step);

		mean_SNR1 = mean_SNR1/double(num_step);
		mean_SNR2 = mean_SNR2/double(num_step);
		mean_w1 = mean_w1/double(num_step);
		mean_w2 = mean_w2/double(num_step);
		set->w1_pre = mean_w1;
		set->w2_pre = mean_w2;
		signal_1->w = mean_w1;
		signal_2->w = mean_w2;
		signal_1->SNR = mean_SNR1;
		signal_2->SNR = mean_SNR2;
		signal_c->SNR = SNR_c;
		
		//update subchunk delay and phase
		phase_res += mean_phase;
		delay_res += mean_delay;
		this->filtered_tauphiCorrection();// complex correlation + update

		// print : local_mean, accumulated 
		//printf("DELAY\t%.6e\t%.6e\n", mean_delay, set->tau_pre);
		//printf("PHASE\t%.6e\t%.6e\n", mean_phase, set->phi_pre);
		//for (int ind=0; ind<Delay_list.size(); ind++) {
		//	printf("Delay_list\t%.6e\n", Delay_list[ind]);
		//}
		//for (int ind=0; ind<Phase_list.size(); ind++) {
		//	printf("Phase_list\t%.6e\n", Phase_list[ind]);
		//}
		//for (int ind=0; ind<SNR1_list.size(); ind++) {
		//	printf("SNR_list\t%.6e\t%.6e\n", SNR1_list[ind], SNR2_list[ind]);
		//	printf("W_list\t%.6e\t%.6e\n", W1_list[ind], W2_list[ind]);
		//}

		
	}
	
	return 0;
}
