#include "correlator_utils.h"

// Method of FSC class
// 
// INPUT
// TimeTag &TimeTag0		reference to TimeTag class, time zero of the first record of the first chunk
//
// INPUT/OUTPUT
// MonitorObject * monitoring	pointer to a list of monitor obj / one for each subchunk		
//

int FSC::getMonitor(int START, int STOP, vector<MonitorObject> &monitoring)
{
	
	double Fs = signal_1.Fsampling;
        int SL = signal_1.samples.size();
        int bL = int(init.buffer_time*Fs);
        int process_length = STOP - START;
	int subchunk_length = int(init.corr_time*Fs);
	int num_subchunks = process_length/subchunk_length;
		
	//-------------------------------------------------------------------------------------------------------
	//cycle on subchunks ------------------------------------------------------------------------------
	
	monitoring = {};
	monitoring.reserve(num_subchunks);

	TimeTag aux_time_tag;
	MonitorObject local_monitor;

	bool save_snr;

	for (int sub_iter=0; sub_iter<num_subchunks; sub_iter++)
	{
	
		local_monitor = {};

		// delta_t with respect to signal_1.T0=0
		double delta_t = double(fd.T0[0]) + double(signal_1.buffer_offset)/Fs + double(START)/Fs + (double(sub_iter)*double(subchunk_length)/Fs); //s	
					
		int delta_s;
		double delta_p;
		get_times(delta_t, delta_s, delta_p);
		//TimeTag aux_time_tag;
		aux_time_tag = time0;
		aux_time_tag.sum(delta_s, delta_p);

		// save snr condition
		if (subchunk[sub_iter].save_monitor[2] && init.weights_mode == Tool)
		{
			save_snr = true;
		}
		else
		{
			save_snr = false;
		}

		//save correlation info (maxcorr, res_phase, res_delay) into monitor object
		if (subchunk[sub_iter].save_monitor[1] && save_snr)
		{	

			// time	
			local_monitor.timetag_year = aux_time_tag.year;
			local_monitor.timetag_doy = aux_time_tag.doy;
			local_monitor.timetag_sod = aux_time_tag.sod;
			local_monitor.timetag_pico = aux_time_tag.pico;
			// corr info
			local_monitor.maxcorr = subchunk[sub_iter].maxcorr;
			local_monitor.res_phase = subchunk[sub_iter].phase_res;			//rad
			local_monitor.res_delay = subchunk[sub_iter].delay_res*pow(10.0,9.0); 	//ns
			// snr
			local_monitor.SNR_1 = 10*log10(subchunk[sub_iter].SNR_1);        //dB
			local_monitor.SNR_2 = 10*log10(subchunk[sub_iter].SNR_2);        //dB
			local_monitor.SNR_c = 10*log10(subchunk[sub_iter].SNR_c);        //dB
			
			std::cout << "\n\nPUSHED SNR! \n\n" << std::endl;
			std::cout << "SNR_1: " << local_monitor.SNR_1 << std::endl;
			std::cout << "SNR_2: " << local_monitor.SNR_2 << std::endl;
			std::cout << "SNR_c: " << local_monitor.SNR_c << std::endl;

			// save
			monitoring.push_back(local_monitor);
		}
		else if (subchunk[sub_iter].save_monitor[1] && !save_snr)
		{
			
			
			// time	
			local_monitor.timetag_year = aux_time_tag.year;
			local_monitor.timetag_doy = aux_time_tag.doy;
			local_monitor.timetag_sod = aux_time_tag.sod;
			local_monitor.timetag_pico = aux_time_tag.pico;
			// corr info
			local_monitor.maxcorr = subchunk[sub_iter].maxcorr;
			local_monitor.res_phase = subchunk[sub_iter].phase_res;
			local_monitor.res_delay = subchunk[sub_iter].delay_res*pow(10.0,9.0);
			// snr is Nan
			local_monitor.SNR_1 = std::numeric_limits<double>::quiet_NaN();
			local_monitor.SNR_2 = std::numeric_limits<double>::quiet_NaN();
			local_monitor.SNR_c = std::numeric_limits<double>::quiet_NaN();
			
			// save
			monitoring.push_back(local_monitor);

			
		}
		else if (!subchunk[sub_iter].save_monitor[1] && save_snr)
		{

			// time	
			local_monitor.timetag_year = aux_time_tag.year;
			local_monitor.timetag_doy = aux_time_tag.doy;
			local_monitor.timetag_sod = aux_time_tag.sod;
			local_monitor.timetag_pico = aux_time_tag.pico;
			// corr info is Nan
			local_monitor.maxcorr  = std::numeric_limits<double>::quiet_NaN();
			local_monitor.res_phase = std::numeric_limits<double>::quiet_NaN();
			local_monitor.res_delay = std::numeric_limits<double>::quiet_NaN();
			// save snr
			local_monitor.SNR_1 = 10*log10(subchunk[sub_iter].SNR_1);	//dB
			local_monitor.SNR_2 = 10*log10(subchunk[sub_iter].SNR_2);	//dB
			local_monitor.SNR_c = 10*log10(subchunk[sub_iter].SNR_c);	//dB
			std::cout << "\n\nPUSHED SNR! \n\n" << std::endl;
			std::cout << "SNR_1: " << local_monitor.SNR_1 << std::endl;
			std::cout << "SNR_2: " << local_monitor.SNR_2 << std::endl;
			std::cout << "SNR_c: " << local_monitor.SNR_c << std::endl;
			
			// save
			monitoring.push_back(local_monitor);


		}										 
		

		
	}


	

	return 0;
}
