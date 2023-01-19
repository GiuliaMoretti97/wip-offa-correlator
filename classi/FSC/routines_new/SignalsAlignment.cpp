#include "module_FSC.h"

//Signlas Alignemnt
//compute_delay() : compute the A Priori delay according to FD files info
//timeInterpolation() : delay compensation with samples interpolation (polyphase filter)
//fringeRotation() : phase alignment according to PLO files and phase offset 

int  Subchunk::signalsAlignment()
{	
	//compute AP_delay
	//AP_delay vector is relative to the subchunk and it has subchunk size
	compute_delay();
	//printf("... delay computed \n");

	
	//time interpolation with polyphase filter
	timeInterpolation();
	//printf("... time interpolation done\n");
	
	//finge rotation
	fringeRotation();
	//printf("... fringe rotation done\n");

	return 0;
}
