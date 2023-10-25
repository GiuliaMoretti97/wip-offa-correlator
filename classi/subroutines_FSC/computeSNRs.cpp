//#include "module_FSC.h"
#include "correlator_utils.h"
//da controllare

int Subchunk::computeSNRs()
{	
	
	int nbits = init->sample_size;	//TODO
	int ampcorr;
	double p11, p22, p12, p21;
	
	// create 1bit signal
	for (int ind=start; ind<end; ind++)
	{
		signal_1->x[ind] = complex<float> ( sign(real(signal_1->samples[ind])), sign(imag(signal_1->samples[ind])) );
		signal_2->x[ind] = complex<float> ( sign(real(signal_2->samples_rotated[ind])), sign(imag(signal_2->samples_rotated[ind])) );
	}
	
	//autocorrelate samples of the signals corresponding to the subchunk
	//from start to end
	autocorrelation(signal_1->samples, start, end, ac_1);
	autocorrelation(signal_2->samples_rotated, start, end, ac_2_rot);
	autocorrelation(signal_c->samples, start, end, ac);
	
	// p11
	ampcorr = 0;
	vector< complex<double> > CC_11;
	vector<int> nc_11;
	cross_correlation(nthreads, ampcorr, signal_1->x, signal_1->samples, start, end, CC_11, nc_11);
	p11 = sqrt(norm(CC_11[ampcorr]));


	// p22
	ampcorr = 0;
	vector< complex<double> > CC_22;
	vector<int> nc_22;
	cross_correlation(nthreads, ampcorr, signal_2->x, signal_2->samples_rotated, start, end, CC_22, nc_22);
	p22 = sqrt(norm(CC_22[ampcorr]));
	

	// p12
	ampcorr = 0;
	vector< complex<double> > CC_12;
	vector<int> nc_12;
	cross_correlation(nthreads, ampcorr, signal_1->x, signal_2->samples_rotated, start, end, CC_12, nc_12);
	p12 = sqrt(norm(CC_12[ampcorr]));


	// p21
	ampcorr = 0;
	vector< complex<double> > CC_21;
	vector<int> nc_21;
	cross_correlation(nthreads, ampcorr, signal_2->x, signal_1->samples, start, end, CC_21, nc_21);
	p21 = sqrt(norm(CC_21[ampcorr]));
	

	//printf("%.6f\t%.6f\t%.6f\t%.6f\t\n", p11, p22, p12, p21);
	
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
		
		weights_2bit(min_1, max_1, min_2, max_2, ac_1, ac_2, p11, p22, p12, p21, snr1, snr2, pn1, pn2);
		//weights_8bit(SNR_min, ac_1, ac_2, p11, p22, p12, p21, snr1, snr2, pn1, pn2);
	}
	else
	{
		weights_8bit(SNR_min, ac_1, ac_2, p11, p22, p12, p21, snr1, snr2, pn1, pn2);
	}


	SNR_1 = snr1;
	SNR_2 = snr2;
	N1 = pn1;
	N2 = pn2;
	amp1 = sqrt(ac_1 - pn1);
	amp2 = sqrt(ac_2 - pn2);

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
	printf("ac_2 = 	%.6f \n", ac_2);
	printf("ac_c = 	%.6f \n", ac_c);
	printf("pn1 = 	%.6f \n", pn1);
	printf("pn2 = 	%.6f \n", pn2);
	printf("amp1 = 	%.6f \n", sqrt(ac_1 - pn1));
	printf("amp2 = 	%.6f \n", sqrt(ac_2 - pn2));
	printf("w1 = 	%.6e \n", w1);
	printf("w2 = 	%.6e \n", w2);
	printf("G1 = 	%.6f dB \n", 10*log10(Gain_1));
	printf("G2 = 	%.6f dB \n", 10*log10(Gain_2));
	*/

	return 0;
}
