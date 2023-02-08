#include "module_FSC.h"

const double pi = 3.141592653589793;    //pi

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

	//autocorrelation
	float ac_1, ac_2;
	autocorrelation(signal_1->fft_filtered, ind0, indN, ac_1); 
	autocorrelation(signal_2->fft_filtered, ind0, indN, ac_2);

	//standard deviation
	complex<float> sigma_1;
	complex<float> sigma_2;
	standard_deviation(signal_1->fft_filtered, ind0, indN, sigma_1);
	standard_deviation(signal_2->fft_filtered, ind0, indN, sigma_2);
	
	float norm_corr = norm(sigma_1*conj(sigma_2));
	float corr = maxcorr*norm_corr/float(corrL);
	
	double SN0_1 = pow(10, (signal_1->SN0)/10);
	SNR_1 = SN0_1/(2*band);
        N1 = ac_1/(1+SNR_1);
        double X1 = sqrt(ac_1- N1);
	double X2 = corr/X1;
	N2 = ac_2 - pow(X2,2);
	
	X1 = X1/sqrt(2.0*Km);
	X2 = X2/sqrt(2.0*Km);

	amp1 = sqrt(2.0*Km)*X1;
	amp2 = sqrt(2.0*Km)*X2;
	double P1 = amp1*amp1;
	double P2 = amp2*amp2;
	N1 = ac_1 - P1;	
	N2 = ac_2 - P2;
	double snr1_filtered = P1/N1;		//linear	
	double snr2_filtered = P2/N2;		//
	double snr1_tot = 2.0*Kb*X1/N1;		//
	double snr2_tot = 2.0*Kb*X2/N2;		//
	
	// combined
	vector< complex<float> > fft_combined_samples;
	fft_combined_samples.resize(indN);
	for (int samp=0; samp<indN; samp++)
	{
		fft_combined_samples[samp] = float(w1)*signal_1->fft_filtered[samp] + float(w2)*signal_2->fft_filtered[samp];
	}
	float ac_c;
	autocorrelation(fft_combined_samples, ind0, indN, ac_c);
	double Ncomb = pow(w1,2)*N1 + pow(w2,2)*N2;
	double Pc = (ac_c - Ncomb);
	
	double snrc_filtered = Pc/Ncomb;

	double snrc = (snrc_filtered/snr1_filtered)*snr1_tot*Fs;

	SNR_1 = snr1_tot;
	SNR_2 = snr2_tot;
	SNR_c = snrc;

	return 0;
}
