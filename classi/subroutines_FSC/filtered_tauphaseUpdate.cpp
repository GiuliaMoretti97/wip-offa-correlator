#include "correlator_utils.h"

int Subchunk::filtered_tauphaseUpdate()
{
	// filtered cross correlation and tau and phase update
	double Fs = signal_1->Fsampling;
	double fsc = signal_1->subcarrier_frequency;
	int N = signal_1->fft_filtered.size();
	int ampcorr = init->corr_shift;

	double band = init->filter_bandwidth;
	double Fc = 0.0;	
	double nLf = - fsc - band/2.0 + Fc; 	//negative low
	double nUf = - fsc + band/2.0 + Fc;	//negative up 
	double pLf =  fsc - band/2.0 + Fc;	//positive low
	double pUf =  fsc + band/2.0 + Fc;	//positive up 

	int nLfbin = round( (nLf)*double(N)/Fs) + N ;
	int nUfbin = round( (nUf)*double(N)/Fs) + N ; 
	int pLfbin = round( (pLf)*double(N)/Fs);
	int pUfbin = round( (pUf)*double(N)/Fs);
	int n = (- nLfbin + nUfbin) + (- pLfbin + pUfbin);
	
	//-------------------------------------------------------------------------------------------------------------------------
	//update phi_res and delay_res
		
	//lower indeces
	int start_U = pLfbin;
	int end_U = pUfbin;
	//upper indeces
	int start_L = nLfbin;
	int end_L = nUfbin;

	//standard devaiation Lower
	complex<double> sigma1_L;
	complex<double> sigma2_L;
	standard_deviation(signal_1->fft_filtered, start_L, end_L, sigma1_L); 
	standard_deviation(signal_2->fft_filtered, start_L, end_L, sigma2_L); 
	
	//standard devaiation Upper
	complex<double> sigma1_U;
	complex<double> sigma2_U;
	standard_deviation(signal_1->fft_filtered, start_U, end_U, sigma1_U); 
	standard_deviation(signal_2->fft_filtered, start_U, end_U, sigma2_U); 
	
	//cross correlation Lower
	vector< complex<double> > CC_L;
	vector<int> nc_L;
	cross_correlation(nthreads, ampcorr, signal_1->fft_filtered, signal_2->fft_filtered, start_L, end_L, CC_L, nc_L);	
	
	//cross correlation Upper
	vector< complex<double> > CC_U;
	vector<int> nc_U;
	cross_correlation(nthreads, ampcorr, signal_1->fft_filtered, signal_2->fft_filtered, start_U, end_U, CC_U, nc_U);
	
	// CCnorm Lower and Upper
	vector<double> CCnorm_L;
	vector<double> CCnorm_U;
	CCnorm_L.resize(CC_L.size());
	CCnorm_U.resize(CC_U.size());
	//printf("CORRELATIONS: \n");
	for (int i=0; i<CC_L.size(); i++)
	{
		CC_L[i] = CC_L[i]/(sigma1_L*conj(sigma2_L));	//normalize
		CC_U[i] = CC_U[i]/(sigma1_U*conj(sigma2_U));	//normalize
		
		CCnorm_L[i] =  sqrt(norm(CC_L[i]));		//module
		CCnorm_U[i] =  sqrt(norm(CC_U[i]));		//module
								//
		//printf("i = %d\t\CCnom_L = %.6f\tCCnom_U = %.6f \n", i, CCnorm_L[i], CCnorm_U[i]);
	}
	
	//Max CC Lower and Upper
	int ind_max_L = max_element(CCnorm_L.begin(), CCnorm_L.end()) - CCnorm_L.begin();
	double CC_max_L = CCnorm_L[ind_max_L];
        
	int ind_max_U = max_element(CCnorm_U.begin(), CCnorm_U.end()) - CCnorm_U.begin();
	double CC_max_U = CCnorm_U[ind_max_U];
	
	// do not need to interpolate 

	// phase_L and phase_U
	double phase_U = atan2( imag(CC_U[ind_max_U]), real(CC_U[ind_max_U]));
	double phase_L = atan2( imag(CC_L[ind_max_L]), real(CC_L[ind_max_L]));

	// local offset
	double phase_offset = (phase_U + phase_L)/2.0;
	double tau_offset = (phase_U - phase_L)/(2.0*2.0*pi*fsc);

	// update residual pahse and offset
	phase_res += phase_offset;
	delay_res += tau_offset;

	printf("\n ***** info filtered tau and phase update ***** \n");
	printf(" ind_max_L = %d , corresponding CC_L = (%f,%f) \n", ind_max_L, real(CC_L[ind_max_L]), imag(CC_L[ind_max_L]));
	printf(" ind_max_U = %d , corresponding CC_U = (%f,%f) \n", ind_max_U, real(CC_U[ind_max_U]), imag(CC_U[ind_max_U]));
	//printf("Phase Res (accumulated) = %.6f rad - Delay Res = %.6f ns\n", phase_res, delay_res*1e+09);
	printf("phase_L = %.6e rad\tphase_U = %.6e rad\n", phase_L, phase_U);
	//printf(" local tau offset = %e\n", tau_offset);

	// -----------------------------------------------------------------------------------------------------------------
	// maxcorr complex
	complex<double> std1;
	complex<double> std2;
	standard_deviation(signal_1->samples, start, end, std1);
	standard_deviation(signal_2->samples_rotated, start, end, std2);
	vector< complex<double> > corr;
	vector<int> n_corr;
	cross_correlation(nthreads, ampcorr, signal_1->samples, signal_2->samples_rotated, start, end, corr, n_corr);
	vector<double> corr_norm;
	corr_norm.resize(corr.size());
	for (int i=0; i<corr.size(); i++)
	{
		corr[i] = corr[i]/(std1*conj(std2));
		corr_norm[i] = sqrt( norm( corr[i]) );
	}
	int max = max_element(corr_norm.begin(), corr_norm.end()) - corr_norm.begin();
	maxcorr_complex = corr[max];
	maxcorr = corr_norm[max];
	double phi = atan2( imag(maxcorr_complex), real(maxcorr_complex));
	phase_res = phase_res + phi;
	printf("phi = %e rad (from correlation)\n", phi);
	printf("Updated phi res : %e rad \n", phase_res);

	// -----------------------------------------------------------

	/* qui si cross correlano i segnali filtered
	//cross_correlation
	int ind0 = 0;
	int indN = signal_1->fft_filtered.size();
	complex<double> sigma_1;
	complex<double> sigma_2;
	standard_deviation(signal_1->fft_filtered, ind0, indN, sigma_1);
	standard_deviation(signal_2->fft_filtered, ind0, indN, sigma_2);
	sigma_1 = sigma_1*double(N/n);
	sigma_2 = sigma_2*double(N/n);
	vector< complex<double> > CC;
	vector<int> nc;
	cross_correlation(nthreads, ampcorr, signal_1->fft_filtered, signal_2->fft_filtered, ind0, indN, CC, nc);
	vector<double> CCnorm;
	CCnorm.resize(CC.size());
	for (int i=0; i<CC.size(); i++)
	{
		CC[i] = double(N/n)*CC[i]/(sigma_1*conj(sigma_2)); 		//normalize
		CCnorm[i] =  sqrt(norm(CC[i]));			//module
	}
	

	//parabilic fitting
	int ind_max = max_element(CCnorm.begin(), CCnorm.end()) - CCnorm.begin();
	double CC_max = CCnorm[ind_max];
	
	//printf("\n max of correlation function not interpolated = \n");
	//printf("ind_max = %d , CC_max = %f \n", ind_max, CC_max); 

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
	maxcorr = max_CC;
	*/

	//TODO
	// delay_res = 0*1e-11;
	// set->tau_pre = delay_res;
	// printf("Residual delay forced to be %f ns\n", delay_res*1e+09);
	// phase_res = 0.0;
	// set->phi_pre = 0.0;
	// printf("Residual phase forced to be %f rad\n", phase_res);

	// update into set
	set->tau_pre = delay_res;	
	set->phi_pre = phase_res;


	return 0;
}

