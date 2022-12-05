#include "module_FSC.h"

int FSC::processSubChunks()
{

	Subchunk::SignalsAlignment();

	Subchunk::combination();

	if (FSCtype == filtered)
	{	
		Signal::pll();
		Signal::filter();
		Subchunk::tauphaseUpdate();
	}
	if (FSCtype == standard)
	{
		Subchunk::tauphaseUpdate();
	}

	Subchunk::computeSNRs();

	Subchunk::weightsUpdate();

	return 0;

}
