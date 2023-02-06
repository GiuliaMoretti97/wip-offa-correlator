#include "module_FSC.h"

int Subchunk::filtered_tauphaseUpdate()
{
	// filtered cross correlation and tau and phase update
	
	double Fs = signal_1->Fsampling;
	double fsc = signal_1->subcarrier_frequency;
	int N = signal_1->fft_filtered.size();
	int ampcorr = init->corr_shift;
	
	//lower indeces
	int start_1 = 0;
	int end_1 = N/2;
	//upper indeces
	int start_2 = N/2;
	int end_2 = N;


	//cross correlation
	//cross_correlation(nthreads, ampcorr, signal_1->fft_filtered, signal_2->fft_filtered, complex<float> &sigma1, complex<float> &sigma2, int start, int end,  vector< complex<float> > &CC, vector<int> &nc);

	// signal_1->fft_filtered
	// signal_2->fft_filtered
	// 
	
	return 0;
}

