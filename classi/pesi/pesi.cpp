#include "pesi_utils.h"

// Function Pesi

int pesi(double ac1, double ac2, double p11, double p22, double p12, double p21, double &SNR_1, double &SNR_2, double &Pn_1, double &Pn_2)
{

	omp_set_num_threads(1);
	
	double xmin_i = 0.0;
	double xmax_i = 4.0;
	double xstep_i = 0.02;
	int nlength_i = ((xmax_i-xmin_i)/xstep_i);
	
	double xmin_k = 0.0;
	double xmax_k = 4.0;
	double xstep_k = 0.02;
	int nlength_k = int((xmax_k-xmin_k)/xstep_k);
	
	double rmin = 100;
	int i_min, k_min, pni_min, pnk_min; 
		
	int i, k;
	double r1, r2;
	double rmintemp;
	
	double xspan_i;
	double xspan_k;

	//printf(" ... Ricerca iniziata ...\n");
	#pragma omp parallel for
	for (i=0; i<nlength_i; i++)
	{	
		xspan_i = xmin_i + double(i)*xstep_i; 
		
		for (k=0; k<nlength_k; k++)
		{
			
			xspan_k = xmin_k + double(k)*xstep_k;
			
			r1 = Ratio(xspan_i, xspan_k) - (p12/p22);
			r2 = Ratio(xspan_k, xspan_i) - (p21/p11);
			

			//SOS
			rmintemp = (r1*r1) + (r2*r2) ;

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
	SNR_2 = 2.0*(xmin_i + double(k_min)*xstep_i);
		
	// find PN
	//Pn_1 = (xmin_pn*pn_min_i)+double(pni_min)*(xstep_pn*pn_min_i);
	//Pn_2 = (xmin_pn*pn_min_k)+double(pnk_min)*(xstep_pn*pn_min_k);
	Pn_1 = 0;
	Pn_2 = 0;

	return 0;
}
