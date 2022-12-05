#include "module_SSC.h"

int SSC::processSubChunks()
{

	Subchunk::SignalsAlignment();

	Subchunk::combination();

	Subchunk::computeSNRs();

	Subchunk::weightsUpdate();

	return 0;

}
