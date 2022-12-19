#include "module_FSC.h"

int FSC::initSubChunks()
{
	subchunk.signal_1 = &signal_1;
	subchunk.signal_2 = &signal_2;
	subchunk.set = &set;
	subchunk.fd = &fd;



	//compute dt_reg from s1.T0 and s2.T0 
	//set start and end index
	//get subchunk index
	//compute correlate_TF
	//compute update_w_TF
	//set w1, w2, phase_res, delay_res  
	return 0;
}
