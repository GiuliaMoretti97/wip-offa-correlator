#include "module_FSC.h"

const double pi = 3.141592653589793;    //pi

int Subchunk::filtered_tauphaseUpdate()
{
	// filtered cross correlation and tau and phase update
	
	double Fs = signal_1->Fsampling;
	double fsc = signal_1->subcarrier_frequency;
	int N = signal_1->fft_filtered.size();
	int ampcorr = init->corr_shift;
	
	//lower indeces
	int start_U = 0;
	int end_U = N/2;
	//upper indeces
	int start_L = N/2;
	int end_L = N;

	//standard devaiation Lower
	complex<float> sigma1_L;
	complex<float> sigma2_L;
	standard_deviation(signal_1->fft_filtered, start_L, end_L, sigma1_L); 
	standard_deviation(signal_2->fft_filtered, start_L, end_L, sigma2_L); 
	//standard devaiation Upper
	complex<float> sigma1_U;
	complex<float> sigma2_U;
	standard_deviation(signal_1->fft_filtered, start_U, end_U, sigma1_U); 
	standard_deviation(signal_2->fft_filtered, start_U, end_U, sigma2_U); 

	//cross correlation Lower
	vector< complex<float> > CC_L;
	vector<int> nc_L;
	cross_correlation(nthreads, ampcorr, signal_1->fft_filtered, signal_2->fft_filtered, sigma1_L, sigma2_L, start_L, end_L, CC_L, nc_L);	
	//cross correlation Upper
	vector< complex<float> > CC_U;
	vector<int> nc_U;
	cross_correlation(nthreads, ampcorr, signal_1->fft_filtered, signal_2->fft_filtered, sigma1_U, sigma2_U, start_U, end_U, CC_U, nc_U);
	
	// CCnorm Lower and Upper
	vector<float> CCnorm_L;
	vector<float> CCnorm_U;
	CCnorm_L.resize(CC_L.size());
	CCnorm_U.resize(CC_U.size());
	for (int i=0; i<CC_L.size(); i++)
	{
		CCnorm_L[i] =  sqrt(norm(CC_L[i]));
		CCnorm_U[i] =  sqrt(norm(CC_U[i]));
	}
	
	
	//Max CC Lower and Upper
        int ind_max_L = max_element(CCnorm_L.begin(), CCnorm_L.end()) - CCnorm_L.begin();
	float CC_max_L = CCnorm_L[ind_max_L];
        int ind_max_U = max_element(CCnorm_U.begin(), CCnorm_U.end()) - CCnorm_U.begin();
	float CC_max_U = CCnorm_U[ind_max_U];
	
         vector<float> cc_points_L;
         vector<float> cc_points_U;
         vector<int> time_points_L;
         vector<int> time_points_U;
         vector<int> index_L;
         vector<int> index_U;
         for (int sample=0; sample < CC_L.size(); sample++)
         {
		//Lower
         	if (CCnorm_L[sample] >= (CC_max_L/2))
                {
                	index_L.push_back(sample); //indici che rispettano la condizione
                }
		
		//Upper
         	if (CCnorm_U[sample] >= (CC_max_U/2))
                {
                	index_U.push_back(sample); //indici che rispettano la condizione
                }

         }
	 //Lower
         for (int sample=index_L[0]-1; sample <= index_L[index_L.size()-1]+1; sample++)
         {
         	cc_points_L.push_back(CCnorm_L[sample]);
                time_points_L.push_back(nc_L[sample]);
         }
	 //Upper
         for (int sample=index_U[0]-1; sample <= index_U[index_U.size()-1]+1; sample++)
         {
         	cc_points_U.push_back(CCnorm_U[sample]);
                time_points_U.push_back(nc_U[sample]);
         }
	
	// parabolic fitting Lower and Upper
	float max_CC_L;
	float max_CC_U;
	float max_offset_L;
	float max_offset_U;
	parabolic_fitting(cc_points_L, time_points_L, max_CC_L, max_offset_L);
	parabolic_fitting(cc_points_U, time_points_U, max_CC_U, max_offset_U);

	// phase_L and phase_U
	double phase_U = atan2( imag(CC_U[ind_max_U]), real(CC_U[ind_max_U]));
	double phase_L = atan2( imag(CC_U[ind_max_L]), real(CC_U[ind_max_L]));

	// local offset
	double phase_offset = (phase_U + phase_L)/2.0;
	double tau_offset = (phase_U - phase_L)/(2.0*2.0*pi*fsc);

	// update residual pahse and offset
	phase_res += phase_offset;
	delay_res += tau_offset;

		
	printf(" ***** info filtered tau and phase update ***** \n");
	printf(" phase_L = %f, phase_U = %f \n", phase_L, phase_U);
	printf(" local phase offset = %e , phase_res = %e rad \n ", phase_offset, phase_res);
	printf(" local tau offset = %e , delay_res = %e s \n ", tau_offset, delay_res);

	// per ora per non far rompere tutto
	delay_res = 0.0001;
	phase_res = 1;

	// update into set
	set->tau_pre = delay_res;	
	set->phi_pre = phase_res;	
	

	return 0;
}

