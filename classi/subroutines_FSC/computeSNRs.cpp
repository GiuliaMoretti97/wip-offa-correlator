//#include "module_FSC.h"
#include "correlator_utils.h"
//da controllare

int Subchunk::computeSNRs()
{	
	
	int nbits = init->sample_size;	//TODO
	int ampcorr;
	double p11, p22, p12, p21;
		
	//autocorrelate samples of the signals corresponding to the subchunk
	autocorrelation(signal_c->samples, start, end, ac);

	// TODO : quantize again samples rotated (symmetric input, symmetric output)
	complex<double> sigma_2;
	standard_deviation(signal_2->samples_rotated, start, end, sigma_2);
	//printf("Sigma used for seond quantization assuming zero mean [%f, %f]\n", real(sigma_2), imag(sigma_2));
	if (nbits == 2) {
		repeat_quantize(start, end, signal_2->samples_rotated, sigma_2, nbits, signal_2->samples_rot_requantized);
	}
	
	// p11
	ampcorr = 0;
	vector< complex<double> > CC_11;
	vector<int> nc_11;
	correlate_sign_vs_sigal(nthreads, ampcorr, signal_1->samples, signal_1->samples, start, end, CC_11, nc_11);
	p11 = sqrt(norm(CC_11[ampcorr]));


	// p22
	ampcorr = 0;
	vector< complex<double> > CC_22;
	vector<int> nc_22;
	if (nbits == 2) {
		correlate_sign_vs_sigal(nthreads, ampcorr, signal_2->samples_rotated, signal_2->samples_rot_requantized, start, end, CC_22, nc_22);
	}
	else {
		correlate_sign_vs_sigal(nthreads, ampcorr, signal_2->samples_rotated, signal_2->samples_rotated, start, end, CC_22, nc_22);
	}
	p22 = sqrt(norm(CC_22[ampcorr]));
	

	// p12
	ampcorr = 0;
	vector< complex<double> > CC_12;
	vector<int> nc_12;
	if (nbits == 2) {
		correlate_sign_vs_sigal(nthreads, ampcorr, signal_1->samples, signal_2->samples_rot_requantized, start, end, CC_12, nc_12);
	}
	else {
		correlate_sign_vs_sigal(nthreads, ampcorr, signal_1->samples, signal_2->samples_rotated, start, end, CC_12, nc_12);
	}
	p12 = sqrt(norm(CC_12[ampcorr]));


	// p21
	ampcorr = 0;
	vector< complex<double> > CC_21;
	vector<int> nc_21;
	if (nbits == 2) {
		correlate_sign_vs_sigal(nthreads, ampcorr, signal_2->samples_rot_requantized, signal_1->samples, start, end, CC_21, nc_21);
	}
	else {
		correlate_sign_vs_sigal(nthreads, ampcorr, signal_2->samples_rotated, signal_1->samples, start, end, CC_21, nc_21);
	}

	p21 = sqrt(norm(CC_21[ampcorr]));
		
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
	//printf("ES_N0_lin = %.6f \n", ES_N0_lin);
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
		
		weights_2bit(min_1, max_1, min_2, max_2, ac_1, ac_2_rot, p11, p22, p12, p21, snr1, snr2, pn1, pn2);
		//weights_8bit(SNR_min, ac_1, ac_2_rot, p11, p22, p12, p21, snr1, snr2, pn1, pn2);
	}
	else
	{
		weights_8bit(SNR_min, ac_1, ac_2_rot, p11, p22, p12, p21, snr1, snr2, pn1, pn2);
	}


	SNR_1 = snr1;
	SNR_2 = snr2;
	N1 = pn1;
	N2 = pn2;
	amp1 = sqrt(ac_1 - pn1);
	amp2 = sqrt(ac_2_rot - pn2);

	// weights update
	double normW = sqrt(SNR_1/N1) + sqrt(SNR_2/N2); 
	//double normW = sqrt( SNR_1/N1 + SNR_2/N2 ) ; 
	w1=sqrt(SNR_1/N1)/normW;
 	w2=sqrt(SNR_2/N2)/normW;
	
	//double Nc = pow(set->w1_pre,2)*N1 + pow(set->w2_pre,2)*N2;
	Nc = pow(set->w1_pre,2)*N1 + pow(set->w2_pre,2)*N2;
	double Pc = ac - Nc;
	//Pc = ac_c - Nc;
	SNR_c = Pc/Nc;

	Gain_1 = SNR_c/SNR_1;
	Gain_2 = SNR_c/SNR_2;
	
	/*	
	printf(" \n ***** into compute SNR ***** \n ");
	printf("SNR_min = %.6e \n", SNR_min);
	printf("p11 = 	%.6f \n", p11);
	printf("p22 = 	%.6f \n", p22);
	printf("p12 = 	%.6f \n", p12);
	printf("p21 = 	%.6f \n", p21);
	printf("snr1 = 	%.6e \n", snr1);
	printf("snr2 = 	%.6e \n", snr2);
	printf("SNR_c = %.6e \n", SNR_c);
	printf("ac_1 = 	%.6f \n", ac_1);
	printf("ac_2_rot = 	%.6f \n", ac_2_rot);
	printf("ac_c = 	%.6f \n", ac_c);
	printf("pn1 = 	%.6f \n", pn1);
	printf("pn2 = 	%.6f \n", pn2);
	printf("amp1 = 	%.6f \n", sqrt(ac_1 - pn1));
	printf("amp2 = 	%.6f \n", sqrt(ac_2_rot - pn2));
	printf("w1 = 	%.6e \n", w1);
	printf("w2 = 	%.6e \n", w2);
	printf("G1 = 	%.6f dB \n", 10*log10(Gain_1));
	printf("G2 = 	%.6f dB \n", 10*log10(Gain_2));
	*/

	return 0;
}
