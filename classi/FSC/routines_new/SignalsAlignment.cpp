#include "module_FSC.h"

void  Subchunk::signalsAlignment()
{	
	//compute AP_delay
	//AP_delay vector is relative to the subchunk
	//AP_delay vector has subchunk size
	compute_delay();
	
	//printf("delay computed \n");
	
	timeInterpolation(buffer_offset);

	//fringeRotation();

	//return 0;
}
