//#include "module_FSC.h" 
#include "correlator_utils.h"
#include "../../ReadFilesFunc/read_utils.h"

int fs = 8000000;       //sampling frequency Hz
int secpc = 5;          //seconds per chunk
int nbits = 2;

int main()
{	
		
	//------------------------------------------------ reading input files -------------------------------------------------------------- 
	
	PATHS paths;
	ifstream input_path_file ("./input_path.txt");	
	read_input_path(input_path_file, paths);
	string path_to_s1 = "../../TESTREAL_INPUT/TESTREALDATA_60SEC/s1.bin";	
	string path_to_s2 = "../../TESTREAL_INPUT/TESTREALDATA_60SEC/s2.bin";	

	ifstream i1_file (paths.path_to_i1_file);
	ifstream q1_file (paths.path_to_q1_file);
	ifstream i2_file (paths.path_to_i2_file);
	ifstream q2_file (paths.path_to_q2_file);
	ifstream dyn_file (paths.path_to_dyn_file);
	ifstream phi1_file (paths.path_to_phi1_file);
	ifstream phi2_file (paths.path_to_phi2_file);
	ifstream pf_file (paths.path_to_pf_file);
	
	// read binary files of s1 and s2
	// when unpacked, it gives k and not (2k+1)
	ifstream s1_file(path_to_s1);
	ifstream s2_file(path_to_s2);

	// read packed samples
	vector<unsigned int> s1_packed;
	vector<unsigned int> s2_packed;
	read_32bit_packed(s1_file, s1_packed);
	read_32bit_packed(s2_file, s2_packed);
	int sym_per_word = 32/nbits;
		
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
	read_phase(phi1_file, LOt0_1, PLO_1); //PLO = {c0, RFtoCH, c1, c2, c3}
	read_phase(phi2_file, LOt0_2, PLO_2);
	
	//read polyphase filter matrix
	vector<float> Fvec;
	read_polyphase_filter_matrix(pf_file, Fvec);

	//-------------------------------------------------------------------------------------------------------------------------------------

	int chunks = seconds/secpc;	//each chunk is of 5sec
	int spc = secpc*fs;		//samples per chunk
	
	printf(" ----- General Info ----- \n");
	printf("sampling frequency = %d Hz \n", fs);
	printf("seconds = %d s\n", seconds);
	printf("seconds per chunk = %d s \n", secpc);
	printf("chunks = %d \n", chunks);
	printf("samples per chunk = %d \n", spc);
	printf("master time = %2.15e \n", master_time);
	printf("tot num of words = %d, %d \n", s1_packed.size(), s2_packed.size());
	printf(" sym_per_word = %d \n", sym_per_word);
	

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
	init.sample_size_out = nbits; //
	init.mod_scheme = {};
	init.mod_idx = {};
	init.nominal_freq = {};
	init.sc_freq = {};
	init.sym_rate = 3333333;
	init.buffer_time = 1; //1sec
	init.corr_update_rate = 1; //50ms
	init.corr_time = 0.05; //50ms
	init.corr_shift = 16;
	init.weight_update_rate = 0.05; //1sec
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
	myFSC.time0.year_zero  = 2015;
	myFSC.time0.year = 2018;
	myFSC.time0.doy = 157;
	myFSC.time0.sod =  floor( dt0[0]- ((myFSC.time0.doy-1)*24*3600));
	myFSC.time0.pico = pow(10,12)*(dt0[0] - double(myFSC.time0.sod)); 
		
	ofstream monitor_file ("./monitor_file.txt");
	ofstream monitor_timetag ("./monitor_timetag.txt");
	monitor_timetag.precision(12);
	monitor_file.precision(12);
		
	// check output temporaneo (totale)
	outputFSC myOutFSC = {};

	double Elapsed_time[chunks] = {};

		int wcount_1 = 0;
		int wcount_2 = 0;

	//-------------------------------------- cycle con chunks -------------------------------------------------------------------------------
	for (int i=0; i<2; i++)
	{	


		//input inizialization 
		DataFlow data_flow_1;
		DataFlow data_flow_2;

		//output inizialization
		MonitorObject * monitoring;
		DataFlow data_flow_c;
		
		//chunk header 
		ChunkHeader chunk_header_1;
		chunk_header_1.nrecords = secpc;
		chunk_header_1.is_symbolstream = 0; //false
		chunk_header_1.istat = {}; ///
		chunk_header_1.sample_size = nbits;
		chunk_header_1.sample_rate = fs; //8000000Hz
		chunk_header_1.carrier_offset = {};
		chunk_header_1.carrier_rate = {};
		chunk_header_1.s_n0 = 72; //dBHz

		ChunkHeader chunk_header_2;
		chunk_header_2.nrecords = secpc;
		chunk_header_2.is_symbolstream = 0; //false
		chunk_header_2.istat = {}; ///
		chunk_header_2.sample_size = nbits;
		chunk_header_2.sample_rate = fs; //8000000Hz
		chunk_header_2.carrier_offset = {};
		chunk_header_2.carrier_rate = {};
		chunk_header_2.s_n0 = 70; //dBHz
		
		//set number of records 
		vector<Record> record_1;
		vector<Record> record_2;
		record_1.resize(chunk_header_1.nrecords);
		record_2.resize(chunk_header_2.nrecords);

		//Record record_1[chunk_header_1.nrecords];
		//Record record_2[chunk_header_2.nrecords];

		
		int record_start = i*chunk_header_1.nrecords;
		int record_end = record_start + chunk_header_1.nrecords;

		//cycle on records ----------------------------------------------------------------------------------------------------------------------------------
		for (int rec_iter = 0; rec_iter < chunk_header_1.nrecords; rec_iter++)
		{
			
			int current_record = record_start+rec_iter; //relative to dataset
			
			//record header_1
			RecordHeader record_header_1;
			record_header_1.timetag0_year = 2018; 
			record_header_1.timetag0_doy = 157; 
			record_header_1.timetag0_sod = floor( dt0[record_start+rec_iter]- ((record_header_1.timetag0_doy-1)*24*3600)) ;
			record_header_1.timetag0_pico = (dt0[record_start+rec_iter] - double(record_header_1.timetag0_sod))*(pow(10,12)); 
			record_header_1.nsamples = fs;
			record_header_1.RFtoCHfreq = PLO_1[record_start+rec_iter][1];		//RF to CH
			record_header_1.phase_polynomial[0] = PLO_1[record_start+rec_iter][0];	//coefficient c0
			record_header_1.phase_polynomial[1] = PLO_1[record_start+rec_iter][2];	//coefficient c1
			record_header_1.phase_polynomial[2] = PLO_1[record_start+rec_iter][3];	//coefficient c2
			record_header_1.phase_polynomial[3] = PLO_1[record_start+rec_iter][4];	//coefficient c3
			
			//record header_1
			RecordHeader record_header_2;
			record_header_2.timetag0_year = 2018;
			record_header_2.timetag0_doy = 157;
			record_header_2.timetag0_sod = record_header_1.timetag0_sod;
			record_header_2.timetag0_pico = record_header_1.timetag0_pico;
			record_header_2.nsamples = fs;						
			record_header_2.RFtoCHfreq = PLO_2[record_start+rec_iter][1]; 		//RF to CH
			record_header_2.phase_polynomial[0] = PLO_2[record_start+rec_iter][0];	//coefficient c0
			record_header_2.phase_polynomial[1] = PLO_2[record_start+rec_iter][2]; 	//coefficient c1
			record_header_2.phase_polynomial[2] = PLO_2[record_start+rec_iter][3]; 	//coefficient c2
			record_header_2.phase_polynomial[3] = PLO_2[record_start+rec_iter][4]; 	//coefficient c3
			record_header_2.dynamics_polynomial[0] = d0[record_start+rec_iter];
			record_header_2.dynamics_polynomial[1] = d1[record_start+rec_iter];
			record_header_2.dynamics_polynomial[2] = d2[record_start+rec_iter];
			
			//printf("Record header fatti \n");
			
			// nsamples

			int words_1 = ceil(2*record_header_1.nsamples/sym_per_word);
			int words_2 = ceil(2*record_header_2.nsamples/sym_per_word);

			record_1[rec_iter].data.samplesI.resize(words_1);
			record_2[rec_iter].data.samplesI.resize(words_2);
			
			for (int wi=0; wi<words_1; wi++)
			{
				record_1[rec_iter].data.samplesI[wi] = s1_packed[wcount_1+wi];
			}
			for (int wi=0; wi<words_2; wi++)
			{
				record_2[rec_iter].data.samplesI[wi] = s2_packed[wcount_2+wi];
			}
			wcount_1 += words_1;
			wcount_2 += words_2;

			//printf("Record data fatti \n");

			record_1[rec_iter].header = record_header_1;
			record_2[rec_iter].header = record_header_2;
			
		
			
			//printf("Record riempiti con header e data \n");
			
		}

		//-------------------------------------------------------------------------------------------------------------------------------------

		data_flow_1.records = record_1;	
		data_flow_2.records = record_2;	
		
		data_flow_1.chunk_header = chunk_header_1;
		data_flow_2.chunk_header = chunk_header_2;
		
		//FSC class update
		myFSC.ichunk = i;
		myFSC.signal_1.T0 = dt0[0] - master_time; //zero
		myFSC.signal_2.T0 = dt0[0] - master_time; //zero
			
		// ---------------------------------------------------- FSC RUN --------------------------------------------------------------------------
	
		printf(" *************** RUN CHUNK %d *************** \n", i);
	
	  	auto T1 = chrono::steady_clock::now(); 
		
		myFSC.RUN(data_flow_1, data_flow_2, data_flow_c, monitoring);
		
		auto T2 = chrono::steady_clock::now();
		
		auto elapsed_21 = std::chrono::duration_cast<std::chrono::microseconds>(T2- T1).count();
		
		Elapsed_time[i] = elapsed_21;

		printf("EAPSED TIME = %.6e microseconds \n", double(elapsed_21));

		// --------------------------------------------- update total output variable -----------------------------------------------------------
		
		printf("ELAPSED_TIME/5 = %.6e ", double(elapsed_21)/5.0);
			
		double Fs = myFSC.signal_1.Fsampling;
        	int SL = myFSC.signal_1.samples.size();
        	int bL = int(init.buffer_time*Fs);

        	int START, STOP;
        	int  subchunk_length, num_subchunks;

        	if (myFSC.ichunk == 0)
		{
			START = evaluate_START(myFSC.fd, myFSC.signal_1, bL);
		}
		else
		{	
			START = 0;
		}
        	STOP = SL - bL;
        	int process_length = STOP - START;

		subchunk_organization(init.corr_time, Fs, process_length, subchunk_length, num_subchunks);
		
		printf("subchunk_length = %d \n", subchunk_length);	
		printf("num_subchunks = %d \n", num_subchunks);	
		
		
		//fill the combined signal
		for (int samp=START; samp<STOP; samp++)
		{
			myOutFSC.combined_signal.push_back(myFSC.signal_c.samples[samp]);
		}
		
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
			
			//monitor timetag file
			monitor_timetag <<sub_iter <<"          " <<monitoring[sub_iter].timetag_year <<"          " <<monitoring[sub_iter].timetag_doy <<"            " <<monitoring[sub_iter].timetag_sod <<"          " <<monitoring[sub_iter].timetag_pico <<endl;
			
			//monitor file
			monitor_file<<sub_iter <<"          " << monitoring[sub_iter].maxcorr <<"          " << monitoring[sub_iter].res_phase <<"          " <<monitoring[sub_iter].res_delay <<"          " <<monitoring[sub_iter].SNR_1 <<"          " <<monitoring[sub_iter].SNR_2 <<"          " <<monitoring[sub_iter].SNR_c <<"\n";

		}
		
			
	}

	/*	
	printf(" ..... END ..... \n");	
	printf("Check output lenght for  all processed chunsk \n");
	printf("tot samples combined = %d \n", myOutFSC.combined_signal.size());
	printf("tot subchunks processed = %d \n", myOutFSC.maxCorr.size());
	
	
	//output files.bin	
	fstream timetag_file ("./output_files/timetag_file.bin", ios::out | ios::binary);	//s
	fstream maxcorr_file ("./output_files/maxcorr_file.bin",ios::out | ios::binary);	//[-]
	fstream PhiRes_file ("./output_files/PhiRes_file.bin",ios::out | ios::binary);		//rad
	fstream TauRes_file ("./output_files/TauRes_file.bin",ios::out | ios::binary);		//s
	fstream SNR1_file ("./output_files/SNR1_file.bin",ios::out | ios::binary);		//dB
	fstream SNR2_file ("./output_files/SNR2_file.bin",ios::out | ios::binary);		//dB
	fstream SNRC_file ("./output_files/SNRC_file.bin",ios::out | ios::binary);		//dB
	
	
	ofstream elapsed_microseconds_file("./output_files/elapsed_time_file");
	elapsed_microseconds_file.precision(6);
	for (int i=0; i<chunks; i++)
	{
		elapsed_microseconds_file << Elapsed_time[i] <<endl;
	}	
	

	timetag_file.write((char*)&myOutFSC.timetag[0], myOutFSC.timetag.size()*sizeof(myOutFSC.timetag) );
	maxcorr_file.write((char*)&myOutFSC.maxCorr[0], myOutFSC.maxCorr.size()*sizeof(myOutFSC.maxCorr) );
	PhiRes_file.write((char*)&myOutFSC.PhiRes[0], myOutFSC.PhiRes.size()*sizeof(myOutFSC.PhiRes) );
	TauRes_file.write((char*)&myOutFSC.TauRes[0], myOutFSC.TauRes.size()*sizeof(myOutFSC.TauRes) );
	SNR1_file.write((char*)&myOutFSC.SNR_1[0], myOutFSC.SNR_1.size()*sizeof(myOutFSC.SNR_1) );
	SNR2_file.write((char*)&myOutFSC.SNR_2[0], myOutFSC.SNR_2.size()*sizeof(myOutFSC.SNR_2) );
	SNRC_file.write((char*)&myOutFSC.SNR_C[0], myOutFSC.SNR_C.size()*sizeof(myOutFSC.SNR_C) );
		
	monitor_file.close();
	monitor_timetag.close();

	timetag_file.close();
	maxcorr_file.close();
	PhiRes_file.close();
	TauRes_file.close();
	SNR1_file.close();
	SNR2_file.close();
	SNRC_file.close();
	
	*/


	return 0;

}	

