#include "module_FSC.h"

//classi
//FSC
//Signal
//Subchunk
//Settings
//FD

int FSC::RunCorrelation(Signal &new_signal_1, Signal &new_signal_2, FD &new_fd, int i)
{	

	set_signals(new_signal_1, new_signal_2, new_fd, i);
	
	
	//merge s2+buffers e aggiorna signal_2
	merge_buffers();

	printf(" signal 2 + buffer size = %d \n", signal_2.samples.size()); 
	printf(" signal 2 phase LO  + buffer size = %d \n", signal_2.phaseLO_polynomial.size()); 
	printf(" signal 2 phase LO T0 + buffer size = %d \n", signal_2.phaseLO_T0.size()); 
	
	
	//allocate outputs 
	vector<double> h_SNR1;
	vector<double> h_SNR2;
	vector<double> h_SNRc;
	vector<double> h_time_res;
	vector<double> h_phase_res;
	vector<double> h_maxcorr;
	Signal CombinedSignal;

		printf(" indirizzo s1 = %p \n", &signal_1);

	//for (//ciclo sui subchunks)
	//{
		//set subChunks
		FSC::initSubChunks();

		//processSubChunks
		//FSC::processSubChunks();
	
		//get outputs
		//FSC::getCombinedSignal(CombinedSignal);
		//FSC::getAncillaryData(h_SNR1, h_SNR2, h_SNRc, h_time_res, h_phase_res, h_maxcorr);
	//}
	

	return 0;
	
}

int main()
{	
	int fs = 8000000; //Hz
	//reading 
	//---------------------------------------------------------------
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
	int bt = 1; //buffer time s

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
	printf(" secondi tot = %d , coefficienti di fase  = %d \n", PLO_2.size(), PLO_2[0].size());
		
	vector<float> Fvec;
	read_polyphase_filter_matrix(pf_file, Fvec);
	
	printf("i1 samples tot = %d \n", i1.size());	
	printf("i2 samples tot = %d \n", i2.size());	
	printf("q1 samples tot = %d \n", q1.size());	
	printf("q2 samples tot = %d \n", q2.size());	
	
	//------------------------------------------------------------------------------------------------------------
	for (int i=0; i<chunks; i++)
	{
		//chunk creation
		int start1 = i*spc;
		int end1 = start1 + spc;
		int sb, eb;
		if (i==0)
		{
			sb = start1;
		}
		else
		{
			sb= start1 - bt*fs;
		}
		if (i==chunks-1)
		{
			eb = end1;
		}
		else
		{
			eb = end1 + bt*fs ;
		}	
		printf("i =%d, start1 = %d, sb = %d,  end1= %d, eb =%d \n",i, start1, sb, end1, eb);
		vector< complex<float> >  s1_chunk, s2_chunk;
		vector< complex<float> >  b_1, b_2; //buffers
		for (int ind=start1; ind< end1; ind++)
		{
			s1_chunk.push_back( complex(float(i1[ind]), float(q1[ind])));
			s2_chunk.push_back( complex(float(i2[ind]), float(q2[ind])));
		}
		for (int ind=sb; ind<start1; ind++)
		{
			b_1.push_back(complex( float(i2[ind]), float(q2[ind])) );
		}
		for (int ind=(end1); ind<eb; ind++)
		{
			b_2.push_back(complex( float(i2[ind]), float(q2[ind])) );
		}
		vector<double> dt0_chunk, d0_chunk, d1_chunk, d2_chunk;
		vector< vector<double> > PLO_1_chunk(secpc);
		vector< vector<double> > PLO_2_chunk(secpc);
		vector<double> LOt0_1_chunk;
		vector<double> LOt0_2_chunk;
		for (int k=(i*secpc); k<(i*secpc+secpc); k++)
		{
			cout <<k <<", " <<endl;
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

		//---------------------------------------------------------------------------------------------------------------

		// chunk settings (known)	
		Settings settings;
		settings.C_polyphase = Fvec;
		settings.t_corr = 50/1000;
		settings.pll_bw = 0;
		settings.correlation_shifts = 15;
		settings.weights_update_rate = 1;
		settings.correlation_update_rate = 1;
		settings.buffer_time = 0.5; //s
		settings.tau_pre = 0;
		settings.phi_pre = 0;		
		settings.w1_pre = 0.5;
		settings.w2_pre = 0.5;
		
		//FSC
		FSC myFSC;
			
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
		if (i == 0)
		{
			new_buffer_1 = {};
		}
		else
		{
		
			//buffer_1 //sto mettendo 1secondo di buffer -- questa cosa va controllata bene 
			new_buffer_1.samples = b_1;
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
		if (i == chunks-1)
		{
			new_buffer_2 = {};
		}
		else
		{
			new_buffer_2.samples = b_2;
		
                	new_buffer_2.Fsampling = fs;
			cout <<"xxxxxxxxxxxxxxxxx" <<endl;
                	new_buffer_2.T0 = dt0[secpc*i + secpc];
			cout <<"kkkkkkkkkkkkkkkkkkkkkk" <<endl;
			new_buffer_2.phaseLO_T0.push_back(LOt0_2[secpc*i+secpc]);
             		cout <<"*********" <<endl;
			new_buffer_2.phaseLO_polynomial.resize(1, vector<double>(PLO_2_chunk[0].size(),0));
			for (int j=0; j<PLO_2_chunk[0].size(); j++)
			{
				new_buffer_2.phaseLO_polynomial[0][j] = PLO_2[secpc*i+secpc][j];
			}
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
		
		//RUN
		printf(" -- RUN CORRELATION -- ");
		myFSC.RunCorrelation(new_signal_1, new_signal_2, new_fd, i);	
		
		


		
	}


	//---------------------------------------------------------------

	//FSC::RunCorrelation();
	return 0;
}

