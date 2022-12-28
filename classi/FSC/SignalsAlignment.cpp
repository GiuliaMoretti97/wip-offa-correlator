#include "module_FSC.h"

void  Subchunk::signalsAlignment(int buffer_offset)
{	
	compute_delay();
	
	//printf("delay computed \n");
	
	

	timeInterpolation(buffer_offset);

	//fringeRotation();

	//return 0;
}
