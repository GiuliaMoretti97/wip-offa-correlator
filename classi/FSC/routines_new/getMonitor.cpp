#include "module_FSC.h"

int FSC::getMonitor(MonitorObject * monitoring)
{
	
	double Fs = signal_1.Fsampling;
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
	
		double delta_t = double(fd.T0[0]) +  double(START)/Fs + (double(sub_iter)*double(subchunk_length)/Fs); //with respect to signal_1.T0	
		
		//save timetag into monitor object
		if (subchunk[sub_iter].save_monitor[0])
		{
			//monitoring[sub_iter].timetag_year = floor(delta_t/(sec_per_day*day_per_year)); 
			//monitoring[sub_iter].timetag_doy = floor((delta_t - monitoring[sub_iter].timetag_year*day_per_year*sec_per_day)/sec_per_day); 
			//monitoring[sub_iter].timetag_sod = floor(delta_t - floor(monitoring[sub_iter].timetag_doy*sec_per_day));
			monitoring[sub_iter].timetag_pico = delta_t;				//s
		}
		
		//save correlation info (maxcorr, res_phase, res_delay) into monitor object
		if (subchunk[sub_iter].save_monitor[1])
		{	
			monitoring[sub_iter].maxcorr = subchunk[sub_iter].maxcorr;
			monitoring[sub_iter].res_phase = subchunk[sub_iter].phase_res;
			monitoring[sub_iter].res_delay = subchunk[sub_iter].delay_res;
		}
		else
		{
			monitoring[sub_iter].maxcorr = NULL;
			monitoring[sub_iter].res_phase = NULL;
			monitoring[sub_iter].res_delay = NULL;	
		}
		
		//save SNR into monitor object
		if (subchunk[sub_iter].save_monitor[2])
		{
			monitoring[sub_iter].SNR_1 = 10*log10(subchunk[sub_iter].SNR_1);	//dB
			monitoring[sub_iter].SNR_2 = 10*log10(subchunk[sub_iter].SNR_2);	//dB
			monitoring[sub_iter].SNR_c = 10*log10(subchunk[sub_iter].SNR_c);	//dB										// 
		}
		else
		{
			monitoring[sub_iter].SNR_1 = NULL;
			monitoring[sub_iter].SNR_2 = NULL;
			monitoring[sub_iter].SNR_c = NULL;
		}

		
	}

	cout<<"provaaa dentro -> " << monitoring[1].maxcorr <<endl; //legge bene
	

	return 0;
}
