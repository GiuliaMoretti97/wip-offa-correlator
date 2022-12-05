#include "module_FSC.h"

 int FSC::getAncillaryData(vector<double> h_SNR1, vector<double> h_SNR2,  vector<double> h_SNRc,  vector<double> h_time_res,  vector<double> h_phase_res,  vector<double> h_maxcorr)
{	
	h_SNR1.push_back(subchunk.SNR1);
	h_SNR2.push_back(subchunk.SNR2);
	h_SNRc.push_back(subchunk.SNRc);

	h_time_res.push_back(subchunk.delay_res);
	h_phase_res.push_back(subchunk.phase_res);

	h_maxcorr.push_back(subchunk.maxcorr);

	return 0;
}
