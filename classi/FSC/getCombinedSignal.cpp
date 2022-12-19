#include "module_FSC.h"

int FSC::getCombinedSignal(Signal CombinedSignal)
{
	//concatenate combined subchunks 
	CombinedSignal.samples.insert(CombinedSignal.sample.end(), signal_c.samples.begin(), signal_c.samples.end());
	

	
	return 0;
}
