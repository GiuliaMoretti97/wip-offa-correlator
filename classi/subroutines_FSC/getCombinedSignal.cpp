#include "correlator_utils.h"

int FSC::getCombinedSignal(int START, int STOP, DataFlow * data_flow_c)
{

        // ---- initial usefull variables ----------------------------------------------------------------------
	
	
	double Fs = signal_1.Fsampling;
        int SL = signal_1.samples.size();
        int bL = int(init.buffer_time*Fs);
        int process_length = STOP - START;
	int subchunk_length = int(init.corr_time*Fs);
	int num_subchunks = process_length/subchunk_length;
	int processed_records = ceil(double(process_length)/Fs);

	// ----- quantization info  --------------------------------------------------------------------------------------
	
	int nbits = init.sample_size_out;
	
	complex<double> sigma_c;
	standard_deviation(signal_c.samples, START, STOP, sigma_c);
	
	//-----------------------------------------------------------------------------------------------------
	
	
	vector<Record> record_c;
	record_c.resize(processed_records);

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
		int rec_end = min(rec_start + int(Fs), STOP);
		record_c[rec_iter].header.nsamples = rec_end - rec_start;
		
		// select record from signal_c.samples
		vector< complex<float> >  record_signal;
		record_signal.reserve(record_c[rec_iter].header.nsamples);
		for (int ind=rec_start; ind<rec_end; ind++)
		{
			record_signal.push_back(signal_c.samples[ind]);
		}
		

        	// quantize data
        	vector< complex<int> >  quantized_combined;
        	cmplxData_quantize(record_signal, sigma_c, nbits, quantized_combined);


		// pack record samples into 32bit words
		//cmplxData_packer(nbits, quantized_combined, record_c[rec_iter].data.samplesI);
		record_c[rec_iter].data.samples.reserve(2*record_c[rec_iter].header.nsamples);	
		for (int ind=0; ind<record_c[rec_iter].header.nsamples; ind++)
		{
			record_c[rec_iter].data.samples.push_back(int8_t(real(quantized_combined[ind])));
			record_c[rec_iter].data.samples.push_back(int8_t(imag(quantized_combined[ind])));
		}

		//printf(" rec_ind = %d, samples into data_flow_combined = %d \n", rec_iter, record_c[rec_iter].data.samplesI.size());
	}	


	data_flow_c->records = record_c; 	
	
	data_flow_c->chunk_header.nrecords = processed_records;
	data_flow_c->chunk_header.is_symbolstream = false;
	data_flow_c->chunk_header.carrier_offset = {};
	data_flow_c->chunk_header.carrier_rate = {};
	
	return 0;
}
