//#include "module_FSC.h"
#include "correlator_utils.h"
//da controllare

int Subchunk::filtered_computeSNRs()
{	
	
	int L = end - start;	
	int nbits = init->sample_size;
	double Fs = init->sampling_rate;
	double Rs = init->sym_rate;
	double theta = init->mod_idx;
	int N = signal_1->fft_signal.size();	
	double band = double(60)/init->corr_time;

	// filter on the carrier the FFT
	vector<complex<float>> fft_carrier_filtered_1(N, 0.0); //initialize with zeros
	vector<complex<float>> fft_carrier_filtered_2(N, 0.0); //initialize with zeros
	for (int ind=0; ind<60; ind++)
	{
		// left size
		fft_carrier_filtered_1[ind] = signal_1->fft_signal[ind];
		fft_carrier_filtered_2[ind] = signal_2->fft_signal[ind];

		// right side
		fft_carrier_filtered_1[N-ind-1] = signal_1->fft_signal[N-ind-1];
		fft_carrier_filtered_2[N-ind-1] = signal_2->fft_signal[N-ind-1];

	}

	// inverse of the filtered on the carrier
	vector<complex<float>> inv_fft_carrier_filtered_1;
	vector<complex<float>> inv_fft_carrier_filtered_2;
	fft(-1, fft_carrier_filtered_1, N, inv_fft_carrier_filtered_1);
	fft(-1, fft_carrier_filtered_2, N, inv_fft_carrier_filtered_2);
	// normalize 
	for (int ind=0; ind<N; ind++)
	{
		inv_fft_carrier_filtered_1[ind] = inv_fft_carrier_filtered_1[ind]/( complex<float> ( sqrt(float(N)),0) );
		inv_fft_carrier_filtered_2[ind] = inv_fft_carrier_filtered_2[ind]/( complex<float> ( sqrt(float(N)),0) );
	}

	// mean of inv_fft norm
	float mean_1 = 0.0;
	float mean_2 = 0.0;
	float mean2_1 = 0.0;
	float mean2_2 = 0.0;
	for (int ind=0; ind<N; ind++)
	{
		mean_1 += sqrt( norm(inv_fft_carrier_filtered_1[ind] ) ); //mean
		mean_2 += sqrt( norm(inv_fft_carrier_filtered_2[ind] ) );
		mean2_1 += norm(inv_fft_carrier_filtered_1[ind] ); //mean of squares
		mean2_2 += norm(inv_fft_carrier_filtered_2[ind] );

	}
	mean_1 = mean_1/float(N);	// apm of s1_carrier 
	mean_2 = mean_2/float(N);	// amp of s2_carrier
	mean2_1 = mean2_1/float(N);
	mean2_2 = mean2_2/float(N);

	// variance of inv_fft
	float var_1 = 0.0;
	float var_2 = 0.0;
	for (int ind=0; ind<N; ind++)
	{
		var_1 += pow( (norm(inv_fft_carrier_filtered_1[ind]) - mean2_1), 2.0);
		var_2 += pow( (norm(inv_fft_carrier_filtered_2[ind]) - mean2_2), 2.0);
	}
	var_1 = var_1/float(N);	//N1_filter on band
	var_2 = var_2/float(N);	//N2_filter on band

	float wnorm = sqrt( pow(mean_1/var_1, 2.0) + pow(mean_2/var_2, 2.0));
	// w = amp/N = sqrt(SNR/N) normalized
	w1 = mean_1/var_1/wnorm;
	w2 = mean_2/var_2/wnorm;
	// N = N0*fs = (N_filtered/filter_band)*Fs
	N1 = var_1*Fs/band;					
	N2 = var_2*Fs/band;
	float Nc = pow(w1,2.0)*N1 + pow(w2,2.0)*N2;
	// amp_tot = sqrt(P_tot)
	// P_tot = P_carr/cos(mod_idx)^2
	amp1 = sqrt(pow(mean_1, 2.0)/(pow(cos(theta),2.0)));	
	amp2 = sqrt(pow(mean_2, 2.0)/(pow(cos(theta),2.0)));	
	SNR_1 = amp1*amp1/N1;
	SNR_2 = amp2*amp2/N2;
	// autocorrelation of the combined signal ac = Pc + Nc
	double ac;
	autocorrelation(signal_c->samples, start, end, ac);
	double Pc = ac - Nc;
	SNR_c = Pc/Nc;
	Gain_1 = SNR_c/SNR_1;
	Gain_2 = SNR_c/SNR_2;
	signal_c->SNR = SNR_c;
	

	return 0;
}
