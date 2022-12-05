#include "module_FSC.h"

int Subchunk::computeSNRs()
{	
	double fs = signal_1.Fsampling; 
	double N01 = signal_1.N0;
	double ac1, ac2, ac_comb;
	//definire bene s1, s2, s_comb (sono reference ai samples del segnale)
	Signal::autocorrelate(s1, ac1);
	Signal::autocorrelate(s2, ac2);
	Signal::autocorrelate(s_comb, ac_comb);

		//calcolo dei pesi
                N1= (double) N01*fs;
                double P1 = ac1- N1;
                amp1=sqrt(P1);
                SNR1=P1/N1;
                double aux=SNR1/(1+SNR1);
                SNR2 = (pow(maxcorr,2))/(aux-(pow(maxcorr,2)));
                N2=ac2/(1+SNR2);
                double P2=SNR2*N2;
                amp2=sqrt(P2);
                double Ncomb = (pow(w1,2))*N1 + (pow(w2,2))*N2;
                double Pcomb = ac_comb - Ncomb;
                SNR_comb = Pcomb/Ncomb;

		//gain
                //double Gain1 = SNR_comb/SNR1;
                //double Gain2 = SNR_comb/SNR2;

	return 0;
}
