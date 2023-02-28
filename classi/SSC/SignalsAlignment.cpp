#include "module_SSC.h"

int Subchunk::signalsAlignment()
{
	
	double SymRate = signal_1->symbol_rate;

	//first alignemnt with AP_delay
	
	vector<float> s2_aligned;
	s2_aligned.resize(signal_1->samples.size());
	for (int ind=start; ind<end; ind++)
	{
		int ind_delay = ind + int(AP_delay[ind-start]*SymRate) + int(set->tau_pre*SymRate);
	       	s2_aligned[ind] = signal_2->samples[ind_delay];	
	}


	// delay_res update
	// ----------------------------------------------------------------------------------------------------------------

	//cross correlation
	int ampcorr = init->corr_shifts;
	vector<double> &CC;
	vector<int> &nc;
	int cross_correlation(nthreads, ampcorr, signal_1->samples, s2_aligned, start, end, CC, nc);	
	
	//standard deviation
	double sigma_1;
	double sigma_2;
	standard_deviation(signal_1->samples, start, end, sigma_1);
	standard_deviation(s2_aligned, start, end, sigma_2);
	
	//normalize
	double normalization_factor = sqrt(sigma_1*sigma_2);
	for (int ind=0; ind<CC.size(); ind++)
	{
		CC[i] = CC[i]/normalization_factor;
	}
	
	//parabilic fitting
        int ind_max = max_element(CC.begin(), CC.end()) - CC.begin();
        double CC_max = CC[ind_max];

	vector<double> cc_points;
        vector<int> time_points;
        vector<int> index;
        for (int sample=0; sample < CC.size(); sample++)
        {
                if (CCnorm[sample] >= (CC_max/2))
                {
                        index.push_back(sample); //indici che rispettano la condizione
                }
        }
        for (int sample=index[0]-1; sample <= index[index.size()-1]+1; sample++)
        {
                cc_points.push_back(CCnorm[sample]);
                time_points.push_back(nc[sample]);
        }

        double max_CC;
        double max_offset;
        parabolic_fitting(cc_points, time_points, max_CC, max_offset);
	
	//entire num bits 
	delay_res = round(max_offset);
	
	// into settings (in seconds)
	set->tau_pre = max_offset/SymRate;
	
	return 0;
}
