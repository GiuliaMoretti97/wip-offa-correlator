#include "module_FSC.h"

int Subchunk::tauphaseUpdate(int nthreads)
{
	double Fs = signal_1->Fsampling;
	//cross correlation
	//time and phase residuals update
	
	//standard_deviation
	complex<float> sigma_1;
	complex<float> sigma_2;
	standard_deviation(signal_1->samples, start, end, sigma_1);	
	standard_deviation(signal_2->samples_rotated, start, end, sigma_2);
	
	//cross_correlation
	int ampcorr = init->corr_shift;
	vector< complex<float> > CC;
	vector<int> nc;
	cross_correlation(nthreads, ampcorr, signal_1->samples, signal_2->samples_rotated, sigma_1, sigma_2, start, end, CC, nc);
	
	vector<float> CCnorm;
	CCnorm.resize(CC.size());
	for (int i=0; i<CC.size(); i++)
	{
		CCnorm[i] =  pow(norm(CC[i]),0.5);
		//cout <<"... " <<nc[i] <<"   " <<CCnorm[i] <<endl;
	}
	
	//max element
	float max_value;
        int max_ind;
	max_element(CCnorm, max_value, max_ind);

	//create vector of cc to be interpolated 
	vector<int> time_points;
        vector<float> cc_points;
        vector<int> index;
        for (int i=0; i<CC.size(); i++)
        {
                if (CCnorm[i] >=  max_value/2)
                {
                        index.push_back(i); //indici che rispettano la condizione
                }

        }
        for (int i=index[0]; i <= index[index.size()-1]; i++)
        {
                cc_points.push_back(CCnorm[i]);
                time_points.push_back(nc[i]);
        }


	float max_CC;
	float max_offset;
	parabolic_fitting(cc_points, time_points, max_CC, max_offset);

	phase_res += atan2( imag(CC[max_ind]), real(CC[max_ind]));
	delay_res += (double)max_offset/Fs; 
	
	printf("max_corr = %f \n", max_CC);
	//printf("delay_res= %e \n", delay_res);
	//printf("phase_res = %f \n", phase_res);
		
		
	return 0;

}
