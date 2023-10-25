#include "correlator_utils.h"

// method of Signal class
// INPUT
// 	int start
// 	int end
// 	int band (filter bandwidth)
//
// it fills signal.fft_filtered 

int Signal::filter(int start, int end, double band)
{
	

	//double Fc = 110;
	//double Fc = 112.6467846787680;
	double Fc = 0;

	// subchunk length
	int L = end - start;	
	// closest number of samples to L s.t. N=powof2
	int N;
	closestPow2(L, N);

	// allocate vector to be FFT
	// subchunk samples idx =0,1,..L-1
	// zero idx=L,L+1,... N-1
	vector< complex<float> > v;
	v.resize(N);
	for (int ind=start; ind<end; ind++)
	{
		v[ind-start] = samples_stopped[ind]; //from pll
		//v[ind-start] = samples[ind];
	}
	
	
	// -------------------- FFT of v --------------------
	vector< complex<float> > vFFT;
	fft(1, v, N, vFFT);		//direct fft
	//printf(".............................................. %d \n", vFFT.size());
	fft_signal.resize(N);
	fft_filtered.resize(N);
	fft_norm.resize(N);
	float pow_fft = 0.0;
	for (int ind=0; ind<N; ind++)
	{
		fft_signal[ind] = vFFT[ind]/( complex<float> ( sqrt(float(N)),0) );	// normalization
		fft_filtered[ind] = fft_signal[ind];					// prepare for the filter
		fft_norm[ind] = norm(fft_signal[ind]);					// not used
		pow_fft += fft_norm[ind];
	}

	// -------------------- band pass filter -------------------
	int ind_max = max_element(fft_norm.begin(), fft_norm.end()) - fft_norm.begin();
	complex<float> max_of_fft = fft_signal[ind_max];
	
	//printf("MAX of FFT of the signal : [%f\t%f]\n", real(max_of_fft), imag(max_of_fft));
	// printf("Sum of squares of the FFT : %.6f\n", pow_fft);
	// printf("Power of the signal after FFT : %.6f\n", pow_fft/float(N));
	

	double nLf = - subcarrier_frequency - band/2.0 + Fc; 	//negative low
	double nUf = - subcarrier_frequency + band/2.0 + Fc;	//negative up 
	double pLf =  subcarrier_frequency - band/2.0 + Fc;	//positive low
	double pUf =  subcarrier_frequency + band/2.0 + Fc;	//positive up 

	int nLfbin = round( (nLf)*double(N)/Fsampling) + N ;
	int nUfbin = round( (nUf)*double(N)/Fsampling) + N ; 
	int pLfbin = round( (pLf)*double(N)/Fsampling);
	int pUfbin = round( (pUf)*double(N)/Fsampling);

	
	if (pLf<0 || pUf> Fsampling/2)
	{
		printf("\n ERROR! Input Input quantities do not define a PB filter \n");
		exit(0);
	}
	
	
	for (int ind=0; ind<pLfbin; ind++)
	{
		fft_filtered[ind] = 0;
	}
	for (int ind=pUfbin; ind<nLfbin; ind++)
	{
		fft_filtered[ind]= 0;
	}
	for (int ind=nUfbin; ind<N; ind++)
	{
		fft_filtered[ind] = 0;
	}
	

	// -------------------------------------------------------	
	/*	
	printf(" \n ***** FFT filtered info ***** \n");
	printf("BP = %f, Fsc = %f \n", band, subcarrier_frequency);
	printf("nLf = %f , nLfbin = %d \n", nLf, nLfbin);
	printf("nUf = %f , nUfbin = %d \n", nUf, nUfbin);
	printf("pUf = %f , pUfbin = %d \n", pUf, pUfbin);
	printf("pLf = %f , pLfbin = %d \n", pLf, pLfbin);
	*/

	return 0;

}
