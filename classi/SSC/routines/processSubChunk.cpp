//#include "module_SSC.h"
#include "correlator_utils.h"

int SSC::processSubChunks()
{
	//calculate num_subchunks
	
        double SymRate = signal_1.symbol_rate;
        int SL = signal_1.samples.size();
        int bL = int(init.buffer_time*SymRate);

        int START, STOP;
        int  subchunk_length, num_subchunks;

        evaluate_START(fd, SymRate, bL, START);
        STOP = SL - bL;
        int process_length = STOP - START;

	subchunk_organization(init.corr_time, SymRate, process_length, subchunk_length, num_subchunks);


	//-------------------------------------------------------------------------------------------------
        //cycle on subchunks ------------------------------------------------------------------------------

	// Signal Alignemnt
	for (int sub_iter=0; sub_iter<num_subchunks; sub_iter++)
	{
		
		//printf("processing sub_iter = %d \n", sub_iter);

		subchunk[sub_iter].signalsAlignment();
		
		if (subchunk[sub_iter + 1].correlate_TF == false)
		{
			subchunk[sub_iter + 1].maxcorr = subchunk[sub_iter].maxcorr;
		}
		
	}
		
	// reverse bitsign of bitstream_2 if Maxcorr is negayive 
	if ( subchunk[0].maxcorr < 0 ) 
	{
		for (int ind = 0; ind< signal_2.bitsign.size(); ind++)
		{
			signal_2.bitsign[ind] = - signal_2.bitsign[ind];
		}
	}

	// Combination
	for (int sub_iter=0; sub_iter<num_subchunks; sub_iter++)
	{
		subchunk[sub_iter].combination();

		subchunk[sub_iter].computeSNRs();

	}

		
		//subchunk[sub_iter].weightsUpdate();

	
		return 0;

}
