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

	double Fc = 0;
	long int L = end - start; // subchunk length	
	long int N; // closest number of samples to L s.t. N=powof2
	closestPow2(L, N);
	//std::cout <<"L = "<<L <<" N = " <<N <<std::endl;
	//std::cout <<"local start = " <<start <<"local end = " <<end <<std::endl;
	//std::cout <<"samples_stopped size  = " << samples_stopped.size() <<std::endl;

	// subchunk samples idx =0,1,..L-1
	// zero idx = L,L+1,... N-1
	
	vector< complex<float> > v;
	v.resize(N);
	for (int ind=start; ind<end; ind++)
	{
		v[ind-start] = samples_stopped[ind]; //from pll (working with iterative)
		//v[ind-start] = samples[ind];
	}
	
	// -------------------- FFT of v --------------------
	fft(1, v, N, fft_signal);		//direct fft
	vector<complex<float>>().swap(v); 	//clean
	//printf(".............................................. %d \n", fft_signal.size());
	fft_filtered.resize(N);
	float pow_fft = 0.0;
	for (int ind=0; ind<N; ind++)
	{
		fft_signal[ind] = fft_signal[ind]/( complex<float> ( sqrt(float(N)),0) );	// normalization
		fft_filtered[ind] = fft_signal[ind];					// prepare for the filter
		pow_fft += norm(fft_signal[ind]);
	}

	// -------------------- band pass filter -------------------	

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
