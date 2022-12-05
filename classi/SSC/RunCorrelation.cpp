#include "module_SSC.h"
//Run correlation
//INPUT: 
//Signal s1
//Signal s2
//FD fd
//OUTPUT:
//Signal s_comb
//Ancillary daTA

int SSC::RunCorrelation()
{
	FSC::set_signals();

	FSC::merge_buffers();

	FSC::initSubChunks();

	FSC::processSubChunks();

	FSC::getCombinedSignal();

	FSC::getAncillaryData();

	return 0;
}

