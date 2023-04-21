#include "correlator_utils.h"
#include "../../ReadFilesFunc/read_utils.h"

int sym_rate = 8000000; //[sps]
int secpc = 5;		//records per chunk
int nbits = 2;

int main()
{
	//------------------------------------------------ reading input files --------------------------------------------------------------
	
	PATHS paths;
        ifstream input_path_file ("./input_path.txt");		//input temporanei
        read_input_path(input_path_file, paths);
	string path = "../../TESTREAL_INPUT/TESTREALDATA_60SEC/s1.bin"; //a caso 

        ifstream s1_file (paths.path_to_s1_file);
        ifstream s2_file (paths.path_to_s2_file);
        ifstream dyn_file (paths.path_to_dyn_file);

	ifstream s1 (path);
	ifstream s2 (path);
	
	vector<unsigned int> s1_packed;
	vector<unsigned int> s2_packed;
	read_32bit_packed(s1, s1_packed);
	read_32bit_packed(s2, s2_packed);
	int sym_per_word = 32/nbits;

	//read dynamics poly
        vector<double> dt0, d0, d1, d2;
        read_dynamics(dyn_file, dt0, d0, d1, d2);
        int seconds = dt0.size();       //s
        double master_time = dt0[0];    //ora lo definisco qui poi vediamo dove metterlo
					
	
	//-------------------------------------------------------------------------------------------------------------------------------------

	int chunks = seconds/secpc; 	//tot num of chunks 
	int spc = secpc*sym_rate; 	//symbols per chunk
	
	printf(" \n ----- General Info ----- \n");
        printf("Symbol Rate = %d sps \n", sym_rate);
        printf("seconds (records) = %d s\n", seconds);
        printf("seconds (records) per chunk = %d s \n", secpc);
        printf("chunks = %d \n", chunks);
        printf("symbols per chunk = %d \n", spc);
        printf("master time = %2.15e \n", master_time);	
	printf("nbits : %d , sym_per_word = %d \n", nbits, sym_per_word);	
	printf("32 bit words length = %d, %d \n", s1_packed.size(), s2_packed.size());
	//---------------------------------------- settings and init objects  -----------------------------------------------------------------------------	
	
	//settings (known)
        Settings settings;
        settings.tau_pre = 0;
        settings.w1_pre = 0.5;
        settings.w2_pre = 0.5;

	//InitObject
        InitObject init;
        init.sample_size_out = nbits; //
        init.mod_scheme = {};
        init.mod_idx = {};
        init.nominal_freq = {};
        init.sc_freq = {};
        init.sym_rate = 8000000;
        init.buffer_time = 1; //1sec
        init.corr_update_rate = 1; //1s
        init.corr_time = 0.05; //50ms
        init.corr_shift = 15;
        init.weight_update_rate = 1; //1s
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
	mySSC.time0.sod = floor(master_time);
	mySSC.time0.pico = master_time*pow(10,12) - floor(master_time)*pow(10,12);
	mySSC.time0.year_zero  = 2015;
	
		
        double Elapsed_time[chunks];
	cout << "1................................ \n";	
	int ns1 = 0;
	int ns2 = 0;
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
                chunk_header_1.sample_size = nbits;
                chunk_header_1.sample_rate = init.sym_rate; //8000000Hz
                chunk_header_1.carrier_offset = {};
                chunk_header_1.carrier_rate = {};
			
		//chunk header_2
                ChunkHeader chunk_header_2;
                chunk_header_2.nrecords = secpc;
                chunk_header_2.is_symbolstream = 1; //true
                chunk_header_2.istat = {}; ///
                chunk_header_2.sample_size = nbits;
                chunk_header_2.sample_rate = init.sym_rate; //8000000Hz
                chunk_header_2.carrier_offset = {};
                chunk_header_2.carrier_rate = {};

                //set number of records
		vector<Record> record_1;
		vector<Record> record_2;
		record_1.resize(chunk_header_1.nrecords);
		record_2.resize(chunk_header_2.nrecords);
	
		int record_start = i*chunk_header_1.nrecords;
                int record_end = record_start + chunk_header_1.nrecords;

		cout << "2.......................................\n";

		// ---------- cycle on reocrds -------------------------------------------------------------

		for (int rec_iter=0; rec_iter<chunk_header_1.nrecords; rec_iter++)
		{
			int current_record = record_start+rec_iter; //relative to dataset
			
			//record_header_1
			RecordHeader record_header_1;
			record_header_1.timetag0_year = 2018;
                        record_header_1.timetag0_doy = 1;
                        record_header_1.timetag0_sod = floor( dt0[record_start+rec_iter]- ((record_header_1.timetag0_doy-1)*24*3600)) ;
                        record_header_1.timetag0_pico = ((double) dt0[record_start+rec_iter] - record_header_1.timetag0_sod )/(pow(10,-12));
			record_header_1.nsamples = sym_rate;
			record_header_1.demod_lock_status[0] = 0; //carrier lock status 
			record_header_1.demod_lock_status[1] = 0; //subcarrier lock status
			record_header_1.demod_lock_status[2] = 0; //timing lock status
			record_header_1.carrier_level = {};
			record_header_1.quantization_factor = {};
			record_header_1.es_n0 = sqrt(2.0)/2.0;	//known from demodulator
			int word_1 = ceil( double(record_header_1.nsamples)/double(sym_per_word));
			int diff_1 = word_1*sym_per_word - record_header_1.nsamples;
			record_header_1.start_index = 0;
			record_header_1.end_index = sym_per_word - diff_1 - 1;	


			//record_header_2
			RecordHeader record_header_2;
			record_header_2.timetag0_year = 2018;
                        record_header_2.timetag0_doy = 1;
                        record_header_2.timetag0_sod = record_header_1.timetag0_sod;
                        record_header_2.timetag0_pico = record_header_1.timetag0_pico;
                        record_header_2.nsamples = sym_rate;
			record_header_2.dynamics_polynomial[0] = 0; //d0
			record_header_2.dynamics_polynomial[1] = 0; //d1
			record_header_2.dynamics_polynomial[2] = 0; //d2
			//record_header_2.dynamics_polynomial[0] = d0[record_start+rec_iter]; //d0
			//record_header_2.dynamics_polynomial[1] = d1[record_start+rec_iter]; //d1
			//record_header_2.dynamics_polynomial[2] = d2[record_start+rec_iter]; //d2
                        record_header_2.demod_lock_status[0] = 1; //carrier lock status
                        record_header_2.demod_lock_status[1] = 1; //subcarrier lock status
                        record_header_2.demod_lock_status[2] = 1; //timing lock status
                        record_header_2.carrier_level = {};
                        record_header_2.quantization_factor = {};
			record_header_2.es_n0 = sqrt(2.0)/2.0;	//known from demodulator
			int word_2 = ceil( double(record_header_2.nsamples)/double(sym_per_word));
			int diff_2 = word_2*sym_per_word - record_header_2.nsamples;
			record_header_2.start_index = 0;
			record_header_2.end_index = sym_per_word - diff_2 - 1;

			cout <<"3........................................................" <<ns1 <<", " <<ns2 <<endl;

			// data.samples (to be filled with symbol stream)
			record_1[rec_iter].data.samplesI.resize(word_1);
                	record_2[rec_iter].data.samplesI.resize(word_2);
			for (int ind = 0; ind<word_1; ind++)
                        {
				record_1[rec_iter].data.samplesI[ind] = (s1_packed[ns1 + ind]);
			}
			cout <<"4........................................................ " <<word_1 <<", " <<word_2 <<endl;
			for (int ind = 0; ind<word_2; ind++)
			{
                                record_2[rec_iter].data.samplesI[ind] = (s2_packed[ns2 + ind]);
			}

			cout <<"5........................................................\n";
			ns1 += word_1;
			ns2 += word_2;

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
		mySSC.signal_1.T0 = dt0[0] - master_time; //zero
		mySSC.signal_2.T0 = dt0[0] - master_time; //zero

		// -------------------- SSC RUN --------------------------------------------------------------

		printf(" *************** RUN CHUNK %d *************** \n", i);
		
		
                auto T1 = chrono::steady_clock::now();

                mySSC.RunCorrelation(data_flow_1, data_flow_2, data_flow_c, monitoring);

                auto T2 = chrono::steady_clock::now();

                auto elapsed_21 = std::chrono::duration_cast<std::chrono::microseconds>(T2- T1).count();

                Elapsed_time[i] = elapsed_21;

		printf("ELAPSED TIME: %.6f micros \n", double(elapsed_21));
	}
	
	printf(".......... END .......... \n");
	
	
	
	return 0;

}
