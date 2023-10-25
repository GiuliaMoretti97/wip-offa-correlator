#include "correlator_utils.h"

//Method of Subchunk class
//
// It calls the following functions:
// 	standard_deviation(...)
// 	cross_correlation(...)
// 	max_element(...)
// 	parabolic_fitting(...)
//
// It calculates: 
// 	delay_res 	[s]
// 	phase_res 	[rad]
// 	maxcorr		[-]
//
// It updates 'set.tau_pre' and 'set.phi_pre' for next operation

int Subchunk::tauphaseUpdate()
{
	//printf("\nTAUPHASEUPDATE\n");

	double Fs = signal_1->Fsampling;
	
	
	//standard_deviation
	complex<double> sigma_1;
	complex<double> sigma_2;
	standard_deviation(signal_1->samples, start, end, sigma_1);	
	standard_deviation(signal_2->samples_rotated, start, end, sigma_2);
	
	//normalization factor of c12
	double normalization_factor = sqrt(norm(sigma_1*conj(sigma_2)));	
	//printf("sigma_1 = %f, sigma_2 = %f \n", sigma_1, sigma_2);

		
	//cross_correlation
	int ampcorr = init->corr_shift;
	vector< complex<double> > CC;
	vector<int> nc;
	cross_correlation(nthreads, ampcorr, signal_1->samples, signal_2->samples_rotated, start, end, CC, nc);
	//print ampcorr
	//printf("ampcorr = %d \n", ampcorr);
	//printf("CC.size() = %d \n", CC.size());
	//nthread
	//printf("nthreads = %d \n", nthreads);
	//print first sample of signal 1 and signal 2
	//std::cout << "signal_1->samples[end] = " << signal_1->samples[end] << std::endl;
	//std::cout << "signal_2->samples_rotated[end] = " << signal_2->samples_rotated[end] << std::endl;
	vector<double> CCnorm;
	CCnorm.resize(CC.size());
	//printf("---------- Series of Cross-correlation function :----------\n");
	for (int i=0; i<CC.size(); i++)
	{
		//CC[i] = CC[i]/(sigma_1*conj(sigma_2)); 			//normalize
		CCnorm[i] =  sqrt(norm(CC[i]));					//module
		//printf("%d\t%.8f\n", nc[i], CCnorm[i]/normalization_factor);
	}
	//printf("---------------------------------------------------------------\n");
	
	
	//parabilic fitting
        int ind_max = max_element(CCnorm.begin(), CCnorm.end()) - CCnorm.begin();
	double CC_max = CCnorm[ind_max];
	
	//printf("non interpolati -> ind_max = %d, CC_max = %f \n", ind_max, CC_max);
	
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
	
	double phi = atan2( imag(CC[ind_max]), real(CC[ind_max]));			//phase
	phase_res += atan2( imag(CC[ind_max]), real(CC[ind_max]));			//residual phase accumulated
	delay_res += (double)max_offset/Fs; 						//residual delay accumulated

	maxcorr = max_CC/normalization_factor;						//module normalized 
	maxcorr_complex = max_CC* complex<double>(exp( complex<double> (img*phi) ));	//complex not normalized
	
	//printf("max_offset = %f \n", max_offset);
	



	//update data intp setings
	set->tau_pre = delay_res;	
	set->phi_pre = phase_res;	
	
	
	//printf("\n ***** info int tau and phase update %d ***** \n", start);	
	//printf("max_corr interpolated = %f \n", maxcorr);
	//printf("max_corr not interpolated = %f  \n", sqrt(norm(CC[ind_max])));
	//printf("max_corr complex not interpolated not normalized  = (%f, %f)  \n", real(maxcorr_complex), imag(maxcorr_complex) );
	//printf("delay_res= %.6e \n", delay_res);
	//printf("phase_res= %.6e \n", phase_res);
	
		
		
	return 0;

}
