#include "module_FSC.h"

const double pi = 3.141592653589793;    //pi

int Subchunk::filtered_tauphaseUpdate()
{
	// filtered cross correlation and tau and phase update
	
	double Fs = signal_1->Fsampling;
	double fsc = signal_1->subcarrier_frequency;
	int N = signal_1->fft_filtered.size();
	int ampcorr = init->corr_shift;
	
	//-------------------------------------------------------------------------------------------------------------------------
	//update phi_res and delay_res
		
	//lower indeces
	int start_U = 0;
	int end_U = N/2;
	//upper indeces
	int start_L = N/2;
	int end_L = N;

	/*
	vector< complex<float> > fftU_1;
	vector< complex<float> > fftL_1;
	vector< complex<float> > fftU_2;
	vector< complex<float> > fftL_2;
	fftU_1.resize(N);
	fftL_1.resize(N);
	fftU_2.resize(N);
	fftL_2.resize(N);
	for (int ind=0; ind<N/2; ind++)
	{
		fftU_1[ind] = signal_1->fft_filtered[ind];
		fftU_2[ind] = signal_2->fft_filtered[ind];
	}
	for (int ind=N/2; ind<N; ind++)
	{
		fftL_1[ind] = signal_1->fft_filtered[ind];
		fftL_2[ind] = signal_2->fft_filtered[ind];
	}
	*/

	//standard devaiation Lower
	complex<float> sigma1_L;
	complex<float> sigma2_L;
	standard_deviation(signal_1->fft_filtered, start_L, end_L, sigma1_L); 
	standard_deviation(signal_2->fft_filtered, start_L, end_L, sigma2_L); 
	//standard_deviation(fftL_1, 0, N, sigma1_L); 
	//standard_deviation(fftL_2, 0, N, sigma2_L); 
	
	//standard devaiation Upper
	complex<float> sigma1_U;
	complex<float> sigma2_U;
	standard_deviation(signal_1->fft_filtered, start_U, end_U, sigma1_U); 
	standard_deviation(signal_2->fft_filtered, start_U, end_U, sigma2_U); 
	//standard_deviation(fftU_1, 0, N, sigma1_U); 
	//standard_deviation(fftU_2, 0, N, sigma2_U); 
	
	//cross correlation Lower
	vector< complex<float> > CC_L;
	vector<int> nc_L;
	cross_correlation(nthreads, ampcorr, signal_1->fft_filtered, signal_2->fft_filtered, start_L, end_L, CC_L, nc_L);	
	//cross_correlation(nthreads, ampcorr, fftL_1, fftL_2, 0, N, CC_L, nc_L);	
	
	//cross correlation Upper
	vector< complex<float> > CC_U;
	vector<int> nc_U;
	cross_correlation(nthreads, ampcorr, signal_1->fft_filtered, signal_2->fft_filtered, start_U, end_U, CC_U, nc_U);
	//cross_correlation(nthreads, ampcorr, fftU_1, fftU_2, 0, N, CC_U, nc_U);
	
	// CCnorm Lower and Upper
	vector<float> CCnorm_L;
	vector<float> CCnorm_U;
	CCnorm_L.resize(CC_L.size());
	CCnorm_U.resize(CC_U.size());
	for (int i=0; i<CC_L.size(); i++)
	{
		CC_L[i] = CC_L[i]/(sigma1_L*conj(sigma2_L));
		CC_U[i] = CC_U[i]/(sigma1_U*conj(sigma2_U));
		
		CCnorm_L[i] =  sqrt(norm(CC_L[i]));
		CCnorm_U[i] =  sqrt(norm(CC_U[i]));
	}
	
	
	//Max CC Lower and Upper
        int ind_max_L = max_element(CCnorm_L.begin(), CCnorm_L.end()) - CCnorm_L.begin();
	float CC_max_L = CCnorm_L[ind_max_L];
        
	int ind_max_U = max_element(CCnorm_U.begin(), CCnorm_U.end()) - CCnorm_U.begin();
	float CC_max_U = CCnorm_U[ind_max_U];
	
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
	printf(" phase_L = %e, phase_U = %e \n", phase_L, phase_U);
	printf(" local phase offset = %e , phase_res = %e rad \n ", phase_offset, phase_res);
	printf(" local tau offset = %e , delay_res = %e s \n ", tau_offset, delay_res);

	printf("\n CC_L 		CC_U \n");
	for (int i=0; i<CC_L.size(); i++)
	{
		cout<<CC_L[i] <<"		" <<CC_U[i] <<endl;
	}	


	// update into set
	set->tau_pre = delay_res;	
	set->phi_pre = phase_res;

	// -----------------------------------------------------------------------------------------------------------------
	// update maxcorr	
	
	//cross_correlation
	int ind0 = 0;
	int indN = signal_1->fft_filtered.size();

	complex<float> sigma_1;
	complex<float> sigma_2;
	standard_deviation(signal_1->fft_filtered, ind0, indN, sigma_1);
	standard_deviation(signal_2->fft_filtered, ind0, indN, sigma_2);

	vector< complex<float> > CC;
	vector<int> nc;
	cross_correlation(nthreads, ampcorr, signal_1->fft_filtered, signal_2->fft_filtered, ind0, indN, CC, nc);
	
	vector<float> CCnorm;
	CCnorm.resize(CC.size());
	for (int i=0; i<CC.size(); i++)
	{
		//CC[i] = CC[i]/(sigma_1*conj(sigma_2)); 	//normalize
		CCnorm[i] =  sqrt(norm(CC[i]));		//module
	}
	
	

	//parabilic fitting
        int ind_max = max_element(CCnorm.begin(), CCnorm.end()) - CCnorm.begin();
	float CC_max = CCnorm[ind_max];
	

	printf("\nmax of correlation function not interpolated = \n");
	printf("ind_max = %d , CC_max = %f \n", ind_max, CC_max); 

         vector<float> cc_points;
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

	float max_CC;
	float max_offset;
	parabolic_fitting(cc_points, time_points, max_CC, max_offset);
	maxcorr = double(max_CC);
	maxcorr_complex = maxcorr* complex<double> (cos(phase_offset) , sin(phase_offset));

	printf("maxcorr interpolated = %f \n", maxcorr);

	return 0;
}

