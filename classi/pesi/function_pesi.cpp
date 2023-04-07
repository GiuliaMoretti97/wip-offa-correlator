#include "pesi_utils.h"

// Function Pesi

int function_pesi(double ac1, double ac2, double p11, double p22, double p12, double p21, double &SNR_1, double &SNR_2, double &Pn_1, double &Pn_2)
{
	
	omp_set_num_threads(8);
	
	double xmin_i = 0.0;
	double xmax_i = 5.0;
	double xstep_i = 0.02;
	int nlength_i = int((xmax_i-xmin_i)/xstep_i);
	vector<double> xspan_i;
	xspan_i.resize(nlength_i);
	vector<double> pn_ref_i;
	pn_ref_i.resize(nlength_i);
	#pragma opm parallel for
	for (int i=0; i<nlength_i; i++)
	{
		xspan_i[i] = xmin_i + double(i)*xstep_i;
		pn_ref_i[i] = ac1/(1.0 + 2.0*xspan_i[i]);
	}
	
	double xmin_k = 0.0;
	double xmax_k = 5.0;
	double xstep_k = 0.02;
	int nlength_k = int((xmax_k-xmin_k)/xstep_k);
	vector<double> xspan_k;
	xspan_k.resize(nlength_k);
	vector<double> pn_ref_k;
	pn_ref_k.resize(nlength_k);


	#pragma opm parallel for
	for (int k=0; k<nlength_k; k++)
	{
		xspan_k[k] = xmin_k + double(k)*xstep_k;
		pn_ref_k[k] = ac2/(1.0 + 2.0*xspan_k[k]);
	}

	double xmin_pn = 0.90;
	double xmax_pn = 1.10;
	double xstep_pn = 0.1;
	int nlength_pn = int((xmax_pn-xmin_pn)/xstep_pn);
	
	int i_min, k_min, pni_min, pnk_min; 
	
	#pragma opm parallel
	{
	
	double rmin = 1.30;
	double pn_i, pn_k;
	int i, k, l, ll;
	double r1, r2, r3, r4;
	double rmintemp;

	double xmin_pn = 0.90;
	double xmax_pn = 1.10;
	double xstep_pn = 0.1;
	int nlength_pn = int((xmax_pn-xmin_pn)/xstep_pn);
	
	//printf(" ... Ricerca iniziata ...\n");
	
	#pragma opm parallel for
	for (i=0; i<nlength_i; i++)
	{

		#pragma opm parallel for nowait
		for (k=0; k<nlength_k; k++)
		{
			
			#pragma opm parallel for nowait
			for (l=0; l<nlength_pn; l++)
			{
				pn_i = (xmin_pn*pn_ref_i[i])+double(l)*(xstep_pn*pn_ref_i[i]);
				
				#pragma opm parallel for nowait
				for (ll=0; ll<nlength_pn; ll++)
				{
					pn_k = (xmin_pn*pn_ref_k[k])+double(ll)*(xstep_pn*pn_ref_k[k]);

					r1 = 0.0;
					r2 = 0.0;
					r3 = 0.0;
					r4 = 0.0;

					r1 = rho_ii(pn_i, xspan_i[i]) - p11;			//rho_11
					r2 = rho_ii(pn_k, xspan_k[k]) - p22;			//rho_22
					r3 = rho_ij(pn_k, xspan_i[i], xspan_k[k]) - p12; 	//rho_12
					r4 = rho_ij(pn_i, xspan_k[k], xspan_i[i]) - p21;	//rho_21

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
	SNR_1 = 2.0*(xspan_i[i_min]);
	SNR_2 = 2.0*(xspan_k[k_min]);
		
	// find PN
	Pn_1 = (xmin_pn*pn_ref_i[i_min])+double(pni_min)*(xstep_pn*pn_ref_i[i_min]);
	Pn_2 = (xmin_pn*pn_ref_k[k_min])+double(pnk_min)*(xstep_pn*pn_ref_k[k_min]);
		
	return 0;
}
