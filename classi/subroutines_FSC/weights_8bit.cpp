#include "correlator_utils.h"
// Function Pesi 8bit 
// INPUT:
// 	double SNR_min	linear minimum SNR
// 	double ac1	autocorrelation of s1
// 	double ac2	autocorrelation of s2 aligned
// 	double p11	corr(sign(s1), s1)
// 	double p22	corr(sign(s2), s2)
// 	double p12	corr(sign(s1), s2)	
// 	double p21	corr(sign(s2), s1)
// OUTPUT:
// 	double &SNR_1	estimated snr_1 linear
// 	double &SNR_2   estimated snr_2 linear
// 	double &Pn_1	estimated pn1
// 	double &Pn_2	estimated pn1

int weights_8bit(double SNR_min, double ac1, double ac2, double p11, double p22, double p12, double p21, double &SNR_1, double &SNR_2, double &Pn_1, double &Pn_2)
{

	//omp_set_num_threads(1); not working with parallelization
		
	double xmin_i = SNR_min/2.0;
	double xmax_i = 32.0*SNR_min/2.0;
	double xstep_i = SNR_min/10.0/2.0;
	
	double xmin_k = xmin_i;
	double xmax_k = xmax_i;
	double xstep_k = xstep_i;
		
	double rmintemp;
	
	int nlength_i = ((xmax_i-xmin_i)/xstep_i);
	int nlength_k = int((xmax_k-xmin_k)/xstep_k);
	
	double rmin = 100;
	int i_min, k_min, pni_min, pnk_min; 
		
	int i, k;
	double r1, r2;
	
	double xspan_i;
	double xspan_k;


		//#pragma omp parallel for
		for (i=0; i<nlength_i; i++)
		{	
			
			xspan_i = xmin_i + double(i)*xstep_i; 
		
			for (k=0; k<nlength_k; k++)
			{
			
				xspan_k = xmin_k + double(k)*xstep_k;
			
				r1 = Ratio(xspan_i, xspan_k) - (p12/p22);
				r2 = Ratio(xspan_k, xspan_i) - (p21/p11);
			

				//SOS
				rmintemp = (r1*r1) + (r2*r2);

				//min search
				if (rmintemp < rmin)
				{
					rmin = rmintemp;
					i_min = i;
					k_min = k;
				}
			}
		}

			
	// find SNR 
	SNR_1 = 2.0*(xmin_i + double(i_min)*xstep_i);
	SNR_2 = 2.0*(xmin_k + double(k_min)*xstep_k);
		
	// find PN
	Pn_1 = ac1/(1+SNR_1);
	Pn_2 = ac2/(1+SNR_2);

	//printf("........................................................................................................... \n");

	return 0;
}
