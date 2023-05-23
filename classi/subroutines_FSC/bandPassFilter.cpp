#include "correlator_utils.h"

int Subchunk::bandPassFilter()
{
	
	double BP = (init->filter_bandwidth)*(1.20);
	
	signal_1->filter(start, end, BP);
	
	signal_2->filter(start, end, BP);



	return 0;
}
