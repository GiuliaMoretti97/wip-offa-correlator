#include "module_FSC.h"

int FSC::processSubChunks(int nthreads)
{
	
	int buffer_offset = buffer_1.samples.size();
	
	subchunk.AP_delay.resize(signal_1.samples.size());

	subchunk.signalsAlignment(buffer_offset);
	
	//subchunk.tauphaseUpdate(nthreads); //temporaneo standard 
		
	//printf("Signals alignment done \n");
	/*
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
	*/

	return 0;

}
