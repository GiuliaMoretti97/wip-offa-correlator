#include "RDEFFiles_module.h"
#include "FDD_classes.h"
#include "TransferClasses.h"

int main()
{
	
	
	InitObject init;
	init.weights_mode = Wmode::Tool;	 //input
	init.comb_scheme = COMB_SCHEME::FFSC;	 //input 
	init.sample_size_out = {};		 //from RDEF
	init.mod_scheme = {};			 //input
	init.mod_idx = 0.431;			 //input
	init.sc_freq = 8190;			 //input
	init.sym_rate = 64;		 	 //input
	init.time_span = {};			 //computed in RDEF_align (100*Tcorr)
	init.sampling_rate = {};		 //filled in RDEF_align
	init.sample_size = {};			 //filled in RDEF_align
	init.seconds2skip_A = {};		 //computed by RDEF_align
	init.seconds2skip_B = {};		 //computed by RDEF_align
	init.time_tag0 = {};			 //computed by RDEF_align
	init.total_time_span = {};		 //computed by RDEF_align
	init.buffer_time = 1.0;			 //input (1s)
	init.corr_update_rate = {};		 //computed in RDEF_align (min(1,Tcorr))
	init.corr_time = {};			 //computed in RDEF_align (SNRcomb>11dB)
	init.corr_shift = {};			 //computed in RDEF_align (4E-06*sampling_rate to check)
	init.weight_update_rate = {};	 	 //computed in RDEF_align (300s)
	init.ASM_correlation = {};		 //
	init.filter_bandwidth = {};              //computed in RDEF_align (RsX2)
	init.acquisition_bw = {};		 //input
	init.tracking_bw = {};			 //input
	init.coding_scheme = {};		 //input  [1/2 1/4 1/6]
	init.n_iterations = {};			 //input
	init.ES_N0_t = -7.81; 			 //input [-1.66 -5.74 -7.81] //RS+CC -1.3
	init.Frequency_Band = {};		 //computed [X-Ka]
		
	// Inizialize DataFlow (1 and 2)
	DataFlow data_flow_1;
	DataFlow data_flow_2;
	
	// INPUT SETTING -------------------------------------------------------------------------------------------- 
	
	
	string path_1 = "/home/giulia/TESTCORRWEIGHT5/SIMFn001tSsES01r00c01-17276000020.prd";		 //50kHz
	string path_2 = "/home/giulia/TESTCORRWEIGHT5/SIMFn001tSsES02r00c01-17276000020.prd";		 //50kHz
	
	fstream file_1 (path_1, std::ios::in | std::ios::binary);
	fstream file_2 (path_2, std::ios::in | std::ios::binary);
	RDEF_align(file_1, file_2, init, data_flow_1, data_flow_2);
	printf(" seconds to skip = %d, %d \n", init.seconds2skip_A, init.seconds2skip_B);
	
	init.time_span = init.corr_time + 2;	//hard 

	// RDEF READER (FUNCTION CALL) -----------------------------------------------------------------------------	
	file_1.seekg(0,file_1.beg);
	file_2.seekg(0,file_2.beg);
	// --------------------------------------------------------------------------------------------------------
	RDEF_read(file_1, init.seconds2skip_A, init.time_span, data_flow_1);
	RDEF_read(file_2, init.seconds2skip_B, init.time_span, data_flow_2);
	// ---------------------------------------------------------------------------------------------------------
	
	// print init object info
	FILE * out_3;
	out_3 = fopen("./output/InitObj.txt", "w");

	string s = init.time_tag0.printDate();
	fprintf(out_3, "%-s \n", " --- INIT OBJECT --- ");
	fprintf(out_3, "%-27s\t\t%c \n", "Comb. Scheme:", init.comb_scheme);
	fprintf(out_3, "%-27s\t\t%d \n", "Sample Size Out", init.sample_size_out);
	fprintf(out_3, "%-27s\t\t%d \n", "Mod. Scheme", init.mod_scheme);
	fprintf(out_3, "%-27s\t\t%.6f \n", "Mod. Index [rad-pk]", init.mod_idx);
	fprintf(out_3, "%-27s\t\t%.6f \n", "Subcarrier Freq. [Hz]", init.sc_freq);
	fprintf(out_3, "%-27s\t\t%.6f \n", "Symbol rate. [sps]", init.sym_rate);
	fprintf(out_3, "%-27s\t\t%d \n", "Time span [s]", init.time_span);
	fprintf(out_3, "%-27s\t\t%.6f \n", "Sampling rare [Hz]", init.sampling_rate);
	fprintf(out_3, "%-27s\t\t%d \n", "Sample size [nbits]", init.sample_size);
	fprintf(out_3, "%-27s\t\t%d \n", "Seconds to skip st.A", init.seconds2skip_A);
	fprintf(out_3, "%-27s\t\t%d \n", "Seconds to skip st.B", init.seconds2skip_B);
	fprintf(out_3, "%-27s\t\t%s \n", "TimeTag_0 : ", s.c_str());
	fprintf(out_3, "%-27s\t\t%d \n", "Total Time span [s]", init.total_time_span);
	fprintf(out_3, "%-27s\t\t%.6f \n", "Buffer Time [s]", init.buffer_time);
	fprintf(out_3, "%-27s\t\t%.6f \n", "Corr. update rate [s]", init.corr_update_rate);
	fprintf(out_3, "%-27s\t\t%.6f \n", "Corr. Time [s]", init.corr_time);
	fprintf(out_3, "%-27s\t\t%d \n", "Corr. shifts", init.corr_shift);
	fprintf(out_3, "%-27s\t\t%.6f \n", "Weight update rate [s]", init.weight_update_rate);
	fprintf(out_3, "%-27s\t\t%.6f \n", "Es/N0 th. [dB]", init.ES_N0_t);
	fprintf(out_3, "%-27s\t\t%c \n", "Freq. Band [X/Ka]:", init.Frequency_Band);
	
	printf("df1 size : %d, df2 size %d ", data_flow_1.records[0].data.samples.size(), data_flow_2.records[0].data.samples.size());	
	printf("df1 record size : %d, df2 record size %d ", data_flow_1.records.size(), data_flow_2.records.size());	
	
	file_1.close();	
	file_2.close();	
	
	return 0;
}
