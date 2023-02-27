#include "module_FSC.h"

int FSC::getCombinedSignal(DataFlow * data_flow_c, TimeTag TimeTag0)
{

        // ---- initial usefull variables ----------------------------------------------------------------------
        int START, STOP;
	double Fs = signal_1.Fsampling;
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

	int processed_records = ceil(double(process_length)/Fs);

	
        double bt = init.buffer_time;  //effective buffer time
        int br = ceil(bt);              //number of entire records (seconds)  in a buffer


	//-----------------------------------------------------------------------------------------------------
	
	
	Record * record_c = new Record[processed_records];
	
	TimeTag aux_time_tag; 
	
	for (int rec_iter=0; rec_iter<processed_records; rec_iter++)
	{
		//from signal_1.T0=0 to record
		double delta_t = double(fd.T0[0]) + double(( double(br)-bt)) + double(START)/Fs + double(rec_iter);
		int delta_s = floor(delta_t);
               double delta_p = (double) delta_t*pow(10,12) - floor(delta_t)*pow(10,12);	

		aux_time_tag = TimeTag0;
		aux_time_tag.sum(delta_s, delta_p, 2015);

		record_c[rec_iter].header.timetag0_year = aux_time_tag.year;
		record_c[rec_iter].header.timetag0_doy = aux_time_tag.doy;
		record_c[rec_iter].header.timetag0_sod = aux_time_tag.sod;
		record_c[rec_iter].header.timetag0_pico = aux_time_tag.pico;
		
		record_c[rec_iter].header.nsamples = {};
		
		int start = rec_iter*Fs;
		int end = start + Fs;
		if (end > process_length)
		{
			int end = process_length;
		}

		for (int samp=0; samp<end; samp++)
		{
			record_c[rec_iter].data.samplesF.push_back(real(signal_c.samples[samp+start+START]));
			record_c[rec_iter].data.samplesF.push_back(imag(signal_c.samples[samp+start+START]));
		}

	}	


	data_flow_c->records = record_c; 	
	
	data_flow_c->chunk_header.nrecords = processed_records;
	data_flow_c->chunk_header.is_symbolstream = {};
	data_flow_c->chunk_header.istat = {};
	data_flow_c->chunk_header.sample_size = {};
	data_flow_c->chunk_header.sample_rate = int(Fs);
	data_flow_c->chunk_header.carrier_offset = {};
	data_flow_c->chunk_header.carrier_rate = {};
	data_flow_c->chunk_header.s_n0 = signal_c.SNR;
	data_flow_c->chunk_header.es_n0 = {};





	return 0;
}
