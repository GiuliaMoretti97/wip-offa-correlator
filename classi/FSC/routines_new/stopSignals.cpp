#include "module_FSC.h"

int Subchunk::stopSignals()
{
	
	//signal_1->pll();

	//signal_2->pll();

	//temporaneo
	signal_1->samples_stopped.resize(signal_1->samples.size());
	signal_2->samples_stopped.resize(signal_2->samples_rotated.size());
	for (int ind=0; ind< signal_1->samples.size(); ind++)
	{
		signal_1->samples_stopped[ind] = signal_1->samples[ind];
	}
	for (int ind=0; ind< signal_2->samples_rotated.size(); ind++)
	{
		signal_2->samples_stopped[ind] = signal_2->samples_rotated[ind];
	}

	return 0;
}
