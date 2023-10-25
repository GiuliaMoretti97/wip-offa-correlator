#include "RDEFFiles_module.h"
#include "TransferClasses.h"
#include "FDD_classes.h"




int main()
{
	

	printf("\nTEST FD File interpolator function\n");

	FILE * out_1 = fopen("./output/fd_test.txt", "w");
	FILE * out_2 = fopen("./output/fd_pol_test.txt", "w");


	// Inizialize Init Object 
	InitObject init;
	init.mod_scheme = MOD_SCHEME::GMSK;
	init.mod_idx = asin(1);
	init.sym_rate = 40000000;
	init.sc_freq = -1;
	init.coding_scheme = CODING_SCHEME::TC1_2;
	init.ES_N0_t = -1.66;	

	double fc = 8.4e+09;
	double fs = 1000000;
	int nbits = 8; 
	double c0 = 8400000000;
	double c1 = 15.0;
	double c2 = 0.001;
	int sim_time = 10;
	int reg_delay = 0;
	double p0 = 1000;
	double p1 = 0.45;
	double p2 = 0.000015;
	double el = 30;
	
	DataFlow df1;
	DataFlow df2;

	printf("\nConfiguration : \n");
	printf("Modulation Scheme : GMSK BT = 0.5\n");
	printf("Coding Scheme : TC 1/2 k=8920\n");
	printf("Carrier Frequency : %.6f Hz\n", fc);
	printf("Sampling Rate: %f Hz\n", fs);
	printf("Registration Delay : %d\n", reg_delay);
	printf("Quantization Bits: %d\n", nbits);
	printf("Simulation Time : %d s\n", sim_time);
	printf("Dynamic polynomial coefficient 0: %f km\n", p0);
	printf("Dynamic polynomial coefficient 1: %f km/s\n", p1);
	printf("Dynamic polynomial coefficient 2: %e km/s^2\n", p2);
	printf("Simulated mean Elevation : %f deg\n", el);
	
	// INPUT Files-------------------------------------------------------------------------------------------- 
	
	string rdef_1 = "/home/giulia/SIMULATOR/sub-rdr-02_02/SIMSn001tSsMG11r00c01-23001101010.prd";
	string rdef_2 = "/home/giulia/SIMULATOR/sub-rdr-02_02/SIMSn001tSsCB11r00c01-23001101010.prd";
	string fd_1 = "/home/giulia/SIMULATOR/sub-rdr-02_02/MG11_SIMS_S2023_2023_001_101000_FD";
	string fd_2 = "/home/giulia/SIMULATOR/sub-rdr-02_02/CB11_SIMS_S2023_2023_001_101000_FD";
	printf("Input RDEF file_1 : %s \n", rdef_1.c_str());
	printf("Input RDEF file_2 : %s \n", rdef_2.c_str());
	printf("Input FD file_1 : %s \n", fd_1.c_str());
	printf("Input FD file_2 : %s \n", fd_2.c_str());
	
	// RDEF align function --------------------------------------------------------------------------------------
	fstream rdef_file_1 (rdef_1, std::ios::in | std::ios::binary);
	fstream rdef_file_2 (rdef_2, std::ios::in | std::ios::binary);
	int number_of_records;
	RDEF_align(rdef_file_1, rdef_file_2, init, df1, df2, number_of_records);
	rdef_file_1.seekg(0,rdef_file_1.beg);
	rdef_file_2.seekg(0,rdef_file_2.beg);
	printf("\nRDEF align function done\n");
	
	int chunks = 2;
	printf("Process divided into %d chunks of %d records", chunks, init.time_span);

	int flag_1 = 0;
	int flag_2 = 0;
	DataFlow data_flow_1;
	DataFlow data_flow_2;
	for (int iter =0; iter<chunks; iter++)
	{
		printf("\n********** Iteration %d *********\n", iter);
		data_flow_1 = {};
		data_flow_2 = {};

		// RDEF read function --------------------------------------------------------------------------------------
		int file_iterator = 0;
		RDEF_read_pro(rdef_file_1, init.seconds2skip_A, init.time_span, data_flow_1, flag_1, file_iterator);	
		RDEF_read_pro(rdef_file_2, init.seconds2skip_B, init.time_span, data_flow_2, flag_2, file_iterator);

		// FD handler ---------------------------------------------------------------------------------------------
		
		// manually fill table
		
		FDD_File FD1(fd_1);	
		FDD_File FD2(fd_2);

		// X band CD=90%	
		FD1.tw.El_Loss = {5.0, 10.0, 15.0, 20.0, 30.0, 35.0, 50.0, 90.0};
		FD2.tw.El_Loss = {5.0, 10.0, 15.0, 20.0, 30.0, 35.0, 50.0, 90.0};
		FD1.tw.El_Temp = {5.0, 10.0, 15.0, 20.0, 30.0, 35.0, 50.0, 90.0};
		FD2.tw.El_Temp = {5.0, 10.0, 15.0, 20.0, 30.0, 35.0, 50.0, 90.0};
		FD1.tw.Loss = {0.625, 0.275, 0.174, 0.127, 0.084, 0.072, 0.053, 0.040};
		FD2.tw.Loss = {0.799, 0.357, 0.228, 0.168, 0.112, 0.097, 0.072, 0.055};
		FD1.tw.Temp = {59.5, 44.1, 38.1, 35.1, 32.0, 32.2, 30.0, 29.2};
		FD2.tw.Temp = {62.0, 42.3, 34.8, 31.0, 27.1, 26.1, 24.5, 23.5};
		FD1.tw.Gain = 69.0;
		FD2.tw.Gain = 69.0;
	
		printf("\nStarting FD File interpolator function \n");

		FDFile_interpolator_bis(FD1, FD2, init, data_flow_1, data_flow_2);
	
		printf("FD File interpolator function done \n");

		double d0, d1, d2;
		double tau;
		double t;
		for (int rec=0; rec<data_flow_2.chunk_header.nrecords; rec++)
		{
			d0 = data_flow_2.records[rec].header.dynamics_polynomial[0];
			d1 = data_flow_2.records[rec].header.dynamics_polynomial[1];
			d2 = data_flow_2.records[rec].header.dynamics_polynomial[2];
		
			fprintf(out_2, "%d\t%.15f\t%.15f\t%.15f\n", data_flow_2.records[rec].header.timetag0_sod, d0, d1, d2);
		
			if (iter == 0)
			{
				for (int ind=0; ind<100; ind++)
				{
					t = double(ind)/100.0;
					tau = d0 + d1*t + d2*t*t;
					double rho = p0 + p1*t + p2*t*t;
					double a = p2;
					double b = p1 + 2.0*p2*t - 299792.458;
					double tau_teo = (-b-sqrt(b*b-(4.0*a*rho)))/(2.0*a);
					double err = tau_teo - tau;
					fprintf(out_1, "%-.6f\t%.15f\t%.15f\t\t%.10e\n", t, tau, tau_teo, err);
				}
			}
		}

		printf("\nOUTPUT DATA FLOW (FIRST RECORD)\n");
		printf("---------- Data Flow 1 (MG) ----------\n");
		data_flow_1.print();
		printf("---------- Data Flow 1 (CB) ----------\n");
		data_flow_2.print();
	}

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

	rdef_file_1.close();
	rdef_file_2.close();

	return 0;
}
