#include "module_FSC.h"

int Subchunk::signalsAlignment()
{	
	Subchunk::compute_delay();

	Subchunk::timeInterpolation();

	Subchunk::fringeRotation();

	return 0;
}
