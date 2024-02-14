#include "correlator_utils.h"

vector<double> Subchunk::filtered_tauphaseUpdate()
{

	vector<double> local_phi_tau;
	local_phi_tau.resize(2);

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
	ampcorr = 0;
	cross_correlation(nthreads, ampcorr, signal_1->fft_filtered, signal_2->fft_filtered, start_L, end_L, CC_L, nc_L);	
	
	//cross correlation Upper
	vector< complex<double> > CC_U;
	vector<int> nc_U;
	ampcorr = 0;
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

	local_phi_tau[0] = phase_offset;
	local_phi_tau[1] = tau_offset;

	//printf("\n***** info filtered tau and phase update ***** \n");
	//printf("ind_max_L = %d , corresponding CC_L = (%f,%f) \n", ind_max_L, real(CC_L[ind_max_L]), imag(CC_L[ind_max_L]));
	//printf("ind_max_U = %d , corresponding CC_U = (%f,%f) \n", ind_max_U, real(CC_U[ind_max_U]), imag(CC_U[ind_max_U]));
	//printf("phase_L = %.6e rad\tphase_U = %.6e rad\n", phase_L, phase_U);
	//printf(" local tau offset = %e\n", tau_offset);

	// -----------------------------------------------------------
	
	//TODO : hard coded for testing
//	delay_res = 0.0;
//	printf("Residual delay forced to be %f ns\n", delay_res*1e+09);
//	phase_res = 0.0;
//	printf("Residual phase forced to be %f rad\n", phase_res);

	//std::cout <<"local_phi_tau[0] " <<local_phi_tau[0] <<std::endl;	
	//std::cout <<"local_phi_tau[1] " <<local_phi_tau[1] <<std::endl;	

	return local_phi_tau;
}

