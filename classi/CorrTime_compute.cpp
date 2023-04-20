#include <iostream>
#include <cmath>
#include <fstream>
#include <string>
#include <cstring>
#include <sstream>
#include <vector>
#include <complex>
#include <algorithm>
#include <ctime>
#include <omp.h>
#include <chrono>
#include <stdlib.h>
using namespace std;

const double pi = 3.141592653589793;    //pi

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
	
	if (sin(theta) == 1)
	{
		snr = sn0_1*sn0_2*2.0*T/B;
	}
	else
	{
		snr = sn0_1*sn0_2*sin(theta)*sin(theta)*2.0*T/(4.0*Rs);
	}

	return 10*log10(snr); //dB
}
	
// ------------------------------------------------------------------------------------------------------------------------
// CorrTime_compute
// INPUT:
// 	double EsN0	[dB]
// 	double Rs	symbol rate [sps]
// 	double theta	modulation index [rad]
// 	double B	pass band [Hz]
// OUTPUT:
// 	double &T	correlation time [sec]
// 	double &Loss	[dB]

int CorrTime_compute(double EsN0, double Rs, double theta, double B, double &T, double &Loss)
{
	// setup var
	double M = 0.05;
	double SNRcorr = 11.0;

	double EsN0_lin;
	EsN0_lin = pow(10, (EsN0/10.0));
	EsN0_lin = EsN0_lin/2.0;
	
	double SN0_lin;
	SN0_lin = EsN0_lin*Rs;

	double SNRcorr_lin;
	SNRcorr_lin = pow(10, (SNRcorr/10.0));

	double t;

	if (sin(theta) == 1)
	{
		//GMSK

		t = (SNRcorr_lin*B)/2.0/((SN0_lin)*(SN0_lin));
		
		//Loss = (2.0 + 2.0*exp(-1/(2.0*SNRcorr_lin)))/4.0;
		//Loss = 10*log10(Loss);

	}
	else
	{
		//PCM/PSK

		t = (SNRcorr_lin*4.0*Rs)/2/(pow(SN0_lin*sin(theta),2));
		B = 4.0*Rs;

		//Loss = (2.0 + 2.0*exp(-1/(4.0*SNRcorr_lin)))/4.0;
		//Loss = 10*log10(Loss);
	}
	
	printf("t = %.12f s ", t);
	T = max(M,t);

	// Loss
	SNRcorr_lin = pow(SN0_lin*sin(theta),2)*2.0*T/B;
	
	Loss = (2.0 + 2.0*exp(-1/(2.0*SNRcorr_lin)))/4.0;
	Loss = 10*log10(Loss);

	return 0;
}
// --------------------------------------------------------------------------------------------------------------------------------------

int main()
{
	double sn0 = 19.4;	//dBHz	
	double rs = 64;		//sps
	double theta = 0.4305;	//rad
	double b = 4.0*rs;	//Hz

	double esn0;
	esn0 = sn0 - 10*log10(rs) + 10*log10(2.0);
	printf(" DATA: \n");

	
	double T;
	double loss;
	CorrTime_compute(esn0, rs, theta, b, T, loss);
	printf(" T = %.12f s \n", T);
	printf(" Loss = %.12f dB \n", loss);
	
	double SNRCORR;
	SNRCORR = SNRcorr_compute(sn0, sn0, theta, rs, b, 1);
	printf("SNR CORR = %.12f dB \n", SNRCORR);

	return 0;
}
