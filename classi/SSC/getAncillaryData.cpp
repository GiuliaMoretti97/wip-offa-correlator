#include "module_SSC.h"

 int SSC::getAncillaryData(vector<double> h_EsN01, vector<double> h_EsN02,  vector<double> h_EsN0c,  vector<double> h_time_res, /*vector<double> h_maxcorr*/ )
{	
	h_EsN01.push_back(subchunk.EsN01);
	h_EsN02.push_back(subchunk.EsN02);
	h_EsN0c.push_back(subchunk.EsN0c);

	h_time_res.push_back(subchunk.delay_res);

	//h_maxcorr.push_back(subchunk.maxcorr);

	return 0;
}
