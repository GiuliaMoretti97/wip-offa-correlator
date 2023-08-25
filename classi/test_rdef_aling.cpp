#include "RDEFFiles_module.h"
#include "FDD_classes.h"
#include "TransferClasses.h"

int main()
{

	// Inizialize Init Object 
	InitObject init;
	//TODO

	// Inizialize DataFlow (1 and 2)
	DataFlow data_flow_1;
	DataFlow data_flow_2;

	// INPUT Files-------------------------------------------------------------------------------------------- 
	//TODO
	// RDEF path
	string rdef_1 = "/home/off-a/OFF-A-input-files/rdef/EXMO/18157/EXMOn001tSsMG11rOPc01-18157073903.prd";
	string rdef_2 = "/home/off-a/OFF-A-input-files/rdef/EXMO/18157/EXMOn001tSsCB11rOPc01-18157073905.prd";
	
	// RDEF align function --------------------------------------------------------------------------------------
	
	fstream rdef_file_1 (rdef_1, std::ios::in | std::ios::binary);
	fstream rdef_file_2 (rdef_2, std::ios::in | std::ios::binary);
	int number_of_records;
	RDEF_align(rdef_file_1, rdef_file_2, init, data_flow_1, data_flow_2, number_of_records);

	// OUTPUT SETTING ------------------------------------------------------------------------------------------
	FILE * out_3;
	out_3 = fopen("./output/InitObj.txt","w");
		
	//TODO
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
		
	return 0;
}
