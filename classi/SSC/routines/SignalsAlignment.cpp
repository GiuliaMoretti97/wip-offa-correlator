//#include "module_SSC.h"
#include "correlator_utils.h"

int Subchunk::signalsAlignment()
{
	
	ofstream delay_file ("./output_txt/delay");
	
	// compute delay
	compute_delay();
	for (int ind=0; ind<AP_delay.size(); ind++)
	{
		delay_file << AP_delay[ind] <<endl;
	}
	
	
	// first alignemnt with AP_delay

	double SymRate = signal_1->symbol_rate;	
	int buffer_offset;
	if (ichunk == 0)
	{
		buffer_offset = 0;
	}
	else
	{
		buffer_offset = int(init->buffer_time*SymRate);
	}
	for (int ind=start; ind<end; ind++)
	{
		int ind_delay = ind + int(AP_delay[ind-start]*SymRate) + int(set->tau_pre*SymRate) + buffer_offset;

		signal_2->samples_aligned[ind] = signal_2->samples[ind_delay];	
	}

	


	// delay_res update
	// ----------------------------------------------------------------------------------------------------------------
	
		
	if (correlate_TF)
	{
		
		printf("Sto per correlare ! \n");

		//cross correlation
		int ampcorr = init->corr_shift;
		vector<double> CC;
		vector<int> nc;
		cross_correlation(nthreads, ampcorr, signal_1->samples, signal_2->samples_aligned, start, end, CC, nc);	
	
		//standard deviation
		double sigma_1;
		double sigma_2;
		standard_deviation(signal_1->samples, start, end, sigma_1);
		standard_deviation(signal_2->samples_aligned, start, end, sigma_2);
	
		//normalize
		//double normalization_factor = sqrt( abs(sigma_1*sigma_2) );
		double normalization_factor = ( abs(sigma_1*sigma_2) );
		vector<double> CCnorm;
		CCnorm.resize(CC.size());
		//printf("Cross Correlation vector: \n");	
		for (int ind=0; ind<CC.size(); ind++)
		{
			CCnorm[ind] = abs(CC[ind]/normalization_factor); //va bene prendere il modulo??
			//printf(" ind = %d, CCnorm = %f, nc = %d \n", ind, CCnorm[ind], nc[ind]);
		}
	
		//parabilic fitting
        	int ind_max = max_element(CCnorm.begin(), CCnorm.end()) - CCnorm.begin();
        	double CC_max = CCnorm[ind_max];

		//entire num bits 
		delay_res = nc[ind_max];;
	
		// into settings (in seconds)
		set->tau_pre = delay_res;
		
		// save maxcorr
		maxcorr = CC[ind_max];

		printf("********** maxcorr normalized = %f , delay_res num bits = %d \n", CC_max, delay_res);

	}


		return 0;
}
