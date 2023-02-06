#include "module_FSC.h"

int Subchunk::stopSignals()
{
	
	signal_1->pll();

	signal_2->pll();
	
	return 0;
}
