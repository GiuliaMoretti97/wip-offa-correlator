#include "module_FSC.h"

int FSC::getMonitor(vector<MonitorObject> &monitoring)
{
	// ---- initial usefull variables ----------------------------------------------------------------------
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
	
	//-------------------------------------------------------------------------------------------------------
	//cycle on subchunks ------------------------------------------------------------------------------
	

	for (int sub_iter=0; sub_iter<num_subchunks; sub_iter++)
	{
		
		monitoring[sub_iter].maxcorr = subchunk[sub_iter].maxcorr;	
		monitoring[sub_iter].res_phase = subchunk[sub_iter].phase_res;	
		monitoring[sub_iter].res_delay = subchunk[sub_iter].delay_res;
		monitoring[sub_iter].SNR_1 = subchunk[sub_iter].SNR_1;
		monitoring[sub_iter].SNR_2 = subchunk[sub_iter].SNR_2;
		monitoring[sub_iter].SNR_c = subchunk[sub_iter].SNR_c;
		
	}

	cout<<"provaaa dentro -> " << monitoring[1].maxcorr <<endl; //legge bene
	
	/*
	if (ichunk == 1)
	{
		printf("********** Get Monitor Info for 1st subchunk ********* \n");
		printf("maxcorr = %f \n", subchunk[0].maxcorr);
		printf("phase res = %f rad \n", subchunk[0].phase_res);
		printf("delay res = %e s \n", subchunk[0].delay_res);
		printf("SNR_1 = %f dB \n", 10*log10(subchunk[0].SNR_1));
		printf("SNR_2 = %f dB \n", 10*log10(subchunk[0].SNR_2));
		printf("SNR_c = %f dB \n", 10*log10(subchunk[0].SNR_c));
	}
	*/

	return 0;
}
