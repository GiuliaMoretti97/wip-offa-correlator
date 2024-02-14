//#include "module_FSC.h"
#include "correlator_utils.h"
//da controllare

int Subchunk::filtered_computeSNRs(bool iterative_fft, int r0, int rL)
{	
	int N = signal_1->fft_signal.size();
	double theta = init->mod_idx;
	double Fs = init->sampling_rate;
	double Rs = init->sym_rate;

	vector<complex<float>> fft_carrier_filtered_1(N, 0.0); //initialize with zeros
	vector<complex<float>> fft_carrier_filtered_2(N, 0.0); //initialize with zeros

	vector<complex<float>> inv_fft_carrier_filtered_1; //inverse of the fft on the carrier
	vector<complex<float>> inv_fft_carrier_filtered_2; //nverse of the fft on the carrier

	int L, n, n0, points;	// init
	double band; 	// init
	int A, B;
	if (!iterative_fft) {
		L = end - start;
		n = int(float(L)*0.95);
		n0 = int(float(L)*0.01); 
		band = double(60)/init->corr_time;
		points = round(60*float(N)/float(L));
		r0 = start;
		rL = end;
		A = start;
		B = end;
		printf(">>>>>>>>>> N = %d Points : %d\n", N, points);

	}
	else if (iterative_fft) {
		L = rL - r0;
		n = int(float(L)*0.95);
		n0 = int(float(L)*0.01); 
		band = double(3)/1.0;
		points = round(3*float(N)/float(L));
		A = start+r0;
		B = A + rL;
		printf(">>>>>>>>>> N = %d Points : %d\n", N, points);

	}

	// Compute ----------------------------------------------------------------------------------------------------------

	// Filter 
	for (int ind=0; ind<points; ind++)
	{
		// left size
		fft_carrier_filtered_1[ind] = signal_1->fft_signal[ind];
		fft_carrier_filtered_2[ind] = signal_2->fft_signal[ind];
		// right side
		fft_carrier_filtered_1[N-ind-1] = signal_1->fft_signal[N-ind-1];
		fft_carrier_filtered_2[N-ind-1] = signal_2->fft_signal[N-ind-1];
	}
	//
	fft(-1, fft_carrier_filtered_1, N, inv_fft_carrier_filtered_1);
	fft(-1, fft_carrier_filtered_2, N, inv_fft_carrier_filtered_2);
	// normalize 
	for (int ind=0; ind<N; ind++)
	{
		inv_fft_carrier_filtered_1[ind] = inv_fft_carrier_filtered_1[ind]/( complex<float> ( sqrt(float(N)),0) );
		inv_fft_carrier_filtered_2[ind] = inv_fft_carrier_filtered_2[ind]/( complex<float> ( sqrt(float(N)),0) );
	}
	// mean of abs value of inv fft filtered
	float mean_1 = 0.0;
	float mean_2 = 0.0;
	for (int ind=n0; ind<n; ind++)
	{
		mean_1 += sqrt( norm(inv_fft_carrier_filtered_1[ind]));
		mean_2 += sqrt( norm(inv_fft_carrier_filtered_2[ind]));
	}
	mean_1 = mean_1/float(n-n0);
	mean_2 = mean_2/float(n-n0);
	// variance of abs values
	float var_1 = 0.0; 
	float var_2 = 0.0;
	for (int ind=n0; ind<n; ind++) 
	{
		var_1 += pow((sqrt( norm(inv_fft_carrier_filtered_1[ind])) - mean_1), 2.0);
		var_2 += pow((sqrt( norm(inv_fft_carrier_filtered_2[ind])) - mean_2), 2.0);
	}
	var_1 = var_1/float(n-n0);
	var_2 = var_2/float(n-n0);
	float wnorm = mean_1/var_1 + mean_2/var_2; //w1+w2=1
	w1 = mean_1/var_1/wnorm;
	w2 = mean_2/var_2/wnorm;
	// N = N0*fs = (N_filtered/filter_band)*Fs
	double corr = ac_2_rot/ac_2;
	N1 = var_1*Fs/(band);					
	N2 = corr*var_2*Fs/(band);
	float Nc = pow(w1,2.0)*N1 + pow(w2,2.0)*N2;
	// amp_tot = sqrt(P_tot)
	// P_tot = P_carr/cos(mod_idx)^2
	amp1 = mean_1/cos(theta);	
	amp2 = mean_2/cos(theta);	
	SNR_1 = amp1*amp1/N1;
	SNR_2 = amp2*amp2/N2;

	// autocorrelation of the combined signal ac = Pc + Nc
	autocorrelation(signal_c->samples, start, end, ac);
	//autocorrelation(signal_c->samples, A, B, ac); //todo : testing 
	double Pc = ac - Nc;
	SNR_c = Pc/Nc;
	Gain_1 = SNR_c/SNR_1;
	Gain_2 = SNR_c/SNR_2;
	printf("\n----------Filtered Compute SNRs----------\n");
	printf("W1 : %.5f W2: %.5f\n", w1, w2);
	printf("SNR_carrier_1 : %f = %f dB\n", mean_1*mean_1/var_1, 10*log10(mean_1*mean_1/var_1));
	printf("SNR_carrier_2 : %f = %f dB\n", mean_2*mean_2/var_2, 10*log10(mean_2*mean_2/var_2));
	printf("N1 = %f, N2 = %f\n", N1, N2);
	printf("amp1 = %f, amp2 = %f\n", amp2, amp2);
	printf("Autocorrelation of the combined signal : %.6f\n", ac);
	printf("SNR_1 estimate : %.6f = %.6f\n", SNR_1, 10*log10(SNR_1));
	printf("SNR_2 estimate : %.6f = %.6f\n", SNR_2, 10*log10(SNR_2));
	printf("SNR_c estimate : %.6f = %.6f\n", SNR_c, 10*log10(SNR_c));
	printf("\n-------------------------------------------\n");

	// update
	set->w1_pre = w1;
	set->w2_pre = w2;
	signal_1->w = w1;
	signal_2->w = w2;
	signal_1->SNR = SNR_1;
	signal_2->SNR = SNR_2;
	signal_c->SNR = SNR_c;

	return 0;
}
