#include "module_FSC.h"
int nthreads;

int main( int argc, char* argv[]  )
{	
	//OpenMP
	nthreads = atoi(argv[1]);
        omp_set_num_threads(nthreads);

	
	int fs = 8000000; //sampling frequency Hz
	int secpc = 5; //seconds per chunk
	//------------------------------------------------ reading input files -------------------------------------------------------------- 
	PATHS paths;
	ifstream input_path_file ("./input_path.txt");	
	read_input_path(input_path_file, paths);
	
	ifstream i1_file (paths.path_to_i1_file);
	ifstream q1_file (paths.path_to_q1_file);
	ifstream i2_file (paths.path_to_i2_file);
	ifstream q2_file (paths.path_to_q2_file);
	ifstream dyn_file (paths.path_to_dyn_file);
	ifstream phi1_file (paths.path_to_phi1_file);
	ifstream phi2_file (paths.path_to_phi2_file);
	ifstream pf_file (paths.path_to_pf_file);
	
	//read all samples 
	vector<int> i1, i2, q1, q2;
	read_2byte_vect(i1_file, i1);	
	read_2byte_vect(i2_file, i2);	
	read_2byte_vect(q1_file, q1);	
	read_2byte_vect(q2_file, q2);
	printf("i1 total samples = %d \n", i1.size());
	//read dynamics poly
	vector<double> dt0, d0, d1, d2;
	read_dynamics(dyn_file, dt0, d0, d1, d2);
	int seconds = dt0.size(); //s
	double master_time = dt0[0]; //ora lo definisco qui poi vediamo dove metterlo
	//read phase poly
	vector< vector<double> > PLO_1(seconds);
	vector< vector<double> > PLO_2(seconds);
	vector<double> LOt0_1;
	vector<double> LOt0_2;
	read_phase(phi1_file, LOt0_1, PLO_1);
	read_phase(phi2_file, LOt0_2, PLO_2);
	//read polyphase filter matrix
	vector<float> Fvec;
	read_polyphase_filter_matrix(pf_file, Fvec);

	//-------------------------------------------------------------------------------------------------------------------------------------

	int chunks = seconds/secpc; //each chunk is of 5sec
	int spc = secpc*fs; //samples per chunk
	printf("sampling frequency = %d Hz \n", fs);
	printf("seconds = %d \n", seconds);
	printf("secpc = %d \n", secpc);
	printf("chunks = %d \n", chunks);
	printf("spc = %d \n", spc);

	//---------------------------------------- settings and init  -----------------------------------------------------------------------------
	//settings (known)	
	Settings settings;
	settings.C_polyphase = Fvec;
	settings.tau_pre = 0;
	settings.phi_pre = 0;		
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
	init.corr_update_rate = 0.05;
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
	
	//init FSC
	FSC myFSC;
	myFSC.type = standard;
       	myFSC.ichunk = {};
	myFSC.signal_1 = {};	
	myFSC.signal_2 = {};
	myFSC.buffer_1 = {};
	myFSC.buffer_2 = {};
	myFSC.fd = {};
	myFSC.fd_buffer = {};	
	myFSC.init = init;
	myFSC.set = settings;
	
	
	
	ofstream time_tag_1 ("./time_tag_1.txt");
	time_tag_1.precision(12);

	
	//-------------------------------------- cycle con chunks -------------------------------------------------------------------------------
	for (int i=0; i<3; i++)
	{
		
		//chunk header 
		ChunkHeader chunk_header_1;
		chunk_header_1.nrecords = 5;
		chunk_header_1.is_symbolstream = 0; //false
		chunk_header_1.istat = {}; ///
		chunk_header_1.sample_size = 3;
		chunk_header_1.sample_rate = fs; //8000000Hz
		chunk_header_1.carrier_offset = {};
		chunk_header_1.carrier_rate = {};
		chunk_header_1.s_n0 = {};
		double N01= pow(10, -65.71853736/10);
		chunk_header_1.es_n0 = {};

		ChunkHeader chunk_header_2;
		chunk_header_2.nrecords = 5;
		chunk_header_2.is_symbolstream = 0; //false
		chunk_header_2.istat = {}; ///
		chunk_header_2.sample_size = 3;
		chunk_header_2.sample_rate = fs; //8000000Hz
		chunk_header_2.carrier_offset = {};
		chunk_header_2.carrier_rate = {};
		chunk_header_2.s_n0 = {};
		chunk_header_2.es_n0 = {};
		
		//set number of records 
		Record record_1[chunk_header_1.nrecords];
		Record record_2[chunk_header_2.nrecords];
		
		int record_start = i*chunk_header_1.nrecords;
		int record_end = record_start + chunk_header_1.nrecords;
		
		//cycle on records ----------------------------------------------------------------------------------------------------------------------------------
		for (int rec_iter = 0; rec_iter < chunk_header_1.nrecords; rec_iter++)
		{
			int current_record = record_start+rec_iter; //relative to dataset
			//record header
			RecordHeader record_header_1;
			record_header_1.timetag0_year = 2018; //year
			record_header_1.timetag0_doy = 1; //day of the year
			record_header_1.timetag0_sod = floor( dt0[record_start+rec_iter]- ((record_header_1.timetag0_doy-1)*sec_per_day)) ; //second of the year
			record_header_1.timetag0_pico = ((double) dt0[record_start+rec_iter] - record_header_1.timetag0_sod )/(pow(10,-12)); //picoseconds
			record_header_1.nsamples = fs;
			record_header_1.RFtoCHfreq = PLO_1[record_start+rec_iter][1]; //RF to CH dwc
			record_header_1.phase_polynomial[0] = 0; //accumulated phase
			record_header_1.phase_polynomial[1] = PLO_1[record_start+rec_iter][0]; //coefficient c0
			record_header_1.phase_polynomial[2] = PLO_1[record_start+rec_iter][2]; //coefficient c1
			record_header_1.phase_polynomial[3] = PLO_1[record_start+rec_iter][3]; //coefficient c2
			record_header_1.phase_polynomial[4] = PLO_1[record_start+rec_iter][4]; //coefficient c3
			//record_header_2.dynamics_polynomial = {0,0,0};
			record_header_1.demod_lock_status = {};
			
			RecordHeader record_header_2;
			record_header_2.timetag0_year = 2018;
			record_header_2.timetag0_doy = 1;
			record_header_2.timetag0_sod = record_header_1.timetag0_sod;
			record_header_2.timetag0_pico = record_header_1.timetag0_pico;
			record_header_2.nsamples = fs;
			record_header_2.RFtoCHfreq = PLO_2[record_start+rec_iter][1]; 
			record_header_2.phase_polynomial[0] = 0; //accumulated phase
			record_header_2.phase_polynomial[1] = PLO_2[record_start+rec_iter][0]; //coefficient c0
			record_header_2.phase_polynomial[2] = PLO_2[record_start+rec_iter][2]; //coefficient c1
			record_header_2.phase_polynomial[3] = PLO_2[record_start+rec_iter][3]; //coefficient c2
			record_header_2.phase_polynomial[4] = PLO_2[record_start+rec_iter][4]; //coefficient c3
			record_header_2.dynamics_polynomial[0] = d0[record_start+rec_iter];
			record_header_2.dynamics_polynomial[1] = d1[record_start+rec_iter];
			record_header_2.dynamics_polynomial[2] = d2[record_start+rec_iter];
			record_header_2.demod_lock_status = {};

			//printf("Record header fatti \n");

			record_1[rec_iter].data.samples = {};
			record_2[rec_iter].data.samples = {};
			//RecordData record_data_1;
			//RecordData record_data_2;
			for (int ind = 0; ind<fs; ind++)
			{	
				/*
				record_data_1.samples.push_back(i1[current_record*fs + ind]);
				record_data_1.samples.push_back(q1[current_record*fs + ind]);
				record_data_2.samples.push_back(i2[current_record*fs + ind]);
				record_data_2.samples.push_back(q2[current_record*fs + ind]);
				*/
				
				// sample = (i&q) 
				 record_1[rec_iter].data.samples.push_back(i1[current_record*fs + ind]);
				 record_1[rec_iter].data.samples.push_back(q1[current_record*fs + ind]);

				 record_2[rec_iter].data.samples.push_back(i2[current_record*fs + ind]);
				 record_2[rec_iter].data.samples.push_back(q2[current_record*fs + ind]);

			}

			//printf("Record data fatti \n");

			record_1[rec_iter].header = record_header_1;
			record_2[rec_iter].header = record_header_2;
			//record_1[rec_iter].data = record_data_1;
			//record_2[rec_iter].data = record_data_2;
			
			//printf("Record riempiti con header e data \n");
			//

			//FD fd;
			//fd.T0.push_back(dt0[current_record]);
			//fd.polynomial.push_back(  )

			//time_tag_1 << record_header_1.timetag0_year <<"    " <<record_header_1.timetag0_doy <<"    " <<record_header_1.timetag0_sod <<"     " <<record_header_1.timetag0_pico << "\n";
		}
		//-------------------------------------------------------------------------------------------------------------------------------------
		//creato un data_flow per ognuno dei due segnali di un numero di records definito

		DataFlow data_flow_1;
		DataFlow data_flow_2;
		data_flow_1.records = record_1;	
		data_flow_2.records = record_2;	
		data_flow_1.chunk_header = chunk_header_1;
		data_flow_2.chunk_header = chunk_header_2;
		
		//FSC class update
		myFSC.ichunk = i;
		myFSC.set = settings;


		printf("	- RUN CHUNK %d - 	\n", i);
		myFSC.RUN(data_flow_1, data_flow_2);	



		//printf("chunk = %d, Data flow riempiti, prova dimensione = %d", i, data_flow_1.records[0].data.samples.size());

	}	

	
	
	return 0;

}	
