//#include "module_SSC.h"
#include "correlator_utils.h"

int Subchunk::signalsAlignment()
{
	
	
	// compute delay
	compute_delay();
		
	// first alignemnt with AP_delay

	double SymRate = signal_1->symbol_rate;	
	
	// offset due to the fact s2 has 2buffer_length 
	int bo;
	if (ichunk == 0)
	{
		bo = 0;
	}
	else
	{
		bo = int(init->buffer_time*SymRate);
	}
	
	signal_c->dem_lock_status.resize( signal_1->_framesize.size(), vector<short int>(3));

	for (int ind=start; ind<end; ind++)
	{
		int ind_delay = ind + int(AP_delay[0]*SymRate) + int(set->tau_pre*SymRate) + bo;

		signal_2->samples_aligned[ind] = signal_2->samples[ind_delay];	
		
		int ind1 = ind + signal_1->buffer_offsert;
		int ind2 = ind_delay + signal_2->buffer_offset;
		int record_1, record_2;
		record_1 = get_record(ind1, signal_1->_framesize);
		record_2 = get_record(ind2, signal_2->_framesize);
			
		for (int j=0; j<3; j++)
		{
			signal_c->dem_lock_status[record_1][j] = (signal_1->dem_lock_status[record_1][j])*(signal_2->dem_lock_status[record_2][j]);
		}
	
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
		double normalization_factor = ( abs(sigma_1*sigma_2) );
		vector<double> CCnorm;
		CCnorm.resize(CC.size());
		//printf("Cross Correlation vector: \n");	
		for (int ind=0; ind<CC.size(); ind++)
		{
			CCnorm[ind] = abs(CC[ind]/normalization_factor); //va bene prendere il modulo??
			//printf(" ind = %d, CCnorm = %f, nc = %d \n", ind, CCnorm[ind], nc[ind]);
		}
	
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
