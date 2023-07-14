#include "ssc_utils.h"

int SSC::processSubChunks(int START, int STOP)
{
	//calculate num_subchunks
	
        double SymRate = signal_1.symbol_rate;
        int SL = signal_1.samples.size();
        int bL = int(init.buffer_time*SymRate);

        int  subchunk_length, num_subchunks;

        int process_length = STOP - START;

	subchunk_organization(init.corr_time, SymRate, process_length, subchunk_length, num_subchunks);


	//-------------------------------------------------------------------------------------------------
        //cycle on subchunks ------------------------------------------------------------------------------

	// Signal Alignemnt
	for (int sub_iter=0; sub_iter<num_subchunks; sub_iter++)
	{
		
		//printf("processing sub_iter = %d \n", sub_iter);

		this->subchunk[sub_iter].signalsAlignment();
		
		if (sub_iter < num_subchunks-1)
		{	
			if (subchunk[sub_iter + 1].correlate_TF == false)
			{
				subchunk[sub_iter + 1].maxcorr = subchunk[sub_iter].maxcorr;
			}
		}

		//if maxcorr<0 reverse bitsign
		if ( subchunk[sub_iter].maxcorr < 0)
		{
			for (int ind=subchunk[sub_iter].start; ind<subchunk[sub_iter].end; ind++)
			{
				signal_2.bitsign[ind] = - signal_2.bitsign[ind];
				signal_2.samples[ind] = - signal_2.samples[ind];
			}
		}
		
	}
		

	// Combination
	for (int sub_iter=0; sub_iter<num_subchunks; sub_iter++)
	{
		this->subchunk[sub_iter].combination();

		this->subchunk[sub_iter].computeSNRs();

		this->subchunk[sub_iter].weightsUpdate();

	}

		

	
		return 0;

}
