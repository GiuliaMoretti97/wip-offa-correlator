#include "correlator_utils.h"

int SSC::getCombinedSignal(DataFlow * data_flow_c)
{

        // ---- initial usefull variables ----------------------------------------------------------------------
	
	
	double SymRate = signal_1.symbol_rate;
        int SL = signal_1.samples.size();
        int bL = int(init.buffer_time*SymRate);

        int START, STOP;
        int  subchunk_length, num_subchunks;
	if (ichunk == 0)
	{
        	evaluate_START(fd, SymRate, bL, START);
	}
	else
	{
		START = 0;
	}
        STOP = SL - bL;
        int process_length = STOP - START;

	subchunk_organization(init.corr_time, SymRate, process_length, subchunk_length, num_subchunks);

	int processed_records = ceil(double(process_length)/SymRate);
	
	//buffer offset
	double bt = 0;
	if (ichunk == 0 && subchunk[0].start == 0)
	{
		bt = 0;
	}
	else
	{
		bt = init.buffer_time;   //effective buffer time
	}
        int br = ceil(bt);              //number of entire records (seconds)  in a buffer


	//-----------------------------------------------------------------------------------------------------
	
	
	Record * record_c = new Record[processed_records];
	
	TimeTag aux_time_tag; 
	
	for (int rec_iter=0; rec_iter<processed_records; rec_iter++)
	{
		//from signal_1.T0=0 to record
		double delta_t = double(fd.T0[0]) + double(( double(br)-bt)) + double(START)/SymRate + double(rec_iter);
		int delta_s;
               	double delta_p;	
		
		get_times(delta_t, delta_s, delta_p);

		aux_time_tag = time0;
		aux_time_tag.sum(delta_s, delta_p);

		record_c[rec_iter].header.timetag0_year = aux_time_tag.year;
		record_c[rec_iter].header.timetag0_doy = aux_time_tag.doy;
		record_c[rec_iter].header.timetag0_sod = aux_time_tag.sod;
		record_c[rec_iter].header.timetag0_pico = aux_time_tag.pico;
			
		int start = rec_iter*SymRate;
		int end = start + SymRate;
		if (end > process_length)
		{
			int end = process_length;
		}
		
		record_c[rec_iter].data.samplesI = {};
		for (int samp=0; samp<(end-start); samp++)
		{
			record_c[rec_iter].data.samplesI.push_back(signal_c.samples[samp+start+START]);
		}

		record_c[rec_iter].header.nsamples = record_c[rec_iter].data.samplesI.size();

		printf("RECORD COMBINED NUM SAMPLES ===== %d \n", record_c[rec_iter].header.nsamples);

	}	


	data_flow_c->records = record_c; 	
	
	data_flow_c->chunk_header.nrecords = processed_records;
	data_flow_c->chunk_header.is_symbolstream = {};
	data_flow_c->chunk_header.istat = {};
	data_flow_c->chunk_header.sample_size = {};
	data_flow_c->chunk_header.sample_rate = int(SymRate);
	data_flow_c->chunk_header.carrier_offset = {};
	data_flow_c->chunk_header.carrier_rate = {};
	data_flow_c->chunk_header.s_n0;
	data_flow_c->chunk_header.es_n0 = signal_c.EsN0;





	return 0;
}
