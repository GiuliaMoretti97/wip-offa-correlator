#include "correlator_utils.h"

// Method of FSC class
// 
// INPUT
// TimeTag &TimeTag0		reference to TimeTag class, time zero of the first record of the first chunk
//
// INPUT/OUTPUT
// MonitorObject * monitoring	pointer to a list of monitor obj / one for each subchunk		
//

int FSC::getMonitor(MonitorObject * monitoring)
{
	
	double Fs = signal_1.Fsampling;
        int SL = signal_1.samples.size();
        int bL = int(init.buffer_time*Fs);

        int START, STOP;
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
	
	//buffer offset
	double bt;
	if (ichunk == 0 && subchunk[0].start == 0)
	{
		bt = 0;
	}
	else
	{
		bt = init.buffer_time;  //effective buffer time
        
	}
	int br = ceil(bt);             //number of entire records (seconds)  in a buffer
	
	//-------------------------------------------------------------------------------------------------------
	//cycle on subchunks ------------------------------------------------------------------------------
	
	TimeTag aux_time_tag;
	for (int sub_iter=0; sub_iter<num_subchunks; sub_iter++)
	{
	
		// delta_t with respect to signal_1.T0=0
		double delta_t = double(fd.T0[0]) + double(( double(br)-bt)) + double(START)/Fs + (double(sub_iter)*double(subchunk_length)/Fs); //s	
		int delta_s = floor(delta_t);
               	double delta_p = (double) delta_t*pow(10,12) - double(floor(delta_t)*pow(10,12));
			
		//TimeTag aux_time_tag;
		
		//save timetag into monitor object
		if (subchunk[sub_iter].save_monitor[0])
		{
			aux_time_tag = time0;

			//sum with detla_t
			aux_time_tag.sum(delta_s, delta_p);
			
			//update time_tag
			monitoring[sub_iter].timetag_year = aux_time_tag.year;
			monitoring[sub_iter].timetag_doy = aux_time_tag.doy;
			monitoring[sub_iter].timetag_sod = aux_time_tag.sod;
			monitoring[sub_iter].timetag_pico = aux_time_tag.pico;
					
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


	

	return 0;
}
