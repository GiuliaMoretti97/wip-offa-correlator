#include "correlator_utils.h"
// Function Pesi 2bit 
// INPUT:
// 	double min_1	SNR/2 min of s1
// 	double max_1	SNR/2 max of s1
// 	double min_2	SNR/2 min of s1
// 	double max_2	SNR/2 max of s2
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

int weights_2bit(double min_1, double max_1, double min_2, double max_2, double ac1, double ac2, double p11, double p22, double p12, double p21, double &SNR_1, double &SNR_2, double &Pn_1, double &Pn_2)
{
		
	// x is SNR/2
	
	double xmin_i = min_1;
	double xmax_i = max_1;
	double xstep_i = xmin_i/10.0;	
	int nlength_i = int((xmax_i-xmin_i)/xstep_i);	
	double xmin_k = min_2;
	double xmax_k = max_2;
	double xstep_k = xmin_k/10.0;
	int nlength_k = int((xmax_k-xmin_k)/xstep_k);
	double xmin_pn = 0.60;
	double xmax_pn = 1.40;
	double xstep_pn = 0.05;
	int nlength_pn = int((xmax_pn-xmin_pn)/xstep_pn);
	
	int i_min, k_min, pni_min, pnk_min; 
	double rmin = 100;
	double pn_i, pn_k;
	int i, k, l, ll;
	double r1, r2, r3, r4;
	double rmintemp;
	double xspan_i = 0;
	double pn_ref_i = 0;
	double xspan_k = 0;
	double pn_ref_k = 0;

	for (i=0; i<nlength_i; i++)
	{
		
		xspan_i = xmin_i + double(i)*xstep_i;
		pn_ref_i = ac1/(1.0 + 2.0*xspan_i);

		for (k=0; k<nlength_k; k++)
		{
			xspan_k = xmin_k + double(k)*xstep_k;
			pn_ref_k = ac2/(1.0 + 2.0*xspan_k);
			
			for (l=0; l<nlength_pn; l++)
			{
				pn_i = (xmin_pn*pn_ref_i)+double(l)*(xstep_pn*pn_ref_i);
				
				for (ll=0; ll<nlength_pn; ll++)
				{
					pn_k = (xmin_pn*pn_ref_k)+double(ll)*(xstep_pn*pn_ref_k);

					r1 = 0.0;
					r2 = 0.0;
					r3 = 0.0;
					r4 = 0.0;

					r1 = rho_ii(pn_i, xspan_i) - p11;			//rho_11
					r2 = rho_ii(pn_k, xspan_k) - p22;			//rho_22
					r3 = rho_ij(pn_k, xspan_i, xspan_k) - p12; 	//rho_12
					r4 = rho_ij(pn_i, xspan_k, xspan_i) - p21;	//rho_21

					//SOS
					rmintemp = (r1*r1) + (r2*r2) + (r3*r3) + (r4*r4);

					//min search
					if (rmintemp < rmin)
					{
						rmin = rmintemp;
						i_min = i;
						k_min = k;
						pni_min = l;
						pnk_min = ll;
					}

				}
			}
		}
	}
	
		
	// find SNR 
	SNR_1 = 2.0*(xmin_i + double(i_min)*xstep_i);
	SNR_2 = 2.0*(xmin_k + double(k_min)*xstep_k);
		
	// find PN
	double pn_ref_i_min = ac1/(1.0 + SNR_1);
	double pn_ref_k_min = ac2/(1.0 + SNR_2);
	Pn_1 = (xmin_pn*pn_ref_i_min)+double(pni_min)*(xstep_pn*pn_ref_i_min);
	Pn_2 = (xmin_pn*pn_ref_k_min)+double(pnk_min)*(xstep_pn*pn_ref_k_min);
	

	return 0;
}
