#include "pesi_utils.h"

// Function Pesi

int weights_2bit(double ac1, double ac2, double p11, double p22, double p12, double p21, double &SNR_1, double &SNR_2, double &Pn_1, double &Pn_2)
{
	
	omp_set_num_threads(1);
	
	double xmin_i = 0.0;
	double xmax_i = 0.1;
	double xstep_i = 0.0001/2.0;
	int nlength_i = int((xmax_i-xmin_i)/xstep_i);
	double pn_ref_i;
		
	double xmin_k = 0.0;
	double xmax_k = 0.1;
	double xstep_k = 0.0001/2.0;
	int nlength_k = int((xmax_k-xmin_k)/xstep_k);
	double pn_ref_k;
	
	double xmin_pn = 0.60;
	double xmax_pn = 1.40;
	double xstep_pn = 0.1;
	int nlength_pn = int((xmax_pn-xmin_pn)/xstep_pn);
	
	int i_min, k_min, pni_min, pnk_min; 
	
	#pragma opm parallel
	{

		double Lac1 = ac1;	
		double xmin_i = 0.0;
		double xmax_i = 0.1;
		double xstep_i = 0.0001/2.0;
		double xspan_i;
		double pn_ref_i;
		int nlength_i = int((xmax_i-xmin_i)/xstep_i);

		double Lac2 = ac2;
		double xmin_k = 0.0;
		double xmax_k = 0.1;
		double xstep_k = 0.0001/2.0;
		double xspan_k;
		double pn_ref_k;
		int nlength_k = int((xmax_k-xmin_k)/xstep_k);
	
		double rmin = 1.30;
		double pn_i, pn_k;
		int i, k, l, ll;
		double r1, r2, r3, r4;
		double rmintemp;

		double xmin_pn = 0.80;
		double xmax_pn = 1.20;
		double xstep_pn = 0.1;
		int nlength_pn = int((xmax_pn-xmin_pn)/xstep_pn);
	
		//printf(" ... Ricerca iniziata ...\n");
	
		#pragma opm for 
		for (i=0; i<nlength_i; i++)
		{
			xspan_i = xmin_i + double(i)*xstep_i;
			pn_ref_i = Lac1/(1.0 + 2.0*xspan_i);

			#pragma opm for nowait
			for (k=0; k<nlength_k; k++)
			{

				xspan_k = xmin_k + double(k)*xstep_k;
				pn_ref_k = Lac2/(1.0 + 2.0*xspan_k);
			
				#pragma opm for nowait
				for (l=0; l<nlength_pn; l++)
				{
					pn_i = (xmin_pn*pn_ref_i)+double(l)*(xstep_pn*pn_ref_i);
				
					#pragma opm for nowait
					for (ll=0; ll<nlength_pn; ll++)
					{
						pn_k = (xmin_pn*pn_ref_k)+double(ll)*(xstep_pn*pn_ref_k);

						r1 = 0.0;
						r2 = 0.0;
						r3 = 0.0;
						r4 = 0.0;

						r1 = rho_ii(pn_i, xspan_i) - p11;			//rho_11
						r2 = rho_ii(pn_k, xspan_k) - p22;			//rho_22
						r3 = rho_ij(pn_k, xspan_i, xspan_k) - p12; 		//rho_12
						r4 = rho_ij(pn_i, xspan_k, xspan_i) - p21;		//rho_21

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
	
	}
		
	// find SNR 
	SNR_1 = 2.0*(xmin_i + double(i_min)*xstep_i);
	SNR_2 = 2.0*(xmin_k + double(k_min)*xstep_k);
		
	// find PN
	pn_ref_i = ac1/(1.0 + SNR_1);
	pn_ref_k = ac2/(1.0 + SNR_2);
	Pn_1 = (xmin_pn*pn_ref_i)+double(pni_min)*(xstep_pn*pn_ref_i);
	Pn_2 = (xmin_pn*pn_ref_k)+double(pnk_min)*(xstep_pn*pn_ref_k);
		
	return 0;
}
