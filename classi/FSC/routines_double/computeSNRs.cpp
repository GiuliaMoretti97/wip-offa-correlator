//#include "module_FSC.h"
#include "correlator_utils.h"
//da controllare

int Subchunk::computeSNRs()
{	
	double Fs = signal_1->Fsampling;  //Hz
	double SN0_1 = pow(10, (signal_1->SN0)/10); //Hz

	double P1, P2, Pcomb;	
	
	// *****
	//double N01= pow(10, -65.71853736/10); 
	//N1= (double) N01*Fs;

	//autocorrelate samples of the signals corresponding to the subchunk
	//from start to end
	double ac_1, ac_2, ac_c;
	signal_1->autocorrelate(start, end, ac_1);
	signal_2->autocorrelate(start, end, ac_2);
	signal_c->autocorrelate(start, end, ac_c);

	//SNR_1
	SNR_1 = SN0_1/Fs;
	N1 = ac_1/(1+SNR_1);
	P1 = ac_1- N1;
	amp1 = sqrt(P1);
        
	//SNR_1 *****        
	//P1 = ac_1- N1;
        //amp1=sqrt(P1);
        //SNR_1=P1/N1;
               
       	//SNR_2	
	double aux=SNR_1/(1+SNR_1);
        SNR_2 = (pow(maxcorr,2))/(aux-(pow(maxcorr,2)));
        N2=ac_2/(1+SNR_2);
        P2=SNR_2*N2;
        amp2=sqrt(P2);
               
	//SNR_comb
	double Ncomb = (pow(w1,2))*N1 + (pow(w2,2))*N2;
        Pcomb = ac_c - Ncomb;
        SNR_c = Pcomb/Ncomb;
	
	/*		
	printf("\n *********** info computeSNRs ********** \n");
	printf("w1 = %f, w2 = %f \n", w1, w2);
	printf("max_corr = %f \n", maxcorr);
	printf("SNR1 = %f, SNR2 = %f, SNR_comb = %f \n", 10*log10(SNR_1), 10*log10(SNR_2), 10*log10(SNR_c));
	printf("amp1 = %f, amp2 = %f \n", amp1, amp2);
	printf("ac_1 = %f, ac_2 = %f, ac_comb = %f \n", ac_1, ac_2, ac_c);
	*/

	return 0;
}
