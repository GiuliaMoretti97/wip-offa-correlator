//#include "module_FSC.h"
#include "correlator_utils.h"
//da controllare

int Subchunk::computeSNRs()
{	
	
	int nbits = init->sample_size_out;
	int ampcorr;
	double p11, p22, p12, p21;

	//autocorrelate samples of the signals corresponding to the subchunk
	//from start to end
	double ac_1, ac_2, ac_c;
	autocorrelation(signal_1->samples, start, end, ac_1);
	autocorrelation(signal_2->samples_rotated, start, end, ac_2);
	autocorrelation(signal_c->samples, start, end, ac_c);
	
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
	
	
	double snr1, snr2, pn1, pn2;
	if (nbits == 2)
	{
		weights_2bit(ac_1, ac_2, p11, p22, p12, p21, snr1, snr2, pn1, pn2);
	}
	else
	{
		weights_8bit(ac_1, ac_2, p11, p22, p12, p21, snr1, snr2, pn1, pn2);
	}


	SNR_1 = snr1;
	SNR_2 = snr2;
	N1 = pn1;
	N2 = pn2;
	amp1 = sqrt(ac_1 - pn1);
	amp2 = sqrt(ac_2 - pn2);

	double Nc = pow(set->w1_pre,2)*N1 + pow(set->w2_pre,2)*N2;
	double Pc = ac_c - Nc;
	SNR_c = Pc/Nc;

	Gain_1 = SNR_c/SNR_1;
	Gain_2 = SNR_c/SNR_2;

	printf(" \n ***** into compute SNR ***** \n ");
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
	printf("w1 = 	%.6e \n", sqrt(snr1/pn1)/sqrt(snr1/pn1+snr2/pn2));
	printf("w2 = 	%.6e \n", sqrt(snr2/pn2)/sqrt(snr1/pn1+snr2/pn2));
	printf("G1 = 	%.6f dB \n", 10*log10(Gain_1));
	printf("G2 = 	%.6f dB \n", 10*log10(Gain_2));
	

	return 0;
}
