#include "module_FSC.h"

int FSC::processSubChunks(int nthreads)
{
	
	int START, STOP;
        STOP = signal_1.samples.size() - int(init.buffer_time*signal_1.Fsampling);
        if (ichunk == 0)
        {
                START = int(init.buffer_time*signal_1.Fsampling); //can not process first part
        }
        else
        {
                START = 0;
        }
        int process_length = STOP - START;
	int subchunk_length = subchunk[0].end - subchunk[0].start; //the difference is always the same
	int num_subchunks = process_length/subchunk_length; 
	//cout << "......" <<subchunk_length <<endl;
	
	for (int sub_iter=0; sub_iter<num_subchunks; sub_iter++)
	{	
		// time alignment
		subchunk[sub_iter].signalsAlignment();
		
		//filtered type
		if (type = filtered)
		{	
			//Signal::pll();
			//Signal::filter();
			//
			
			// is it time to correlate?	
                	if (subchunk[sub_iter].correlate_TF)
                	{
                        	//subchunk[sub_iter].tauphaseUpdate(nthreads);
                	}
			
		}

		//standard type
		if (type = standard)
		{
			//subchunk[sub_iter].tauphaseUpdate(nthreads);
		}


                //combine
                //subchunk[sub_iter].combination();

		
		//compute SNR
		//subchunk[sub_iter].computeSNRs();
		
		//is it time to update weights?
		if (subchunk[sub_iter].update_w_TF)
		{
			//subchunk[sub_iter].weightsUpdate();
		}


	}

	return 0;

}
