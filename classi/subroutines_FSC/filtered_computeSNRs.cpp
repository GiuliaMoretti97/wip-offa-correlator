//#include "module_FSC.h"
#include "correlator_utils.h"
//da controllare

int Subchunk::filtered_computeSNRs()
{	
	
	int nbits = init->sample_size_out;
	double Fs = init->sampling_rate;
	double Rs = init->sym_rate;
	double theta = init->mod_idx;
	int ampcorr;
	double p11, p22, p12, p21;
	
	int N = signal_1->fft_filtered.size();
	int N2 = signal_1->fft_filtered.size();
	printf("N1  = %d N2 = %d \n", N, N2);
	
	double band = init->filter_bandwidth;
	double fsc = signal_1->subcarrier_frequency;
	double Fc = 0.0;	
	double nLf = - fsc - band/2.0 + Fc; 	//negative low
	double nUf = - fsc + band/2.0 + Fc;	//negative up 
	double pLf =  fsc - band/2.0 + Fc;	//positive low
	double pUf =  fsc + band/2.0 + Fc;	//positive up 

	int nLfbin = round( (nLf)*double(N)/Fs) + N ;
	int nUfbin = round( (nUf)*double(N)/Fs) + N ; 
	int pLfbin = round( (pLf)*double(N)/Fs);
	int pUfbin = round( (pUf)*double(N)/Fs);
	int n = (- nLfbin + nUfbin) + (- pLfbin + pUfbin);

	vector< complex<float> > inv_fft_1;
	vector< complex<float> > inv_fft_2;
	fft(-1, signal_1->fft_filtered, N, inv_fft_1);
	fft(-1, signal_2->fft_filtered, N, inv_fft_2);
	
	for (int i=0; i<N; i++)
	{
		inv_fft_1[i] = inv_fft_1[i]/ (complex<float> (sqrt(float(N)), 0));
		inv_fft_2[i] = inv_fft_2[i]/ (complex<float> (sqrt(float(N)), 0));
	}
        
	//-------------------------------------------------------------------------------------------------------------------------
        //update phi_res and delay_res

        //lower indeces
        int start_U = 0;
        int end_U = N/2;
        //upper indeces
        int start_L = N/2;
        int end_L = N;

	// create 1bit signal
	// capire la dimensione dei vettori
	signal_1->x.resize(N);
	signal_2->x.resize(N);
	for (int ind=0; ind<N; ind++)
	{
		//signal_1->x[ind] = complex<float> ( sign(real(signal_1->fft_filtered[ind])), sign(imag(signal_1->fft_filtered[ind])) );
		signal_1->x[ind] = complex<float> ( sign(real(inv_fft_1[ind])), sign(imag(inv_fft_1[ind])) );
		signal_2->x[ind] = complex<float> ( sign(real(inv_fft_2[ind])), sign(imag(inv_fft_2[ind])) );
		//signal_2->x[ind] = complex<float> ( sign(real(signal_2->fft_filtered[ind])), sign(imag(signal_2->fft_filtered[ind])) );
	}
	printf("........................ \n");

	//autocorrelate samples of the signals corresponding to the subchunk
	//from start to end
	double ac_1, ac_2, ac_c;
	autocorrelation(inv_fft_1, 0, N, ac_1);
	autocorrelation(inv_fft_2, 0, N, ac_2);
	autocorrelation(signal_c->samples, start, end, ac_c);	//??
	//ac_1 = ac_1*double(N/n);
	//ac_2 = ac_2*double(N/n);

	// p11
	ampcorr = 0;
	vector< complex<double> > CC_11;
	vector<int> nc_11;
	//cross_correlation(nthreads, ampcorr, signal_1->x, signal_1->fft_filtered, 0, N, CC_11, nc_11);
	cross_correlation(nthreads, ampcorr, signal_1->x, inv_fft_1, 0, N, CC_11, nc_11);
	p11 = sqrt(norm(CC_11[ampcorr]));
	//p11 = p11*double(N/n);

	// p22
	ampcorr = 0;
	vector< complex<double> > CC_22;
	vector<int> nc_22;
	//cross_correlation(nthreads, ampcorr, signal_2->x, signal_2->fft_filtered, 0, N, CC_22, nc_22);
	cross_correlation(nthreads, ampcorr, signal_2->x, inv_fft_2, 0, N, CC_22, nc_22);
	p22 = sqrt(norm(CC_22[ampcorr]));
	//p22 = p22*double(N/n);

	// p12
	ampcorr = 0;
	vector< complex<double> > CC_12;
	vector<int> nc_12;
	//cross_correlation(nthreads, ampcorr, signal_1->x, signal_2->fft_filtered, 0, N, CC_12, nc_12);
	cross_correlation(nthreads, ampcorr, signal_1->x, inv_fft_2, 0, N, CC_12, nc_12);
	p12 = sqrt(norm(CC_12[ampcorr]));
	//p12 = p12*double(N/n);

	// p21
	ampcorr = 0;
	vector< complex<double> > CC_21;
	vector<int> nc_21;
	//cross_correlation(nthreads, ampcorr, signal_2->x, signal_1->fft_filtered, 0, N, CC_21, nc_21);
	cross_correlation(nthreads, ampcorr, signal_2->x, inv_fft_1, 0, N, CC_21, nc_21);
	p21 = sqrt(norm(CC_21[ampcorr]));
	//p21 = p21*double(N/n);

	// compute SNR_min
	double B;
	double SNR_min;
	double ES_N0_lin = pow(10.0, init->ES_N0_t/10.0);
	if ( sin(init->mod_idx) == 1)
	{	
		B = init->sampling_rate;
	}
	else
	{	
		B = 4.0*init->sym_rate;
	}
	printf("ES_N0_lin = %.6f \n", ES_N0_lin);
	//printf("B = %f \n", B);
	
	SNR_reference snr_ref;
	SNR_min = ES_N0_lin*init->sym_rate/2.0/B;
	double min_1, min_2, max_1, max_2;
	if (ichunk == 0)
	{
		min_1 = SNR_min/2.0/2.0;
		min_2 = SNR_min/2.0/2.0;
		max_1 = 32*SNR_min/2.0/2.0;
		max_2 = 32*SNR_min/2.0/2.0;
	}
	else
	{
		min_1 = signal_1->SNR/2.0/2.0;
		min_2 = signal_2->SNR/2.0/2.0;
		max_1 = signal_1->SNR;
		max_2 = signal_2->SNR;
	}
	
	
	
	double snr1, snr2, pn1, pn2;
	if (nbits == 2)
	{
		
		weights_2bit(min_1, max_1, min_2, max_2, ac_1, ac_2, p11, p22, p12, p21, snr1, snr2, pn1, pn2);
		//weights_8bit(SNR_min, ac_1, ac_2, p11, p22, p12, p21, snr1, snr2, pn1, pn2);
	}
	else
	{
		
		min_1 = SNR_min/2.0/2.0;
		min_2 = min_1;
		max_1 = 32*SNR_min/2.0/2.0;
		max_2 = 32*SNR_min/2.0/2.0;
		//weights_2bit(min_1, max_1, min_2, max_2, ac_1, ac_2, p11, p22, p12, p21, snr1, snr2, pn1, pn2);
		weights_8bit(SNR_min, ac_1, ac_2, p11, p22, p12, p21, snr1, snr2, pn1, pn2);
	}


	double filtered_SNR_1 = snr1;
	double filtered_SNR_2 = snr2;
	double filtered_N1 = pn1;
	double filtered_N2 = pn2;
	signal_1->SNR = snr1;	
	signal_1->N = pn1;	
	signal_2->N = pn2;	
	signal_2->SNR = snr2;
		
	SNR_1 = filtered_SNR_1*4.0*Rs/(pow(sin(theta),2))/Fs;
	SNR_2 = filtered_SNR_2*4.0*Rs/(pow(sin(theta),2))/Fs;
	N1 = filtered_N1*Fs/(4.0*Rs);
	N2 = filtered_N2*Fs/(4.0*Rs);

	amp1 = sqrt(ac_1 - pn1);
	amp2 = sqrt(ac_2 - pn2);

	double normW = sqrt( SNR_1/N1 + SNR_2/N2);  
	w1=sqrt(SNR_1/N1)/normW;
 	w2=sqrt(SNR_2/N2)/normW;
	
	double Nc = pow(set->w1_pre,2)*N1 + pow(set->w2_pre,2)*N2;
	double Pc = ac_c - Nc;
	SNR_c = Pc/Nc;

	Gain_1 = SNR_c/SNR_1;
	Gain_2 = SNR_c/SNR_2;
	
		
	printf(" \n ***** into compute SNR ***** \n ");
	printf("SNR_min = %.6e \n", SNR_min);
	printf("C11 = (%.6f, %.6f) 	p11 = 	%.6f \n", real(CC_11[ampcorr]), imag(CC_11[ampcorr]), p11);
	printf("C22 = (%.6f, %.6f) 	p22 = 	%.6f \n", real(CC_22[ampcorr]), imag(CC_22[ampcorr]), p22);
	printf("C12 = (%.6f, %.6f) 	p12 = 	%.6f \n", real(CC_12[ampcorr]), imag(CC_12[ampcorr]), p12);
	printf("C21 = (%.6f, %.6f) 	p21 = 	%.6f \n", real(CC_21[ampcorr]), imag(CC_21[ampcorr]), p21);
	printf("Filtered snr1 = 	%.6e \n", snr1);
	printf("Filtered snr2 = 	%.6e \n", snr2);
	printf("Tot SNR_1 = 		%.6e \n", SNR_1);
	printf("Tot SNR_2 = 		%.6e \n", SNR_2);
	printf("SNR_c = 		%.6e \n", SNR_c);
	printf("Filtered ac_1 = 	%.6f \n", ac_1);
	printf("Filtered ac_2 = 	%.6f \n", ac_2);
	//printf("ac_c = 	%.6f \n", ac_c);
	printf("Filtered pn1 = 		%.6f \n", pn1);
	printf("Filtered pn2 = 		%.6f \n", pn2);
	printf("Tot N_1 = 		%.6f \n", N1);
	printf("Tot N_2 = 		%.6f \n", N2);
	//printf("amp1 = 	%.6f \n", sqrt(ac_1 - pn1));
	//printf("amp2 = 	%.6f \n", sqrt(ac_2 - pn2));
	printf("w_norm = 	%.6e \n", normW);
	printf("w1 = 		%.6e \n", w1);
	printf("w2 = 		%.6e \n", w2);
	printf("G1 = 	%.6f dB \n", 10*log10(Gain_1));
	printf("G2 = 	%.6f dB \n", 10*log10(Gain_2));
	

	return 0;
}
