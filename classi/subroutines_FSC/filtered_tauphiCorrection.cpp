#include "correlator_utils.h"

int Subchunk::filtered_tauphiCorrection()
{
        // maxcorr complex
	complex<double> std1;
	complex<double> std2;
	standard_deviation(signal_1->samples, start, end, std1);
	standard_deviation(signal_2->samples_rotated, start, end, std2);
	vector< complex<double> > corr;
	vector<int> n_corr;
	int ampcorr = init->corr_shift;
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
	phase_res = phase_res + phi; //TODO: to-check
	printf("In filtered_tauphiCorrection() : phi = %e rad - Updated phase_res = %e rad\n", phi, phase_res);

        // final correction
        set->tau_pre = delay_res;
        set->phi_pre = phase_res;

        return 0;
}