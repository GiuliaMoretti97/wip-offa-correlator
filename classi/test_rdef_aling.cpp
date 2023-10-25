#include "RDEFFiles_module.h"
#include "TransferClasses.h"

int main()
{
	printf("\nTEST RDEF_align() function\n");
	// Inizialize Init Object 
	InitObject init;
	init.mod_scheme = MOD_SCHEME::PCM_PSK_PM,
	init.mod_idx = 1.18;
	init.sym_rate = 52631.58;
	init.sc_freq = 263158;
	init.coding_scheme = CODING_SCHEME::TC1_6;
	init.ES_N0_t = -7.81;	

	double fc = 8.4e+09;
	double fs = 1000000;
	int nbits = 8; 
	double c0 = 8400000000;
	double c1 = 15.0;
	double c2 = 0.001;
	int sim_time = 450;
	int reg_delay = 0;




	// Inizialize DataFlow (1 and 2)
	DataFlow data_flow_1;
	DataFlow data_flow_2;

	
	
	printf("Configuration : \n");
	printf("Modulation Scheme : GMSK BT = 0.5\n");
	printf("Coding Scheme : TC 1/2 k=8920\n");
	printf("Carrier Frequency : %.6f Hz\n", fc);
	printf("Sampling Rate: %f Hz\n", fs);
	printf("Registration Delay : %d\n", reg_delay);
	printf("Quantization Bits: %d\n", nbits);
	printf("Simulation Time : %d s\n", sim_time);
	printf("Phase polynomial coefficient 0: %f Hz\n", c0);
	printf("Phase polynomial coefficient 1: %f Hz/s\n", c1);
	printf("Phase polynomial coefficient 2: %f Hz/s^2\n", c2);

	// INPUT Files-------------------------------------------------------------------------------------------- 
	// RDEF path
	string rdef_1 = "/home/giulia/SIMULATOR/sub-rdr-04_05/SIMSn001tSsMG11r00c01-23001101010.prd";
	string rdef_2 = "/home/giulia/SIMULATOR/sub-rdr-04_05/SIMSn001tSsCB11r00c01-23001101010.prd";
	//string rdef_1 = "/home/off-a/OFF-A-input-files/rdef/EXMO/18157/EXMOn001tSsMG11rOPc01-18157073903.prd"; 
	//string rdef_2 = "/home/off-a/OFF-A-input-files/rdef/EXMO/18157/EXMOn001tSsCB11rOPc01-18157073905.prd";
	printf("Input file_1 : %s \n", rdef_1.c_str());
	printf("Input file_2 : %s \n", rdef_2.c_str());
	// RDEF align function --------------------------------------------------------------------------------------
	
	fstream rdef_file_1 (rdef_1, std::ios::in | std::ios::binary);
	fstream rdef_file_2 (rdef_2, std::ios::in | std::ios::binary);
	int number_of_records;
	RDEF_align(rdef_file_1, rdef_file_2, init, data_flow_1, data_flow_2, number_of_records);

	// OUTPUT SETTING ------------------------------------------------------------------------------------------
	string s_date = init.time_tag0.printDate();
	string modulation_scheme = init.mod_scheme_to_string(init.mod_scheme);
	string coding_scheme = init.coding_scheme_to_string(init.coding_scheme);
	string fband = init.frequency_band_to_string(init.Frequency_Band);

	printf("\n --------------------------------------------------\n");
		//print initobject
		printf("InitObject:\n");
		printf("\tweights_mode: to be defined by the user\n");
		printf("\tcomb_scheme: to be defined by the user\n");
		printf("\tmod_scheme: %s\n", modulation_scheme.c_str());
		printf("\tmod_idx: %.6f\n", init.mod_idx);
		printf("\tsc_freq: to be defined by the user\n");
		printf("\tsym_rate: %f\n", init.sym_rate);
		printf("\ttime_span: %d\n", init.time_span);
		printf("\tsampling_rate: %.6f\n", init.sampling_rate);
		printf("\tsample_size: %d\n", init.sample_size);
		printf("\tseconds2skip_A: %d\n",  init.seconds2skip_A);
		printf("\tseconds2skip_B: %d\n",  init.seconds2skip_B);
		printf("\ttime_tag0: %s\n", s_date.c_str()); 
		printf("\ttotal_time_span: %d\n", init.total_time_span);
		printf("\tbuffer_time: %.6f\n", init.buffer_time);
		printf("\tcorr_update_rate: %.6f\n", init.corr_update_rate);
		printf("\tcorr_time: %.6f\n", init.corr_time);
		printf("\tcorr_shift: %d\n", init.corr_shift);
		printf("\tweight_update_rate: %.6f\n", init.weight_update_rate);
		printf("\tfilter_bandwidth: %.6f\n", init.filter_bandwidth);
		printf("\tpll_bandwidth: not defined in this function\n");
		printf("\tacquisition_bw: not defined in this function\n");
		printf("\ttracking_bw: not defined in this function\n");
		printf("\tcoding_scheme: %s\n", coding_scheme.c_str());
		printf("\tn_iterations: not defined in this function\n");
		printf("\tES_N0_t : %.6f dB\n", init.ES_N0_t);
		printf("\tFrequency_Band: %s\n", fband.c_str());
		printf("\trandomizer: not defined in this function\n");
		printf("\tsingle_station: to be defined by the user\n");

	printf("\n --------------------------------------------------\n");
	printf("number_of_records : %d in output of RDEF_align function\n", number_of_records);
		
	return 0;
}
