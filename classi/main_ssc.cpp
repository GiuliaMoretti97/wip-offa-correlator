//#pragma once
#include "ssc_utils.h"
#include "read_utils.h"

int main()
{
	//------------------------------------------------ reading input files --------------------------------------------------------------
	
    	ifstream s1_file ("/home/giulia/correlatore_nuovo/classi/input/signal_1.txt");
    	ifstream s2_file ("/home/giulia/correlatore_nuovo/classi/input/signal_2.txt");
    	ifstream dyn_file ("/home/giulia/correlatore_nuovo/TESTSIM4MHz/dynamics");
	FILE * out_1;
	FILE * out_2;
	FILE * out_3;
	FILE * out_4;
	out_1 = fopen("./output/ssc_monitor.txt","w");	
	out_2 = fopen("./output/ssc_signals.txt","w");	
	out_3 = fopen("./output/ssc_combined.txt","w");	
	out_4 = fopen("./output/ssc_debug.txt","w");	
	
	// read symbols (not valid)
	vector<int> s1;
	vector<int> s2;
	read_vector(s1_file, s1);
	read_vector(s2_file, s2);
	
	//read dynamics poly
    	vector<double> dt0, d0, d1, d2;
    	read_dynamics(dyn_file, dt0, d0, d1, d2);
    	int seconds = dt0.size();       //s
    	double master_time = dt0[0];    //ora lo definisco qui poi vediamo dove metterlo
		
	//---------------------------------------- settings and init objects  -----------------------------------------------------------------------------	
	
	//settings (known)
    	Settings_SSC settings;

	//InitObject
    	InitObject init;
	init.weights_mode = {};			//not defined
    	init.mod_scheme = {};			//input
    	init.mod_idx = {};			//input
    	init.sc_freq = {};			//input
    	init.sym_rate = 1000;			//input 
	init.sampling_rate = 2000000;		//input
	init.sample_size = 3;			//input
	init.time_tag0 = {};			//input
	init.total_time_span = 100;		//input
	init.time_span = 10;			//input 
    	init.buffer_time = 1; 			//1sec	
	init.corr_update_rate = 2; 		//input
	init.corr_time = 2; 			//input
    	init.corr_shift = 10;			//input
    	init.weight_update_rate = 5; 		//input
    	init.filter_bandwidth = {};		//
    	init.acquisition_bw = {};		//
    	init.tracking_bw = {};			//
    	init.coding_scheme = {};		//
    	init.n_iterations = {};			//
	init.single_station = false;

	//SSC inizialization
	SSC mySSC;
	mySSC.ichunk = 0;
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
	mySSC.time0.sod = floor(master_time);
	mySSC.time0.pico = master_time*pow(10,12) - floor(master_time)*pow(10,12);
	mySSC.time0.year_zero  = 2015;
	int chunks;	
	chunks = (init.total_time_span - init.time_span - 3)/init.time_span + 1;
	printf("TOTAL NUMBER OF CHUNKS: %d \n", chunks);

	// ---------- cycle on chunks ------------------------------------------------------------------------------
	// ---------------------------------------------------------------------------------------------------------
	
	int ts = init.time_span;
	
	//Input inizialization
        DataFlow data_flow_1;
        DataFlow data_flow_2;

	//Output inizialization
        DataFlow data_flow_c;
        vector<MonitorObject> monitoring;
	
	for (int i=0; i<chunks; i++)
	{
		
		if (mySSC.ichunk == 0) 
			init.time_span = ts + 2;
		else	init.time_span = ts;


		
        	DataFlow data_flow_c;
        	
		data_flow_1.chunk_header.nrecords = init.time_span;
        	data_flow_1.chunk_header.is_symbolstream = true; //true
        	data_flow_1.chunk_header.carrier_offset = {};
        	data_flow_1.chunk_header.carrier_rate = {}; 
        	data_flow_1.chunk_header.nBitQ_in = init.sample_size;
        	data_flow_1.chunk_header.nBitQ_out = init.sample_size;
		
        	data_flow_2.chunk_header.nrecords = init.time_span;
        	data_flow_2.chunk_header.is_symbolstream = true; //true
        	data_flow_2.chunk_header.carrier_offset = {};
        	data_flow_2.chunk_header.carrier_rate = {};
		data_flow_2.chunk_header.nBitQ_in = init.sample_size;
        	data_flow_2.chunk_header.nBitQ_out = init.sample_size;
        	
		//set number of records
		data_flow_1.records.resize(data_flow_1.chunk_header.nrecords);
		data_flow_2.records.resize(data_flow_2.chunk_header.nrecords);
	
		int record_start = i*data_flow_1.chunk_header.nrecords;
        	int record_end = record_start + data_flow_1.chunk_header.nrecords;


		// ---------- cycle on reocrds -------------------------------------------------------------

		for (int rec_iter=0; rec_iter<init.time_span; rec_iter++)
		{
			

			int current_record = record_start+rec_iter; //relative to dataset
			
			data_flow_1.records[rec_iter].header.timetag0_year = 2018;
            		data_flow_1.records[rec_iter].header.timetag0_doy = 1;
            		data_flow_1.records[rec_iter].header.timetag0_sod = floor( dt0[record_start+rec_iter]- ((1-1)*24*3600)) ;
            		data_flow_1.records[rec_iter].header.timetag0_pico = ((double) dt0[record_start+rec_iter] - data_flow_1.records[rec_iter].header.timetag0_sod)/(pow(10,-12));
			data_flow_1.records[rec_iter].header.nsamples = init.sym_rate;
			data_flow_1.records[rec_iter].header.demod_lock_status[0] = 0; //carrier lock status 
			data_flow_1.records[rec_iter].header.demod_lock_status[1] = 0; //subcarrier lock status
			data_flow_1.records[rec_iter].header.demod_lock_status[2] = 0; //timing lock status
			data_flow_1.records[rec_iter].header.carrier_level = {};
			data_flow_1.records[rec_iter].header.quantization_factor = 1;
			data_flow_1.records[rec_iter].header.es_n0 = 10*log10(6.0);	//dB //known from demodulator
			data_flow_1.records[rec_iter].header.start_index = {};
			data_flow_1.records[rec_iter].header.end_index = {};		

			data_flow_2.records[rec_iter].header.timetag0_year = 2018;
            		data_flow_2.records[rec_iter].header.timetag0_doy = 1;
            		data_flow_2.records[rec_iter].header.timetag0_sod = data_flow_1.records[rec_iter].header.timetag0_sod;
            		data_flow_2.records[rec_iter].header.timetag0_pico = data_flow_1.records[rec_iter].header.timetag0_pico;
            		data_flow_2.records[rec_iter].header.nsamples = init.sym_rate;
			data_flow_2.records[rec_iter].header.dynamics_polynomial[0] = d0[record_start+rec_iter]; //d0
			data_flow_2.records[rec_iter].header.dynamics_polynomial[1] = d1[record_start+rec_iter]; //d1
			data_flow_2.records[rec_iter].header.dynamics_polynomial[2] = d2[record_start+rec_iter]; //d2
            		data_flow_2.records[rec_iter].header.demod_lock_status[0] = 1; //carrier lock status
            		data_flow_2.records[rec_iter].header.demod_lock_status[1] = 1; //subcarrier lock status
            		data_flow_2.records[rec_iter].header.demod_lock_status[2] = 1; //timing lock status
            		data_flow_2.records[rec_iter].header.carrier_level = {};
            		data_flow_2.records[rec_iter].header.quantization_factor = 1;
			data_flow_2.records[rec_iter].header.es_n0 = 10*log10(6.0); // dB //known from demodulator
			data_flow_2.records[rec_iter].header.start_index = {};
			data_flow_2.records[rec_iter].header.end_index = {}; 
			
			// data.samples (to be filled with symbol stream)
			int ns_1 = data_flow_1.records[rec_iter].header.nsamples;
			int ns_2 = data_flow_2.records[rec_iter].header.nsamples;
			data_flow_1.records[rec_iter].data.samples.resize(ns_1);
			data_flow_2.records[rec_iter].data.samples.resize(ns_2);
			for (int ind = 0; ind<ns_1; ind++)
            		{
				data_flow_1.records[rec_iter].data.samples[ind] = s1[current_record*ns_1 + ind];
			}
			
			for (int ind = 0; ind<ns_2; ind++)
			{

				data_flow_2.records[rec_iter].data.samples[ind] = s2[current_record*ns_2 + ind];
			}


		
		}

		// -------------------------------------------------------------------------------------------	
		//mySSC update
		// -------------------- SSC RUN --------------------------------------------------------------

		printf(" *************** RUN CHUNK %d *************** \n", i);
		
        	auto T1 = chrono::steady_clock::now();

        	mySSC.RunCorrelation(data_flow_1, data_flow_2, data_flow_c, monitoring);

        	auto T2 = chrono::steady_clock::now();

        	auto elapsed_21 = std::chrono::duration_cast<std::chrono::microseconds>(T2- T1).count();

		printf("ELAPSED TIME: %.6f micros \n", double(elapsed_21));


		// print signals
		for (int ind=0; ind<mySSC.signal_1.samples.size(); ind++)
		{			
			fprintf(out_4, "%-f\t\t%f\t\t%f\n", mySSC.signal_1.samples[ind],  mySSC.signal_2.samples[ind],  mySSC.signal_c.samples[ind]);
		}

		// print monitor output
		for (int ind=0; ind<monitoring.size(); ind++)
		{
		
			fprintf(out_1, "%-d\t%d\t%d\t%d\t\t%3.6f\t\t%3.4e\t\t%3.4e\t\t%3.4f\t\t%3.4f\t\t%3.4f\n", ind, monitoring[ind].timetag_year, monitoring[ind].timetag_doy, monitoring[ind].timetag_sod, monitoring[ind].timetag_pico, monitoring[ind].maxcorr, monitoring[ind].res_delay, monitoring[ind].EsN0_1, monitoring[ind].EsN0_2, monitoring[ind].EsN0_c);
		}

		// print signals in output
		for (int rec=0; rec<data_flow_1.records.size(); rec++)
		{
			for (int ind=0; ind<data_flow_1.records[rec].data.samples.size(); ind++)
			{
				fprintf(out_2, "%-d\t\t%d\n", data_flow_1.records[rec].data.samples[ind], data_flow_2.records[rec].data.samples[ind]);
			}
		}

		// print signals in output
		for (int rec=0; rec<data_flow_c.records.size(); rec++)
		{
			for (int ind=0; ind<data_flow_c.records[rec].data.samples.size(); ind++)
			{
				fprintf(out_3, "%-d\n", data_flow_c.records[rec].data.samples[ind]);
			}
		}

	}

	
		printf(".......... END .......... \n");
	

	
	
	return 0;

}
