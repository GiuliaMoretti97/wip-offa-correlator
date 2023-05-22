#include "CorrTime.h"

// ---------------------------------------------------------------------------------------------------------------------
// findTcorr
// INPUT
// 	double t	[s] correlation time computed 
// OUTPUT 
// 	double T 	[s] correlation time multiple or submultiple of 1sec

double findTcorr(double t)
{
	double T;
	double n = 1/t;
	
	// more than 1sec
	if (n < 1)
	{
		// entire number of seconds
		if ( t-floor(t) == 0)	
		{
			T = t;
		}
		else
		{
			T = floor(t) + 1;
		}
	}
	//less than 1sec
	else
	{
		T = 1/(floor(n));
	}

	return T;
}

// -----------------------------------------------------------------------------------------------------------------------
// SNRcorr_compute
// INPUT:
// 	double SN0_1		[dBHz]
// 	double SN0_2		[dBHz]
// 	double theta		[rad]
// 	double Rs		[sps]
// 	double B		[Hz]
// 	double T		[s]
// OUTPUT:
// 	SNRcorr 		[dB]

double SNRcorr_compute(double SN0_1, double SN0_2, double theta, double Rs, double B, double T)
{
	double snr;
	double sn0_1 = pow(10, SN0_1/10.0);
	double sn0_2 = pow(10, SN0_2/10.0);
	
	double pd1 = sn0_1*sin(theta)*sin(theta);
	double pd2 = sn0_2*sin(theta)*sin(theta);
	
	
	snr = pd1*pd2*2*T/B;

	return 10*log10(snr); //dB
}
	
// ------------------------------------------------------------------------------------------------------------------------
// CorrTime_compute
// INPUT:
// 	double EsN0	of the combined signal [dB]
// 	double Rs	symbol rate [sps]
// 	double theta	modulation index [rad]
// 	double B	pass band (fs for GMSK, 4Rs for PCM/PSK)[Hz]
// OUTPUT:
// 	double &T	correlation time [sec]
// 	double &Loss	[dB]

int CorrTime_compute(double EsN0, double Rs, double theta, double B, double &T, double &Loss)
{
	double preT;
	// B set for PCM/PSK
	if (sin(theta) != 1)
	{
		B = 4.0*Rs;
	}

	// setup var
	double M = 0.05;
	double SNRcorr = 11.0;
	
	double SN0;
	SN0 = EsN0 + 10*log10(Rs) - 20*log10(sin(theta));

	
	double SN0_lin;
	SN0_lin = pow(10, SN0/10.0);
	SN0_lin = SN0_lin/2.0; 		//1and2
	
	double pd;
	pd = SN0_lin*sin(theta)*sin(theta);
	
	double t;
	double SNRcorr_lin;
	SNRcorr_lin = pow(10, (SNRcorr/10.0));
	
	t = B*SNRcorr_lin/(2*pd*pd);
	
	//printf("t = %.12f s \n", t);
	preT = max(M,t);
	T = findTcorr(preT);

	// Loss
	SNRcorr_lin = pow(pd,2)*2.0*T/B;
	
	Loss = (2.0 + 2.0*exp(-1/(2.0*SNRcorr_lin)))/4.0;
	Loss = 10*log10(Loss);
	
	printf("CorrTime compute: \n");
	printf("Rs = %.6f , B = %.6f \n", Rs, B);
	printf("S/N0 (i) Lin = %.6f , PD = %.6f \n", SN0_lin, pd);
	printf("t pre adjustment = %.6f \n", t);

	return 0;
}
// --------------------------------------------------------------------------------------------------------------------------------------

