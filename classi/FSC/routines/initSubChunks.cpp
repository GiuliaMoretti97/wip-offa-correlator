#include "module_FSC.h"

int FSC::initSubChunks(int subchunk_iterator)
{
        //look for number of samples to set into a subchunk
        int x = signal_1.samples.size(); //number of samples per chunk
        double y = init.corr_time*signal_1.Fsampling; //number of samples to corr.
        while ( double(x/y) - floor(double(x/y)) != 0 )
        {
                y = y+1;
        }
        int scl = y; //subchunk length
	
	subchunk.signal_1 = &signal_1;
	subchunk.signal_2 = &signal_2;
	subchunk.init = &init;
	subchunk.set = &set;
	subchunk.fd = &fd;
	subchunk.isubchunk = subchunk_iterator;
	subchunk.start = subchunk_iterator*scl; //first subchunk index
	subchunk.end = subchunk_iterator*scl + scl - 1; //last subchunk index
							//
	subchunk.AP_delay = {};
	
	subchunk.correlate_TF = 1; //true (?)
	subchunk.update_w_TF = 1; //true (to be verffied)

	//set w1, w2, phase_res, delay_res  
	return 0;
}
