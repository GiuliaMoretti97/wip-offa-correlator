#include "correlator_utils.h"

int FSC::getCombinedSignal(int START, int STOP, DataFlow * data_flow_c)
{

        // ---- initial usefull variables ----------------------------------------------------------------------
	
	
	double Fs = signal_1.Fsampling;
        int SL = signal_1.samples.size();
        int bL = int(init.buffer_time*Fs);

        int process_length = STOP - START;
	int subchunk_length, num_subchunks;

	subchunk_organization(init.corr_time, Fs, process_length, subchunk_length, num_subchunks);

	int processed_records = ceil(double(process_length)/Fs);

	// ----- quantization  --------------------------------------------------------------------------------------
	
	int nbits = init.sample_size_out;
	
	complex<double> sigma_c;
	standard_deviation(signal_c.samples, START, STOP, sigma_c);


        // quantize data
        vector< complex<int> >  quantized_combined;
	cmplxData_quantize(signal_c.samples, sigma_c, nbits, quantized_combnined);
	
	//-----------------------------------------------------------------------------------------------------
	
	
	Record * record_c = new Record[processed_records];
	
	TimeTag aux_time_tag; 
	
	for (int rec_iter=0; rec_iter<processed_records; rec_iter++)
	{
		//from signal_1.T0=0 to record
		double delta_t = double(fd.T0[0]) + double(signal_1.buffer_offset)/Fs + double(START)/Fs + double(rec_iter);
		
		int delta_s;
		double delta_p;
		get_times(delta_t, delta_s, delta_p);
		
		aux_time_tag = time0;
		aux_time_tag.sum(delta_s, delta_p);

		record_c[rec_iter].header.timetag0_year = aux_time_tag.year;
		record_c[rec_iter].header.timetag0_doy = aux_time_tag.doy;
		record_c[rec_iter].header.timetag0_sod = aux_time_tag.sod;
		record_c[rec_iter].header.timetag0_pico = aux_time_tag.pico;
		
		// record index into signal_c	
		int rec_start = START + rec_iter*Fs;
		int rec_end = min(rec_start + Fs, STOP);
		record_c[rec_iter].header.nsamples = rec_end - rec_start;
		
		// select record from quantized signal
		vector<int> record_signal;
		for (int ind=rec_start; ind<rec_end; ind++)
		{
			record_signal.push_back(quantized_combined[ind]);
		}
		
		// pack record samples into 32bit words
		cmplxData_packer(nbits, record_signal, record_c[rec_ind].data.samplesI)	
		
	}	


	data_flow_c->records = record_c; 	
	
	data_flow_c->chunk_header.nrecords = processed_records;
	data_flow_c->chunk_header.is_symbolstream = false;
	data_flow_c->chunk_header.istat = {};
	data_flow_c->chunk_header.sample_size = init.sample_size_out;
	data_flow_c->chunk_header.sample_rate = int(Fs);
	data_flow_c->chunk_header.carrier_offset = {};
	data_flow_c->chunk_header.carrier_rate = {};
	data_flow_c->chunk_header.s_n0 = signal_c.SNR;
	data_flow_c->chunk_header.es_n0 = {};
	
	return 0;
}
