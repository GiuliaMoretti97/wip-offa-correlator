#include "module_FSC.h"

int Subchunk::stopSignals()
{
	
	signal_1->pll();

	signal_2->pll();

	//temporaneo
	signal_1->samples_stopped = signal_1->samples;
	signal_2->samples_stopped = signal_2->samples_rotated;

	return 0;
}
