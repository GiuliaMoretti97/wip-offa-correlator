#include "correlator_utils.h"

int SSC::getCombinedSignal(int START, int STOP, DataFlow * data_flow_c)
{

        // ---- initial usefull variables ----------------------------------------------------------------------
	
	
	double SymRate = signal_1.symbol_rate;
        int SL = signal_1.samples.size();
        int bL = int(init.buffer_time*SymRate);

        int  subchunk_length, num_subchunks;
        
	int process_length = STOP - START;

	subchunk_organization(init.corr_time, SymRate, process_length, subchunk_length, num_subchunks);

	int processed_records = ceil(double(process_length)/SymRate);


	// ----- quantize ------------------------------------------------------------------------------------
	
	int nbits = init.sample_size_out;
	int sym_per_word = 32/nbits;

	double sigma_c;
	standard_deviation(signal_c.samples, START, STOP, sigma_c);

	//-----------------------------------------------------------------------------------------------------
	
	vector<Record> record_c;
	record_c.resize(processed_records);	
	
	TimeTag aux_time_tag; 
	for (int rec_iter=0; rec_iter<processed_records; rec_iter++)
	{
		//from signal_1.T0=0 to record
		double delta_t = double(fd.T0[0]) + double(signal_1.buffer_offset)/SymRate + double(START)/SymRate + double(rec_iter);
		int delta_s;
               	double delta_p;	
		
		get_times(delta_t, delta_s, delta_p);

		aux_time_tag = time0;
		aux_time_tag.sum(delta_s, delta_p);
		
		// RecordHeader

		//TimeTag
		record_c[rec_iter].header.timetag0_year = aux_time_tag.year;
		record_c[rec_iter].header.timetag0_doy = aux_time_tag.doy;
		record_c[rec_iter].header.timetag0_sod = aux_time_tag.sod;
		record_c[rec_iter].header.timetag0_pico = aux_time_tag.pico;
		
		int rec_start = START + rec_iter*SymRate;
		int rec_end = min(rec_start + int(SymRate), STOP);

		int sub_idx0 = rec_start/subchunk_length;
		int sub_idxL = rec_end/subchunk_length;
		
		record_c[rec_iter].header.nsamples = rec_end - rec_start;
		
		// faccio una media per es/n0
		record_c[rec_iter].header.es_n0 = 0.0;
		for (int j=sub_idx0; j<sub_idxL; j++)
		{
			record_c[rec_iter].header.es_n0 += subchunk[j].EsN0_c;

		}
		record_c[rec_iter].header.es_n0 = 10*log10(record_c[rec_iter].header.es_n0/double(sub_idxL-sub_idx0));
		
		// dem lock status
		for (int k=0; k<3; k++)
		{
			int recind;
			recind = min(rec_iter+1, int(signal_c.dem_lock_status.size()));
			record_c[rec_iter].header.demod_lock_status[k] = signal_c.dem_lock_status[recind][k]; 
		}
		printf("rec_iter = %d, sub_idx0 = %d, sub_idxL = %d", rec_iter, sub_idx0, sub_idxL);
		
		// record signal_c.sample stored
		record_c[rec_iter].data.samples = {};
		vector<float> record_signal;
		for (int ind=rec_start; ind<rec_end; ind++)
		{
			record_signal.push_back(signal_c.samples[ind]);
		}
	
		//EsN0

		
		// quantization
		vector<int> quantized_combined;	
        symbolData_quantize(record_signal, nbits, quantized_combined);
		record_c[rec_iter].data.samples.reserve(record_c[rec_iter].header.nsamples);
		for (int ind=0; ind<record_c[rec_iter].header.nsamples; ind++)
		{
			record_c[rec_iter].data.samples.push_back(int8_t(quantized_combined[ind]));
		}
		// packing
		//pack_function(nbits, record_c[rec_iter].data.samples, quantized_combined);

		// dem_lock_status
		for (int j=0; j<3; j++)
		{
			record_c[rec_iter].header.demod_lock_status[j] = signal_c.dem_lock_status[rec_iter][j];
		}
		
		int words = record_c[rec_iter].data.samples.size();
		int diff = sym_per_word*words - record_c[rec_iter].header.nsamples;
		record_c[rec_iter].header.start_index = 0;
		record_c[rec_iter].header.end_index = sym_per_word - diff - 1;

		printf("number of samples = %d \n", record_c[rec_iter].header.nsamples);
		printf(" rec_iter = %d , combined size = %d \n", rec_iter, record_c[rec_iter].data.samples.size());

	}	


	data_flow_c->records = record_c; 	
	
	data_flow_c->chunk_header.nrecords = processed_records;
	data_flow_c->chunk_header.is_symbolstream = true;
	data_flow_c->chunk_header.carrier_offset = {};
	data_flow_c->chunk_header.carrier_rate = {};
	//data_flow_c->chunk_header.es_n0 = signal_c.EsN0;





	return 0;
}
