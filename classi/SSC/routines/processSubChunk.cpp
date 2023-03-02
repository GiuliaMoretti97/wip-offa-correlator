#include "module_SSC.h"

int SSC::processSubChunks()
{
	//calculate num_subchunks
	
	double SymRate = signal_1.symbol_rate;
        int SL = signal_1.samples.size();
        int START, STOP;
        int  subchunk_length, num_subchunks;

        subchunk_organization(ichunk, SL, init.buffer_time, SymRate, init.corr_time, START, STOP, subchunk_length, num_subchunks);

        int process_length = STOP - START;

	//-------------------------------------------------------------------------------------------------
        //cycle on subchunks ------------------------------------------------------------------------------

	for (int sub_iter=0; sub_iter<num_subchunks; sub_iter++)
	{
		
		printf("processing sub_iter = %d \n", sub_iter);

		subchunk[sub_iter].signalsAlignment();
		
		//printf("sub_iter  = %d, signals Alignemnt done \n", sub_iter);
	}
		
		printf(" Maxcorr = %f \n", subchunk[0].maxcorr);

		//subchunk[sub_iter].combination();

		//subchunk[sub_iter].computeSNRs();
		
		//subchunk[sub_iter].weightsUpdate();

	
		return 0;

}
