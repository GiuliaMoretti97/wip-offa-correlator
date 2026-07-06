#include "./rdef_utils/CorrTime.h"

// Function Call
/*
	make find_tcorr
	./find_tcorr sampling_rate  symbol_rate  coding_scheme  modulation_scheme  modulation_index
	sampling_rate (double)
	symbol_rate (double)
	coding_scheme (int : 2, 4, 6)
	modulation_cheme (string : GMSK, SPL, BPSK)
	modulation_index (double)

*/

int main(int argc, char* argv[])
{	
	double fs = atof(argv[1]);
	double Rs = atof(argv[2]);
	double coding = atoi(argv[3]);
	std::string modulation_scheme = argv[4];
	double modulation_index = atof(argv[5]);
	
	// Init Object
	InitObject init;
	init.weights_mode = Wmode::Tool;	 //input
	init.sym_rate = Rs;		 	 //input
	init.sampling_rate = fs;		 //filled in RDEF_align
	// Coding   [-1.66 -5.74 -7.81] 
	if (coding == 2) {
		init.coding_scheme = CODING_SCHEME::TC1_2;
		init.ES_N0_t = -1.66; 			 
	}
	else if (coding == 4) {
		init.coding_scheme = CODING_SCHEME::TC1_4;
		init.ES_N0_t = -5.74; 			 
	}
	else if (coding == 6) {
		init.coding_scheme = CODING_SCHEME::TC1_6;
		init.ES_N0_t = -7.81; 			 
	}
	else {
		throw std::runtime_error("Unknown coding scheme");	 
	}
	// Modulation 
	if (modulation_scheme == "GMSK") {
		init.comb_scheme = COMB_SCHEME::SFSC;	 //input 
		init.mod_scheme = MOD_SCHEME::GMSK;
		init.mod_idx = asin(1);			 //input
	}
	else if (modulation_scheme == "SPL") {
		init.comb_scheme = COMB_SCHEME::SFSC;	 //input
		init.mod_scheme = MOD_SCHEME::PCM_PM_SP_L;
		init.mod_idx = 	modulation_index;	 //input
	
	}
	else if (modulation_scheme == "BPSK") {
		init.comb_scheme = COMB_SCHEME::FFSC;	 //input
		init.mod_scheme = MOD_SCHEME::PCM_PSK_PM;
		init.mod_idx = modulation_index;	 //input
	}
	else {
		throw std::runtime_error("Unknown modulation scheme");
	}
	

	// compute
	double Loss;
	double Tcorr = compute_correlation_time(init, Loss);
	init.corr_time = Tcorr;
        init.corr_update_rate = max(1.0, Tcorr);
        init.weight_update_rate = 300; 

	// output
	if (modulation_scheme == "GMSK") {
		std::cout << " *** GMSK *** " << std::endl;
		std::cout << "Sapling Rate [Hz] " << init.sampling_rate << std::endl;
		std::cout << "Symbol Rate [Hz] " << init.sym_rate << std::endl;
		std::cout << "Coding scheme " << init.coding_scheme_to_string(init.coding_scheme) << std::endl;
		std::cout << "Correlation Time [s] " << init.corr_time << std::endl;
		std::cout << "Correlation Update Rate [s] " << init.corr_update_rate << std::endl;
		std::cout << "Weight Update Rate [s] " << init.weight_update_rate << std::endl;
	}
	if (modulation_scheme == "SPL") {
		std::cout << " *** SPL *** " << std::endl;
		std::cout << "Sapling Rate [Hz] " << init.sampling_rate << std::endl;
		std::cout << "Symbol Rate [Hz] " << init.sym_rate << std::endl;
		std::cout << "Coding scheme " << init.coding_scheme_to_string(init.coding_scheme) << std::endl;
		std::cout << "Correlation Time [s] " << init.corr_time << std::endl;
		std::cout << "Correlation Update Rate [s] " << init.corr_update_rate << std::endl;
		std::cout << "Weight Update Rate [s] " << init.weight_update_rate << std::endl;
	}
	if (modulation_scheme == "BPSK") {
		std::cout << " *** BPSK *** " << std::endl;
		std::cout << "Sapling Rate [Hz] " << init.sampling_rate << std::endl;
		std::cout << "Symbol Rate [Hz] " << init.sym_rate << std::endl;
		std::cout << "Coding scheme " << init.coding_scheme_to_string(init.coding_scheme) << std::endl;
		std::cout << "Correlation Time [s] " << init.corr_time << std::endl;
		if (init.sampling_rate > 1e6) {
			std::cout << "Phi update Rate [s] " << init.corr_update_rate << std::endl;
			std::cout << "Tau update Rate [s] " << init.corr_update_rate << std::endl;
		}
		else {
			std::cout << "Phi update Rate [s] " << init.corr_update_rate << std::endl;
			std::cout << "No Tau update " << std::endl;
		}
		std::cout << "Weight Update Rate [s] " << init.weight_update_rate << std::endl;
	}
        
	return 0;
}