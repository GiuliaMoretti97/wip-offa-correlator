#include "RDEFFiles_module.h"
//#include "FDD_classes.h"
#include "TransferClasses.h"
#include "correlator_utils.h"

int main(int argc, char* argv[])
{
	string path_1;
	int first;
	int last;
	if (argc !=4)
	{
		printf("ERROR...\nrdef_spectrum [rdef file path] [first second] [last second]\n");
		printf("Seconds count starts from zero \n");
		return 1;
	}
	else
	{
		path_1 = argv[1];
		first = atoi(argv[2]);
		last = atoi(argv[3]);
	}	
	
	InitObject init;
	init.weights_mode = Wmode::Tool;	 //input
	init.comb_scheme = COMB_SCHEME::FFSC;	 //input 
	init.mod_scheme = {};			 //input
	init.mod_idx = 1.18;			 //input
	init.sc_freq = 263157.9;		 //input
	init.sym_rate = 52631.58;		 //input
	init.time_span = last-first;		 //computed in RDEF_align (100*Tcorr)
	init.seconds2skip_A = first;		 //computed by RDEF_align
	init.seconds2skip_B = {};		 //computed by RDEF_align
	init.time_tag0 = {};			 //computed by RDEF_align
	init.total_time_span = {};		 //computed by RDEF_align
	init.buffer_time = 1.0;			 //input (1s)
	init.corr_update_rate = {};		 //computed in RDEF_align (min(1,Tcorr))
	init.corr_time = {};			 //computed in RDEF_align (SNRcomb>11dB)
	init.corr_shift = {};			 //computed in RDEF_align (4E-06*sampling_rate to check)
	init.weight_update_rate = {};	 	 //computed in RDEF_align (300s)
	init.filter_bandwidth = {};              //computed in RDEF_align (RsX2)
	init.acquisition_bw = {};		 //input
	init.tracking_bw = {};			 //input
	init.coding_scheme = {};		 //input  [1/2 1/4 1/6]
	init.n_iterations = {};			 //input
	init.ES_N0_t = -7.81; 			 //input [-1.66 -5.74 -7.81] //RS+CC -1.3
	init.Frequency_Band = {};		 //computed [X-Ka]
	init.single_station = false;

	// Inizialize DataFlow (1 and 2)
	DataFlow data_flow_1;
	
	// INPUT SETTING -------------------------------------------------------------------------------------------- 
	
	// RDEF path
	fstream file_1 (path_1, std::ios::in | std::ios::binary);

	// RDEF READER (FUNCTION CALL) -----------------------------------------------------------------------------	
	// --------------------------------------------------------------------------------------------------------
	read_RDEF_header(file_1, init);
	file_1.seekg(0,file_1.beg);
	RDEF_read(file_1, init.seconds2skip_A, init.time_span, data_flow_1);
	printf("Time span : %d \n", init.time_span);
	printf("Frequency (sampling rate) : %.6f \n", init.sampling_rate);
	
	printf("INIT STRUCTURE :");
	init.print();

	// ---------------------------------------------------------------------------------------------------------
	int nsamples = data_flow_1.records[0].header.nsamples;
	int nrec = data_flow_1.chunk_header.nrecords;
	int tot_samples = nsamples*nrec;
	vector< complex<float> > signal_1;
	
	for (int rec=0; rec<nrec; rec++)
	{
	
		for (int ind=0; ind<(2*nsamples); ind+=2)
		{
	
			float isamp = float(data_flow_1.records[rec].data.samples[ind]) + 0.5; 
			float qsamp = float(data_flow_1.records[rec].data.samples[ind+1]) +0.5; 
			signal_1.push_back( complex<float>(isamp, qsamp) );

		}
	}

	int N;
	vector< complex<float> > fft_1;
	vector<float> fft_norm_1;
	vector<float> X;
	
	closestPow2(tot_samples, N);
	float dx = float(init.sampling_rate)/float(N);	
	for (int i=0; i<N; i++)
	{
		X.push_back( -float(init.sampling_rate)/2.0 + dx*i );
	}
	for (int ind=tot_samples; ind<N; ind++)
	{
		signal_1.push_back(0.0);
	}
	printf("tot nsamples = %d, N = %d \n", tot_samples, N);
	printf("---------------------------------------- \n");
	fft(1, signal_1, N, fft_1);		
		
	fft_norm_1.resize(N);
	for (int ind=0; ind<N; ind++)
	{
		
		if (ind< N/2)
		{       	
			fft_norm_1[ind] = norm( fft_1[ind+N/2] )/float(N);
		}
		else
		{
			fft_norm_1[ind] = norm( fft_1[ind-N/2] )/float(N);
		}
	}

	int ind_max = max_element(fft_norm_1.begin(), fft_norm_1.end()) - fft_norm_1.begin();
	float max_fft = fft_norm_1[ind_max];
	float max_fr = X[ind_max];
	printf("Peak of the FFT : \n");
	printf("Value : %f at Frequency %f (index %d)\n", max_fft, max_fr, ind_max);

	
	FILE * out_1;
	out_1 = fopen("./output/fft_norm.txt", "w");
	for (int ind=0; ind<N; ind++)
	{
		fprintf(out_1, "%-f\t\t%f\n", X[ind], fft_norm_1[ind]);
	}
	
	file_1.close();	
	
	return 0;
}
