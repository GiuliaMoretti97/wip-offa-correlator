#include "correlator_utils.h"

// Method of SSC class
// 
// INPUT
// 	int START
// 	int STOP
// INPUT/OUTPUT
// 	MonitorObject * monitoring	pointer to a list of monitor obj / one for each subchunk		
//

int SSC::getMonitor(int START, int STOP, vector<MonitorObject> &monitoring)
{
	
	double SymRate = signal_1.symbol_rate;
        int SL = signal_1.samples.size();
        int bL = int(init.buffer_time*SymRate);

        int  subchunk_length, num_subchunks;

        int process_length = STOP - START;

	subchunk_organization(init.corr_time, SymRate, process_length, subchunk_length, num_subchunks);	
		
	//-------------------------------------------------------------------------------------------------------
	//cycle on subchunks ------------------------------------------------------------------------------
	
	monitoring = {};
	monitoring.reserve(num_subchunks);
	
	MonitorObject local_monitor;
	// cambiare get Monitor bene !!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!
	
	TimeTag aux_time_tag;
	for (int sub_iter=0; sub_iter<num_subchunks; sub_iter++)
	{
	
		// delta_t with respect to signal_1.T0=0
		double delta_t = double(fd.T0[0]) + double(signal_1.buffer_offset)/SymRate + double(START)/SymRate + (double(sub_iter)*double(subchunk_length)/SymRate); //s	
		int ind = subchunk[sub_iter].start + signal_1.buffer_offset;
		
		int record;
		record = get_record(ind, signal_1._framesize);
		
		//printf(" sub_iter = %d, ind = %d, record = %d \n", sub_iter, ind, record);

		int delta_s;
		double delta_p;
		get_times(delta_t, delta_s, delta_p);
			
		//TimeTag aux_time_tag;

		// save time_tag is always true
		bool save_time;
		for (int i=1; i<6; i++)
		{
			save_time += subchunk[sub_iter].save_monitor[i];
		}

		aux_time_tag = time0;
		//sum with detla_t
		aux_time_tag.sum(delta_s, delta_p);
		//update time_tag
					
		//save correlation info (maxcorr, res_phase, res_delay) into monitor object
		if ( save_time > 0)
		{	
			// time
			local_monitor.timetag_year = aux_time_tag.year;
			local_monitor.timetag_doy = aux_time_tag.doy;
			local_monitor.timetag_sod = aux_time_tag.sod;
			local_monitor.timetag_pico = aux_time_tag.pico;
			// corr info
			local_monitor.maxcorr = subchunk[sub_iter].maxcorr;
			local_monitor.res_delay = subchunk[sub_iter].delay_res;
			// snr info
			local_monitor.EsN0_1 = 10*log10(subchunk[sub_iter].EsN0_1);	//dB
			local_monitor.EsN0_2 = 10*log10(subchunk[sub_iter].EsN0_2);	//dB
			local_monitor.EsN0_c = 10*log10(subchunk[sub_iter].EsN0_c);	//dB
			
			// demod info
			for (int j=0; j<3; j++)
			{
				local_monitor.dem_lock_status[j] = signal_c.dem_lock_status[record][j];
			}
			monitoring.push_back(local_monitor);
		}		
	}
	
	return 0;
}
