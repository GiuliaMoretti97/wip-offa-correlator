#include "module_FSC.h"

//Method of Subchunk class
//
//Aligmnet of 'signal_2.samples' with respect to 'signal_1.samples'
//
//compute_delay()  	compute the A Priori delay according to FD files
//timeInterpolation() 	delay compensation with samples interpolation (polyphase filter) and clock offset 
//fringeRotation()  	phase alignment according to PLO files and phase offset 

int  Subchunk::signalsAlignment()
{	
	//compute AP_delay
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
