#include "correlator_utils.h"

//Method of FSC class
//Inizialize a list of objects 'SubChunk'

int FSC::initSubChunks()
{	
			
	
	double Fs = signal_1.Fsampling;
        int SL = signal_1.samples.size();
        int bL = int(init.buffer_time*Fs);

        int START;
	int STOP;
        int  subchunk_length, num_subchunks;

	if (ichunk == 0)
	{
		evaluate_START(fd, Fs, bL, START);
	}
	else
	{	
		START = 0;
	}	
        STOP = SL - bL;
        int process_length = STOP - START;

	subchunk_organization(init.corr_time, Fs, process_length, subchunk_length, num_subchunks);


	//-------------------------------------------------------------------------------------------------------------------------------------------------------
	
	//inizialize new subchunks list (evry time for each chunk) 	
	subchunk = new Subchunk[num_subchunks];

	//--------------------------------------------------------------------------------------------------------------------------------------------------------
	
	for (int sub_iter=0; sub_iter<num_subchunks; sub_iter++)
	{	
		subchunk[sub_iter].ichunk = ichunk;		//absolute chunk index
		subchunk[sub_iter].signal_1 = &signal_1;	//pointer to signal_1
		subchunk[sub_iter].signal_2 = &signal_2; 	//pointer to signal_2
		subchunk[sub_iter].signal_c = &signal_c; 	//pointer to signal_c
		subchunk[sub_iter].init = &init; 		//pointer to init
		subchunk[sub_iter].set = &set; 			//pointer to settings
		subchunk[sub_iter].fd = &fd; 			//pointer to FD
		subchunk[sub_iter].start = START + sub_iter*subchunk_length;			//start subchunk wrt chunk
		subchunk[sub_iter].end = START + sub_iter*subchunk_length + subchunk_length;	//end subchunk wrt chunk 
		
		//correlation update rate
		//weights update rate 									     
		int near_corr = int(init.corr_update_rate/(subchunk_length/signal_1.Fsampling));
		int near_weight = int(init.weight_update_rate/(subchunk_length/signal_1.Fsampling));



		if ( sub_iter % near_corr == 0)
		{
			subchunk[sub_iter].correlate_TF = true;
			subchunk[sub_iter].save_monitor[1] = true; //save maxcorr
		}
		else
		{
			subchunk[sub_iter].correlate_TF = false;
			subchunk[sub_iter].save_monitor[1] = false ;
		}

		if (sub_iter % near_weight == 0)
		{
			subchunk[sub_iter].update_w_TF = true;
			subchunk[sub_iter].save_monitor[2] = true; //save snr
		}
		else
		{
			subchunk[sub_iter].update_w_TF = false;
			subchunk[sub_iter].save_monitor[2] = false;
		}

		//delay and phase res
		//subchunk[sub_iter].delay_res = subchunk[sub_iter].set->tau_pre; 	//zero		
		//subchunk[sub_iter].phase_res = subchunk[sub_iter].set->phi_pre;	//zero
		
		//weights
		//subchunk[sub_iter].w1 = subchunk[sub_iter].set->w1_pre;		//0.5
		//subchunk[sub_iter].w2 = subchunk[sub_iter].set->w2_pre;		//0.5
		
	
	}	
	

		//delay and phase res
		//allocated only for first subchunk and then updated
		subchunk[0].delay_res = set.tau_pre; 			
		subchunk[0].phase_res = set.phi_pre;	
		subchunk[0].w1 = set.w1_pre;		
		subchunk[0].w2 = set.w2_pre;

	return 0;
}
