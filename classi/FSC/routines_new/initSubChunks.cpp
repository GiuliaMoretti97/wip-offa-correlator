#include "module_FSC.h"

int FSC::initSubChunks()
{	
			
	//set START and END of the entire process (on the chunk)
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
        int subchunk_length = ceil(init.corr_time*signal_1.Fsampling);
        
	//algoritmo da controllare
        while ((double(process_length)/double(subchunk_length)) - floor(double(process_length)/double(subchunk_length)) != 0)
        {
                subchunk_length++;
        }
        if (subchunk_length > process_length)
        {
                subchunk_length = process_length;
        }

        int num_subchunks = process_length/subchunk_length;
	
	subchunk = new Subchunk[num_subchunks];
	//--------------------------------------------------------------------------------------------------------------------------------------------------------
	for (int sub_iter=0; sub_iter<num_subchunks; sub_iter++)
	{	
		subchunk[sub_iter].ichunk = ichunk; //absolute chunk index
		subchunk[sub_iter].signal_1 = &signal_1; //pointer to signal_1
		subchunk[sub_iter].signal_2 = &signal_2; //pointer to signal_2
		subchunk[sub_iter].init = &init; //pointer to init
		subchunk[sub_iter].set = &set; //pointer to settings
		subchunk[sub_iter].fd = &fd; //pointer to FD
		subchunk[sub_iter].start = START + sub_iter*subchunk_length; //start subchunk wrt chunk
		subchunk[sub_iter].end = START + sub_iter*subchunk_length + subchunk_length; //end subchunk wrt chunk
											     //
		int near_corr = init.corr_update_rate/(subchunk_length/signal_1.Fsampling);
		int near_weight = init.weight_update_rate/(subchunk_length/signal_1.Fsampling);
		if ( sub_iter % near_corr == 0)
		{
			subchunk[sub_iter].correlate_TF = true;
		}
		else
		{
			subchunk[sub_iter].correlate_TF = false;
		}

		if (sub_iter % near_weight == 0)
		{
			subchunk[sub_iter].update_w_TF = true;
		}
		else
		{
			subchunk[sub_iter].update_w_TF = false;
		}

		//cout<<">>>>>>>>>>>>>>>>" << subchunk[sub_iter].update_w_TF <<"at subchunk " <<sub_iter <<endl;
	}
		

	//set w1, w2, phase_res, delay_res  
	
	return 0;
}
