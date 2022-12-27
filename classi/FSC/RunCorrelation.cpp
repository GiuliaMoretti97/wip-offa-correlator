#include "module_FSC.h"

//classi
//FSC
//Signal
//Subchunk
//Settings
//FD
//

int nthreads;
ofstream interpolated ("./interpolated.txt");
ofstream delay_chunk ("delay_chunk.txt");

int FSC::RunCorrelation(int nthreads, InitObject &init, Signal &new_signal_1, Signal &new_signal_2, FD &new_fd, int i)
{	
	interpolated.precision(12);
	delay_chunk.precision(16);
	
	//set signals
	set_signals(new_signal_1, new_signal_2, new_fd, i);
	
	//merge s2+buffers e aggiorna signal_2
	merge_buffers();

	printf("signal_1 size = %d \n", signal_1.samples.size());
	printf("buffer_1 size = %d \n", buffer_1.samples.size());
	printf("buffer_2 size = %d \n", buffer_2.samples.size());
	printf(" signal 2 + buffer size = %d \n", signal_2.samples.size()); 
	printf(" signal 2 phase LO  + buffer size = %d \n", signal_2.phaseLO_polynomial.size()); 
	printf(" signal 2 phase LO T0 + buffer size = %d \n", signal_2.phaseLO_T0.size()); 

	//look for number of samples to set into a subchunk
	int x = signal_1.samples.size(); //number of samples per chunk
	double y = init.corr_time*signal_1.Fsampling; //number of samples to corr.
	printf("x = %d, y = %f \n", x, y);
	while ( double(x/y) - floor(double(x/y)) != 0 )
	{
		y = y+1;
	}

	int scl = y; //subchunk length
	int subchunks = x/scl;
	
	printf("subchunk length = %d \n", scl);
	printf("subchunks = %d \n", subchunks);
	
	
	
	int start_k; //first subchunk to proces
	int end_k; //last subchunk to process
	if (i==0)
	{
		start_k = int(init.buffer_time/(scl/signal_1.Fsampling));
		printf("i = %d, non ho buffer_1 e inizio a processare dal subchunk %d \n", i, start_k);
	}
	else 
	{ 
		start_k = 0;
	}
	if (i==11)
	{
		end_k = subchunks - int(init.buffer_time/(scl/signal_1.Fsampling));
		printf("i = %d, non ho buffer_2 e finisco di  processare al subchunk %d \n", i, end_k);
	}
	else
	{
		end_k = subchunks;
	}


	printf("ichunk = %d, start_k = %d, end_k = %d \n", i, start_k, end_k);
 	//iter on subchunks
	for (int k=start_k; k<end_k; k++)
	{
			
		//set subChunks
		initSubChunks(k);
		//printf(" k = %d, subchunk start = %d, subchunk end = %d \n", k, subchunk.start, subchunk.end);
		
			
		//processSubChunks
		processSubChunks(nthreads);
		


		//get outputs
		//FSC::getCombinedSignal(CombinedSignal);
		//FSC::getAncillaryData(h_SNR1, h_SNR2, h_SNRc, h_time_res, h_phase_res, h_maxcorr);
	}

		
   		for (int samp=0; samp<subchunk.AP_delay.size(); samp++)
		{
                	delay_chunk << subchunk.AP_delay[samp]  <<"          " <<subchunk.AP_delay[samp]*signal_1.Fsampling <<"\n";
		}

		/*
		for (int index=0; index<signal_1.samples.size(); index++)
		{	
			interpolated  << signal_2.samples_interpolated[index] <<"          \n" ;
			if (signal_2.samples_interpolated[index] == complex<float> (0,0) && index > 8000000)
			{
				cout <<"--------------->>> "<<index <<endl;
				break;
			}
			// << subchunk.AP_delay[index-subchunk.start] <<"          " <<subchunk.AP_delay[index-subchunk.start]*signal_1.Fsampling  <<"\n";

		}
		*/


	

	return 0;
	
}

int main( int argc, char* argv[]  )
{	
	//OpenMP
	nthreads = atoi(argv[1]);
        omp_set_num_threads(nthreads);

	
	int fs = 8000000; //sampling frequency Hz
	int bt = 1; //buffer time s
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
	
	vector<char> i1, i2, q1, q2;
	read_2byte_vect(i1_file, i1);	
	read_2byte_vect(i2_file, i2);	
	read_2byte_vect(q1_file, q1);	
	read_2byte_vect(q2_file, q2);	
	
	vector<double> dt0, d0, d1, d2;
	read_dynamics(dyn_file, dt0, d0, d1, d2);

	int seconds = dt0.size(); //s
	int secpc = 5;
	int chunks = seconds/secpc; //each chunk is of 5sec
	int spc = secpc*fs; //samples per chunk

	printf("sampling frequency = %d Hz \n", fs);
	printf("buffer_time = %d s \n", bt);
	printf("seconds = %d \n", seconds);
	printf("secpc = %d \n", secpc);
	printf("chunks = %d \n", chunks);
	printf("spc = %d \n", spc);
	
	vector< vector<double> > PLO_1(seconds);
	vector< vector<double> > PLO_2(seconds);
	vector<double> LOt0_1;
	vector<double> LOt0_2;
	read_phase(phi1_file, LOt0_1, PLO_1);
	read_phase(phi2_file, LOt0_2, PLO_2);	
	//printf(" secondi tot = %d , coefficienti di fase  = %d \n", PLO_2.size(), PLO_2[0].size());
		
	vector<float> Fvec;
	read_polyphase_filter_matrix(pf_file, Fvec);
	
	printf("i1 samples tot = %d \n", i1.size());	
	printf("i2 samples tot = %d \n", i2.size());	
	printf("q1 samples tot = %d \n", q1.size());	
	printf("q2 samples tot = %d \n", q2.size());	
	
	
	//settings (known)	
	Settings settings;
	settings.C_polyphase = Fvec;
	settings.tau_pre = 0;
	settings.phi_pre = 0;		
	settings.w1_pre = 0.5;
	settings.w2_pre = 0.5;


	
	//per ora faccio solo il primo chunk (5sec)
	//------------------------------------------------------------------------------------------------------------
	
	for (int i=0; i<1; i++)
	{
		//InitObject
		InitObject init;
		init.sample_size_out = 2; //2bytes
		init.mod_scheme = {};
		init.mod_idx = {};
		init.nominal_freq = {};
		init.sc_freq = {};
		init.sym_rate = {};
		init.buffer_time = bt; //1sec
		init.corr_update_rate = {};
		init.corr_time = 0.05; //50ms
		init.corr_shift = 15;
		init.weight_update_rate = {};
		init.ASM_correlation = {};
		init.filter_bandwidth = {};
		init.initial_offset = {};
		init.acquisition_bw = {};
		init.tracking_bw = {};
		init.coding_scheme = {};
		init.n_iterations = {};		

		//DataFlow dataflow_1;
		//DataFlow dataflow_2;

		//chunk header 
		ChunkHeader chunk_header_1, chunk_header_2;
		chunk_header_1.nrecords = 60;
		chunk_header_1.is_symbolstream = 0;
		chunk_header_1.istat = {}; ///
		chunk_header_1.sample_size = 3;
		chunk_header_1.sample_rate = fs; //8000000Hz
		chunk_header_1.carrier_offset = {};
		chunk_header_1.carrier_rate = {};
		chunk_header_1.SN0 = {};
		chunk_header_1.EsN0 = {};

		chunk_header_2.nrecords = 60;
		chunk_header_2.is_symbolstream = {};
		chunk_header_2.istat = {};
		chunk_header_2.sample_size = 3;
		chunk_header_2.sample_rate = fs; //8000000Hz
		chunk_header_2.carrier_offset = {};
		chunk_header_2.carrier_rate = {};
		chunk_header_2.SN0 = {};
		chunk_header_2.EsN0 = {};
		

		//chunk creation
		//per ora creo le classi signal, subchunk etc.. con quello che ho
		
		int start1 = i*spc;
		int end1 = start1 + spc;
		
		int sb = start1 - bt*fs; //buffer dx
		int eb = end1 + bt*fs; //buffer sx
			
		printf("i =%d, start1 = %d, sb = %d,  end1= %d, eb =%d \n",i, start1, sb, end1, eb);
		vector< complex<float> >  s1_chunk, s2_chunk;
		vector< complex<float> >  b1_chunk, b2_chunk; //buffers
		for (int ind=start1; ind< end1; ind++)
		{
			s1_chunk.push_back( complex(float(i1[ind]), float(q1[ind])));
			s2_chunk.push_back( complex(float(i2[ind]), float(q2[ind])));
		}

		if (i==0)
		{
			b1_chunk = {};
		}
		else
		{
			for (int ind=sb; ind<start1; ind++)
			{

				b1_chunk.push_back(complex( float(i2[ind]), float(q2[ind])) );
			}
		}
		if (i==chunks)
		{
			b2_chunk = {};
		}
		else
		{
			for (int ind=(end1); ind<eb; ind++)
			{
				b2_chunk.push_back(complex( float(i2[ind]), float(q2[ind])) );
			}
		}

		vector<double> dt0_chunk, d0_chunk, d1_chunk, d2_chunk;
		vector< vector<double> > PLO_1_chunk(secpc);
		vector< vector<double> > PLO_2_chunk(secpc);
		vector<double> LOt0_1_chunk;
		vector<double> LOt0_2_chunk;

		for (int k=(i*secpc); k<(i*secpc+secpc); k++)
		{
			dt0_chunk.push_back(dt0[k]);
			d0_chunk.push_back(d0[k]);
			d1_chunk.push_back(d1[k]);
			d2_chunk.push_back(d2[k]);
			LOt0_1_chunk.push_back(LOt0_1[k]);
			LOt0_2_chunk.push_back(LOt0_2[k]);
			for (int j=0; j<PLO_1[0].size(); j++)
			{
				PLO_1_chunk[k-i*secpc].push_back(PLO_1[k][j]);
				PLO_2_chunk[k-i*secpc].push_back(PLO_2[k][j]);
			}
		}
		
		//print chunk input files 
		ofstream dynamics_chunk ("./dynamics_chunk.txt");
		ofstream phase1_chunk ("./phase1_chunk.txt");
		ofstream phase2_chunk ("./phase2_chunk.txt");
		dynamics_chunk.precision(16);
		phase1_chunk.precision(16);
		phase2_chunk.precision(16);
		for (int i=0; i<dt0_chunk.size(); i++)
		{
			dynamics_chunk <<dt0_chunk[i] <<"      " <<d0_chunk[i] <<"     " <<d1_chunk[i] <<"     " <<d2_chunk[i] <<"\n";
			for (int j=0; j<PLO_1[0].size(); j++)
			{
				phase1_chunk <<LOt0_1_chunk[i] <<"      " <<PLO_1_chunk[i][j] <<endl;
				phase2_chunk <<LOt0_2_chunk[i] <<"      " <<PLO_2_chunk[i][j] <<endl;
				if (j==PLO_1[0].size()-1)
				{
					phase1_chunk<<"------------------------" <<endl;
					phase2_chunk<<"------------------------" <<endl;
				}
			}	
		}

		//---------------------------------------------------------------------------------------------------------------

		
		//FSC
		FSC myFSC;
		Subchunk subchunk = {};
			
		//Signal s1
		Signal new_signal_1;
		new_signal_1.samples = s1_chunk;
	       	new_signal_1.Fsampling = fs;
		new_signal_1.T0 = dt0_chunk[0];
		new_signal_1.phaseLO_polynomial = PLO_1_chunk;
		new_signal_1.phaseLO_T0 = LOt0_1_chunk;

			
		//Signal s2
		Signal new_signal_2;
		new_signal_2.samples = s2_chunk;
	       	new_signal_2.Fsampling = fs;
		new_signal_2.T0 = dt0_chunk[0];
		new_signal_2.phaseLO_polynomial = PLO_2_chunk;
		new_signal_2.phaseLO_T0 = LOt0_2_chunk;
		
		printf("sec tot = %d, coeff = %d \n", PLO_2_chunk.size(), PLO_2_chunk[0].size());
	
		//buffer_1	
		Signal new_buffer_1;
		if (i==0)
		{	
			new_buffer_1 = {};
		}
		else
		{
			new_buffer_1.samples = b1_chunk;
                	new_buffer_1.Fsampling = fs;
			new_buffer_1.T0 = dt0[secpc*i -1];  
                	new_buffer_1.phaseLO_T0.push_back(LOt0_2[secpc*i -1]);
			new_buffer_1.phaseLO_polynomial.resize(1, vector<double>(PLO_2_chunk[0].size(),0));
			for (int j=0; j<PLO_2_chunk[0].size(); j++)
			{	
				new_buffer_1.phaseLO_polynomial[0][j] = PLO_2[secpc*i -1][j];
			}
		}
		//buffer_2
		Signal new_buffer_2;
		if (i==chunks)
		{
			new_buffer_2 = {};
		}
		else
		{
			new_buffer_2.samples = b2_chunk;
			new_buffer_2.Fsampling = fs;
                	new_buffer_2.T0 = dt0[secpc*i + secpc];
			new_buffer_2.phaseLO_T0.push_back(LOt0_2[secpc*i+secpc]);
			new_buffer_2.phaseLO_polynomial.resize(1, vector<double>(PLO_2_chunk[0].size(),0));
			for (int j=0; j<PLO_2_chunk[0].size(); j++)
			{
				new_buffer_2.phaseLO_polynomial[0][j] = PLO_2[secpc*i+secpc][j];
			}
		}

		//print buffer info	
		if (new_buffer_1.samples.size()==0)
		{
			printf("buffer_1 non presente  \n");
		}
		else
		{
			printf("i = %d, info Buffer_1 \n Length = %d, T0 = %.9f \n phaseT0 = %.9f, phasePol = %.9f, %.9f, %.9f, %.9f, %.9f \n", i, new_buffer_1.samples.size(), new_buffer_1.T0, new_buffer_1.phaseLO_T0[0], new_buffer_1.phaseLO_polynomial[0][0], new_buffer_1.phaseLO_polynomial[0][1], new_buffer_1.phaseLO_polynomial[0][2], new_buffer_1.phaseLO_polynomial[0][3], new_buffer_1.phaseLO_polynomial[0][4]);
		}
		if (new_buffer_2.samples.size()==0)
		{
			printf("buffer_2 non presente \n");
		}
		else
		{	
			printf("i = %d, info Buffer_2 \n Length = %d, T0 = %.9f \n phaseT0 = %.9f, phasePol = %.9f, %.9f, %.9f, %.9f, %.9f \n", i, new_buffer_2.samples.size(), new_buffer_2.T0, new_buffer_2.phaseLO_T0[0], new_buffer_2.phaseLO_polynomial[0][0], new_buffer_2.phaseLO_polynomial[0][1], new_buffer_2.phaseLO_polynomial[0][2], new_buffer_2.phaseLO_polynomial[0][3], new_buffer_2.phaseLO_polynomial[0][4]);
		}

		
		//FD
		FD new_fd;
		new_fd.t0 = dt0_chunk;
		new_fd.d0 = d0_chunk;
		new_fd.d1 = d1_chunk;
		new_fd.d2 = d2_chunk;
		

		//set myFSC
		myFSC.buffer_1 = new_buffer_1;
		myFSC.buffer_2 = new_buffer_2;
		myFSC.set = settings;
		myFSC.fd = new_fd;
		myFSC.subchunk = subchunk;
		myFSC.init = init;
		

		//RUN
		Signal CombinedSignal;
		MonitorObject monitor;

		printf(" -- RUN CORRELATION %d -- \n ", i);
		myFSC.RunCorrelation(nthreads, init, new_signal_1, new_signal_2, new_fd, i);	
		
	
	}


	//---------------------------------------------------------------

	//FSC::RunCorrelation();
	return 0;
}

