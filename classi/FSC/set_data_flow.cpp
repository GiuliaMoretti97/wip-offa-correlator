#include "module_FSC.h" 

int fs = 8000000;       //sampling frequency Hz
int secpc = 5;          //seconds per chunk


int main( )
{	
		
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
	
	//read dynamics poly
	vector<double> dt0, d0, d1, d2;
	read_dynamics(dyn_file, dt0, d0, d1, d2);
	int seconds = dt0.size();	//s
	double master_time = dt0[0];	//ora lo definisco qui poi vediamo dove metterlo
	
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

	int chunks = seconds/secpc;	//each chunk is of 5sec
	int spc = secpc*fs;		//samples per chunk
	
	printf(" ----- General Info -----");
	printf("sampling frequency = %d Hz \n", fs);
	printf("seconds = %d s\n", seconds);
	printf("seconds per chunk = %d s \n", secpc);
	printf("chunks = %d \n", chunks);
	printf("samples per chunk = %d \n", spc);
	printf("master time = %2.15e \n", master_time);

	//---------------------------------------- settings and init objects  -----------------------------------------------------------------------------
	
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
	ofstream monitor_file ("./monitor_file.txt");
	time_tag_1.precision(12);
	monitor_file.precision(12);

	// check output temporaneo (totale)
	outputFSC myOutFSC = {};

	//-------------------------------------- cycle con chunks -------------------------------------------------------------------------------
	for (int i=0; i<chunks; i++)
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
		chunk_header_1.s_n0 = 72; //dBHz
		chunk_header_1.es_n0 = {};

		ChunkHeader chunk_header_2;
		chunk_header_2.nrecords = 5;
		chunk_header_2.is_symbolstream = 0; //false
		chunk_header_2.istat = {}; ///
		chunk_header_2.sample_size = 3;
		chunk_header_2.sample_rate = fs; //8000000Hz
		chunk_header_2.carrier_offset = {};
		chunk_header_2.carrier_rate = {};
		chunk_header_2.s_n0 = 70; //dBHz
		chunk_header_2.es_n0 = {};

		ChunkHeader chunk_header_c;
		chunk_header_c.nrecords = 5;
		chunk_header_c.is_symbolstream = 0; //false
		chunk_header_c.istat = {}; ///
		chunk_header_c.sample_size = 3;
		chunk_header_c.sample_rate = fs; //8000000Hz
		chunk_header_c.carrier_offset = {};
		chunk_header_c.carrier_rate = {};
		chunk_header_c.s_n0 = {}; //dBHz
		chunk_header_2.es_n0 = {};

		
		//set number of records 
		Record record_1[chunk_header_1.nrecords];
		Record record_2[chunk_header_2.nrecords];
		Record record_c[chunk_header_c.nrecords];

		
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
			record_header_1.timetag0_sod = floor( dt0[record_start+rec_iter]- ((record_header_1.timetag0_doy-1)*sec_per_day)) ; //second of the day
			record_header_1.timetag0_pico = ((double) dt0[record_start+rec_iter] - record_header_1.timetag0_sod )/(pow(10,-12)); //picoseconds
			record_header_1.nsamples = fs;
			record_header_1.RFtoCHfreq = PLO_1[record_start+rec_iter][1];		//RF to CH dwc
			record_header_1.phase_polynomial[0] = 0;				//accumulated phase
			record_header_1.phase_polynomial[1] = PLO_1[record_start+rec_iter][0];	//coefficient c0
			record_header_1.phase_polynomial[2] = PLO_1[record_start+rec_iter][2];	//coefficient c1
			record_header_1.phase_polynomial[3] = PLO_1[record_start+rec_iter][3];	//coefficient c2
			record_header_1.phase_polynomial[4] = PLO_1[record_start+rec_iter][4];	//coefficient c3
			//record_header_1.dynamics_polynomial = {};
			record_header_1.demod_lock_status = {};
			
			RecordHeader record_header_2;
			record_header_2.timetag0_year = 2018;
			record_header_2.timetag0_doy = 1;
			record_header_2.timetag0_sod = record_header_1.timetag0_sod;
			record_header_2.timetag0_pico = record_header_1.timetag0_pico;
			record_header_2.nsamples = fs;						
			record_header_2.RFtoCHfreq = PLO_2[record_start+rec_iter][1]; 		//RF to CH dwc
			record_header_2.phase_polynomial[0] = 0;				//accumulated phase
			record_header_2.phase_polynomial[1] = PLO_2[record_start+rec_iter][0];	//coefficient c0
			record_header_2.phase_polynomial[2] = PLO_2[record_start+rec_iter][2]; 	//coefficient c1
			record_header_2.phase_polynomial[3] = PLO_2[record_start+rec_iter][3]; 	//coefficient c2
			record_header_2.phase_polynomial[4] = PLO_2[record_start+rec_iter][4]; 	//coefficient c3
			record_header_2.dynamics_polynomial[0] = d0[record_start+rec_iter];
			record_header_2.dynamics_polynomial[1] = d1[record_start+rec_iter];
			record_header_2.dynamics_polynomial[2] = d2[record_start+rec_iter];
			record_header_2.demod_lock_status = {};

			RecordHeader record_header_c;
			record_header_c.timetag0_year = 2018;
                        record_header_c.timetag0_doy = 1;
                        record_header_c.timetag0_sod = record_header_1.timetag0_sod;
                        record_header_c.timetag0_pico = record_header_1.timetag0_pico;
                        record_header_c.nsamples = fs;

			//printf("Record header fatti \n");

			record_1[rec_iter].data.samples = {};
			record_2[rec_iter].data.samples = {};
			record_c[rec_iter].data.samples = {};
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
				record_1[rec_iter].data.samples.push_back(float(i1[current_record*fs + ind]));
				record_1[rec_iter].data.samples.push_back(float(q1[current_record*fs + ind]));

				record_2[rec_iter].data.samples.push_back(float(i2[current_record*fs + ind]));
				record_2[rec_iter].data.samples.push_back(float(q2[current_record*fs + ind]));

			}

			//printf("Record data fatti \n");

			record_1[rec_iter].header = record_header_1;
			record_2[rec_iter].header = record_header_2;
			record_c[rec_iter].header = record_header_c;
			//record_1[rec_iter].data = record_data_1;
			//record_2[rec_iter].data = record_data_2;
			
			//printf("Record riempiti con header e data \n");
			
			//time_tag_1 << record_header_1.timetag0_year <<"    " <<record_header_1.timetag0_doy <<"    " <<record_header_1.timetag0_sod <<"     " <<record_header_1.timetag0_pico << "\n";
		}
		//-------------------------------------------------------------------------------------------------------------------------------------
		//creato un data_flow per ognuno dei due segnali di un numero di records definito
	
		//-----------------------------------------------------------------------------------------------------------------------------------

		DataFlow data_flow_1;
		DataFlow data_flow_2;
		DataFlow data_flow_c;
		//vector<MonitorObject> monitoring;
		//MonitorObject monitoring[num_subchunks];
		MonitorObject * monitoring;

		data_flow_1.records = record_1;	
		data_flow_2.records = record_2;	
		data_flow_c.records = record_c;
		data_flow_1.chunk_header = chunk_header_1;
		data_flow_2.chunk_header = chunk_header_2;
		data_flow_c.chunk_header = chunk_header_c;
		
		//FSC class update
		myFSC.ichunk = i;
		myFSC.signal_1.T0 = dt0[0] - master_time; //zero
		myFSC.signal_2.T0 = dt0[0] - master_time; //zero
			
		// ---------------------------------------------------- FSC RUN --------------------------------------------------------------------------
	
		printf("	- RUN CHUNK %d - 	\n", i);
		myFSC.RUN(data_flow_1, data_flow_2, data_flow_c, monitoring);

		// --------------------------------------------- update total output variable -----------------------------------------------------------
		
		//START and END in the chunk
        	int START, STOP;
		int process_length;
        	if (i == 0)
        	{
                	START = int(init.buffer_time*fs); //can not process first part
        	}
        	else
        	{
                	START = 0;
        	}
		STOP = myFSC.signal_1.samples.size() - int(init.buffer_time*fs);
		process_length = STOP - START;
		//combute subchunk length starting from the correlation time
		int minimum_subchunk = int(init.corr_time*fs);
		printf("START = %d, STOP = %d, process length = %d \n", START, STOP, process_length);
		printf("minimum subchunk length = %d \n", minimum_subchunk);
		//algoritmo da controllare
		while ((double(process_length)/double(minimum_subchunk)) - floor(double(process_length)/double(minimum_subchunk)) != 0)
		{
			minimum_subchunk++;
		}
		if (minimum_subchunk > process_length)
		{
			minimum_subchunk = process_length;
		}
        	int subchunk_length =  minimum_subchunk;
		int num_subchunks = process_length/subchunk_length;
		printf("subchunk_length = %d \n", subchunk_length);	
		printf("num_subchunks = %d \n", num_subchunks);	
		//fill the combined signal
		for (int samp=START; samp<STOP; samp++)
		{
			myOutFSC.combined_signal.push_back(myFSC.signal_c.samples[samp]);
		}
		

		cout<<"prova fuori tutto subchunk 1  -> " << monitoring[0].SNR_1  <<endl; 

		
		//fill the subchunk level output (from monitoring)
		for (int sub_iter=0; sub_iter<num_subchunks; sub_iter++)
		{

			
			myOutFSC.timetag.push_back(myFSC.fd.T0[0] + double(START)/fs + (double(sub_iter)*double(subchunk_length)/fs));
			myOutFSC.maxCorr.push_back(monitoring[sub_iter].maxcorr);
			myOutFSC.PhiRes.push_back(monitoring[sub_iter].res_phase);
			myOutFSC.TauRes.push_back(monitoring[sub_iter].res_delay);
			myOutFSC.SNR_1.push_back(monitoring[sub_iter].SNR_1);
			myOutFSC.SNR_2.push_back(monitoring[sub_iter].SNR_2);
			myOutFSC.SNR_C.push_back(monitoring[sub_iter].SNR_c);
			

		//monitor_file<<monitoring[sub_iter].timetag_pico  <<"          "<< monitoring[sub_iter].maxcorr <<"          " << monitoring[sub_iter].res_phase <<"          " <<monitoring[sub_iter].res_delay <<"          " <<monitoring[sub_iter].SNR_1 <<"          " <<monitoring[sub_iter].SNR_2 <<"          " <<monitoring[sub_iter].SNR_c <<"\n";

		}
		
		
		printf("................ END \n");


		

	}	
	
	
	//output files.bin	
	fstream timetag_file ("./output_files/timetag_file.bin", ios::out | ios::binary);	//s
	fstream maxcorr_file ("./output_files/maxcorr_file.bin",ios::out | ios::binary);	//
	fstream PhiRes_file ("./output_files/PhiRes_file.bin",ios::out | ios::binary);		//rad
	fstream TauRes_file ("./output_files/TauRes_file.bin",ios::out | ios::binary);		//s
	fstream SNR1_file ("./output_files/SNR1_file.bin",ios::out | ios::binary);		//dB
	fstream SNR2_file ("./output_files/SNR2_file.bin",ios::out | ios::binary);		//dB
	fstream SNRC_file ("./output_files/SNRC_file.bin",ios::out | ios::binary);		//dB
	
	timetag_file.write((char*)&myOutFSC.timetag[0], myOutFSC.timetag.size()*sizeof(myOutFSC.timetag) );
	maxcorr_file.write((char*)&myOutFSC.maxCorr[0], myOutFSC.maxCorr.size()*sizeof(myOutFSC.maxCorr) );
	PhiRes_file.write((char*)&myOutFSC.PhiRes[0], myOutFSC.PhiRes.size()*sizeof(myOutFSC.PhiRes) );
	TauRes_file.write((char*)&myOutFSC.TauRes[0], myOutFSC.TauRes.size()*sizeof(myOutFSC.TauRes) );
	SNR1_file.write((char*)&myOutFSC.SNR_1[0], myOutFSC.SNR_1.size()*sizeof(myOutFSC.SNR_1) );
	SNR2_file.write((char*)&myOutFSC.SNR_2[0], myOutFSC.SNR_2.size()*sizeof(myOutFSC.SNR_2) );
	SNRC_file.write((char*)&myOutFSC.SNR_C[0], myOutFSC.SNR_C.size()*sizeof(myOutFSC.SNR_C) );
	
	
	
	printf("Check outputs lenghts on all processed chunsk \n");
	printf("tot samples combined = %d \n", myOutFSC.combined_signal.size());
	printf("tot subchunks processed = %d \n", myOutFSC.maxCorr.size());
	


	monitor_file.close();

	return 0;

}	
