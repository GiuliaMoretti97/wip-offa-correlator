//#include "module_FSC.h"
#include "correlator_utils.h"
//const double pi = 3.141592653589793;    //pi

int Subchunk::filtered_computeSNRs()
{
	// compute SNRs
	
	// fft_filtered vector has N of FFT size 
	// it is updated every subchunk process 

	
	double Fs = signal_1->Fsampling;
	double band = init->filter_bandwidth;
	double theta = init->mod_idx;
	double Km = (4.0/pi*pi)*(sin(theta)*sin(theta));
	double Kb = band/Fs;

	int corrL = end - start;

	int ind0 = 0;
	int indN = signal_1->fft_filtered.size();
	
        //standard deviation
        complex<double> sigma_1;
        complex<double> sigma_2;
        standard_deviation(signal_1->fft_filtered, ind0, indN, sigma_1);
        standard_deviation(signal_2->fft_filtered, ind0, indN, sigma_2);

	//autocorrelation (non normalizzata)
	double ac_1, ac_2;
	autocorrelation(signal_1->fft_filtered, ind0, indN, ac_1); 
	autocorrelation(signal_2->fft_filtered, ind0, indN, ac_2);
	ac_1 = ac_1/double(corrL);
	ac_2 = ac_2/double(corrL);
		
	// max corr e nromalizzato e devo denormalizzarlo
	double norm_corr = sqrt(norm(sigma_1*conj(sigma_2)));
	float corr = maxcorr*norm_corr/float(corrL);
	//double corr = maxcorr/float(corrL);
	
	double SN01_tot = pow(10, (signal_1->SN0)/10);
	double snr1_tot = SN01_tot/(2*band);
	double snr1_fil = (Km/Kb)*snr1_tot;

	N1 = ac_1/(snr1_fil + 1);
	amp1 = sqrt(snr1_fil*N1);
	
	double x1 = amp1/sqrt(2*Km);
	//double x2 = corr/x1i;
	double B = snr1_fil/(1+snr1_fil);
	double snr2_fil = pow(maxcorr,2)/(B - pow(maxcorr,2));
	
	//amp2 = x2*sqrt(2*Km);
	//N2 = ac_2 - pow(amp2,2);
	N2 = ac_2/(1+snr2_fil);
	amp2 = sqrt(snr2_fil*N2);
	double x2 = amp2/sqrt(2*Km);
	//double snr2_fil = amp2*amp2/N2;
	double snr2_tot = (Kb/Km)*snr2_fil;

	// combined
	vector< complex<float> > fft_combined_samples;
	fft_combined_samples.resize(indN);
	for (int samp=0; samp<indN; samp++)
	{
		fft_combined_samples[samp] = float(w1)*signal_1->fft_filtered[samp] + float(w2)*signal_2->fft_filtered[samp];
	}
	double ac_c;
	complex<double> sigma_c;
	standard_deviation(fft_combined_samples, ind0, indN, sigma_c);
	autocorrelation(fft_combined_samples, ind0, indN, ac_c);
	ac_c = ac_c/double(corrL);
	

	double Ncomb = pow(w1,2)*N1 + pow(w2,2)*N2;
	double Pc = (ac_c - Ncomb);
	
	double snrc_fil = Pc/Ncomb;
	
	// mistica provenienza 
	double snrc = (snrc_fil/snr1_fil)*snr1_tot*Fs;

	SNR_1 = snr1_tot;
	SNR_2 = snr2_tot;
	SNR_c = snrc;

	printf("\n ***** compute SNRs info ***** \n");
	printf("Km = %f, Kb = %f \n", Km, Kb);
	printf("ac_1 = %f, ac_2 = %f, ac_comb = %f \n", ac_1, ac_2, ac_c);
	printf("A1 = %e, A2 = %e \n", amp1, amp2);
	printf("X1 = %e, X2 = %e \n", x1, x2);
	printf("N1 = %e, N2 = %e \n", N1, N2);
	printf("Filtered SNR_1 = %e dB \n", 10*log10(snr1_fil));
	printf("Filtered SNR_2 = %e dB \n", 10*log10(snr2_fil));
	printf("Filtered SNR_C = %e dB \n", 10*log10(snrc_fil));
	printf("	 SNR_1 = %e dB \n", 10*log10(SNR_1));
	printf("	 SNR_2 = %e dB \n", 10*log10(SNR_2));
	printf("	 SNR_C = %e dB \n", 10*log10(SNR_c));

	return 0;
}
