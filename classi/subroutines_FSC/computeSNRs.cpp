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
	

	////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
	/*	
	double Fs = signal_1->Fsampling;  //Hz
	double SN0_1 = pow(10, (signal_1->SN0)/10); //Hz

	double P1, P2, Pcomb;	
	
	// *****
	//double N01= pow(10, -65.71853736/10); 
	//N1= (double) N01*Fs;

	//SNR_1
	SNR_1 = SN0_1/Fs;
         
       	//SNR_2	
	double aux=SNR_1/(1+SNR_1);
        SNR_2 = (pow(maxcorr,2))/(aux-(pow(maxcorr,2)));
              
	// assume to have an estimate of snr_1 and snr_2 from the gird
	N1 = ac_1/(1 + SNR_1);
	N2 = ac_2/(1 + SNR_2);
	P1 = SNR_1*N1;
	P2 = SNR_2*N2;
	amp1 = sqrt(P1);
	amp2 = sqrt(P2);

	//SNR_comb
	double Ncomb = (pow(w1,2))*N1 + (pow(w2,2))*N2;
        Pcomb = ac_c - Ncomb;
        SNR_c = Pcomb/Ncomb;
	
	
			
	//printf("\n *********** info computeSNRs ********** \n");
	//printf("w1 = %f, w2 = %f \n", w1, w2);
	//printf("max_corr = %f \n", maxcorr);
	printf("SNR1 = %.6f , SNR2 = %.6f, SNR_comb = %.6f \n", (SNR_1), (SNR_2), (SNR_c));
	//printf("SNR1 = %f dB, SNR2 = %f dB, SNR_comb = %f dB\n", 10*log10(SNR_1), 10*log10(SNR_2), 10*log10(SNR_c));
	//printf("amp1 = %f, amp2 = %f \n", amp1, amp2);
	//printf("ac_1 = %f, ac_2 = %f, ac_comb = %f \n", ac_1, ac_2, ac_c);
	*/

	return 0;
}
