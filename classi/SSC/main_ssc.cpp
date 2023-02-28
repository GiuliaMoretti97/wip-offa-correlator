#include "module_SSC.h"

int main()
{
	int chunks = 1; //?
	int secpc = 1; //?

	// ---------- settings and init object --------------------
	
	//settings (known)
        Settings settings;
        settings.tau_pre = 0;
        settings.w1_pre = 0.5;
        settings.w2_pre = 0.5;

	//InitObject
        InitObject init;
        init.sample_size_out = {}; //
        init.mod_scheme = {};
        init.mod_idx = {};
        init.nominal_freq = {};
        init.sc_freq = {};
        init.sym_rate = {};
        init.buffer_time = 1; //1sec
        init.corr_update_rate = 0.05; //50ms
        init.corr_time = 0.05; //50ms
        init.corr_shift = 15;
        init.weight_update_rate = 1; //1sec
        init.ASM_correlation = {};
        init.filter_bandwidth = {};
        init.initial_offset = {};
        init.acquisition_bw = {};
        init.tracking_bw = {};
        init.coding_scheme = {};
        init.n_iterations = {};
		
	//SSC inizialization
	SSC mySSC;
	mySSC.ichunk = {};
	mySSC.signal_1 = {};
	mySSC.signal_2 = {};
	mySSC.buffer_1 = {};
	mySSC.buffer_2 = {};
	mySSC.fd = {};
	mySSC.fd_buffer = {};
	mySSC.init = init;
	mySSC.set = settings;
	mySSC.time0.year = 2018;
	mySSC.time0.doy = 1;
	mySSC.time0.sod = 0;
	mySSC.time0.pico = 0;
	

	// ---------- cycle on chunks ------------------------------------------------------------------------------
	// ---------------------------------------------------------------------------------------------------------
	
	for (int i=0; i<chunks; i++)
	{
		//Input inizialization
        	DataFlow data_flow_1;
        	DataFlow data_flow_2;

	        //Output inizialization
        	DataFlow data_flow_c;
        	MonitorObject * monitoring;

		//chunk header_1
                ChunkHeader chunk_header_1;
                chunk_header_1.nrecords = secpc;
                chunk_header_1.is_symbolstream = 1; //true
                chunk_header_1.istat = {}; ///
                chunk_header_1.sample_size = {};
                chunk_header_1.sample_rate = {}; //8000000Hz
                chunk_header_1.carrier_offset = {};
                chunk_header_1.carrier_rate = {};
                chunk_header_1.s_n0 = {}; //dBHz
                chunk_header_1.es_n0 = {};
			
		//chunk header_2
                ChunkHeader chunk_header_2;
                chunk_header_2.nrecords = secpc;
                chunk_header_2.is_symbolstream = 1; //true
                chunk_header_2.istat = {}; ///
                chunk_header_2.sample_size = {};
                chunk_header_2.sample_rate = {}; //8000000Hz
                chunk_header_2.carrier_offset = {};
                chunk_header_2.carrier_rate = {};
                chunk_header_2.s_n0 = {}; //dBHz
                chunk_header_2.es_n0 = {};

                //set number of records
                Record record_1[chunk_header_1.nrecords];
                Record record_2[chunk_header_2.nrecords];
		
		int record_start = i*chunk_header_1.nrecords;
                int record_end = record_start + chunk_header_1.nrecords;

		// ---------- cycle on reocrds -------------------------------------------------------------

		for (int rec_iter=0; rec_iter<chunk_header_1.nrecords; rec_iter++)
		{
			int current_record = record_start+rec_iter; //relative to dataset
			
			//record_header_1
			RecordHeader record_header_1;
			record_header_1.timetag0_year = 2018;
                        record_header_1.timetag0_doy = 1;
                        record_header_1.timetag0_sod = {} ;
                        record_header_1.timetag0_pico = {};
			record_header_1.nsamples = {};
			record_header_1.demod_lock_status[0] = 0; //carrier lock status 
			record_header_1.demod_lock_status[1] = 0; //subcarrier lock status
			record_header_1.demod_lock_status[2] = 0; //timing lock status
			record_header_1.carrier_level = {};
			record_header_1.quantization_factor = {};

			//record_header_2
			RecordHeader record_header_2;
			record_header_2.timetag0_year = 2018;
                        record_header_2.timetag0_doy = 1;
                        record_header_2.timetag0_sod = {} ;
                        record_header_2.timetag0_pico = {};
                        record_header_2.nsamples = {};
			record_header_2.dynamics_polynomial[0] = 0.0; //d0
			record_header_2.dynamics_polynomial[1] = 0.0; //d1
			record_header_2.dynamics_polynomial[2] = 0.0; //d2
                        record_header_2.demod_lock_status[0] = 0; //carrier lock status
                        record_header_2.demod_lock_status[1] = 0; //subcarrier lock status
                        record_header_2.demod_lock_status[2] = 0; //timing lock status
                        record_header_2.carrier_level = {};
                        record_header_2.quantization_factor = {};
			
			// data.samples (to be filled with symbol stream)
			record_1[rec_iter].data.samplesI = {};
                	record_2[rec_iter].data.samplesI = {};

			record_1[rec_iter].header = record_header_1;
			record_2[rec_iter].header = record_header_2;
		
		}

		// -------------------------------------------------------------------------------------------

		data_flow_1.records = record_1;
                data_flow_2.records = record_2;

		data_flow_1.chunk_header = chunk_header_1;
                data_flow_2.chunk_header = chunk_header_2;
		
		//mySSC update
		mySSC.ichunk = i;
		mySSC.signal_1.T0 = 0;
		mySSC.signal_2.T0 = 0;

		// -------------------- SSC RUN --------------------------------------------------------------

		printf(" *************** RUN CHUNK %d *************** \n", i);
		
		
                //auto T1 = chrono::steady_clock::now();

                mySSC.RunCorrelation(data_flow_1, data_flow_2, data_flow_c, monitoring);

                //auto T2 = chrono::steady_clock::now();

                //auto elapsed_21 = std::chrono::duration_cast<std::chrono::microseconds>(T2- T1).count();

                //Elapsed_time[i] = elapsed_21;
	}
	
	printf(".......... END .......... \n");

	return 0;

}
