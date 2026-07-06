
#include "RDEFFiles_module.h"
#include "FDD_classes.h"
#include "TransferClasses.h"
#include "module_FSC.h"
#include "read_utils.h"

int main(int argc, char *argv[]) {

	string mainpath = "/home/off-a/DATA/OFFAIN";
	string rdef_1 = mainpath + "/RDEF/EXMO/EXMOn001tRsNN11rR1c01-26118214531.prd";
        string rdef_2 = mainpath + "/RDEF/EXMO/EXMOn001tRsNN31rR1c01-26118214557.prd";
        string fd_1 = mainpath + "/FDY_CORR/NN10_EXMO_S0027_2026_118_214200_FD";
        string fd_2 = mainpath + "/FDY_CORR/NN30_EXMO_S0027_2026_118_214200_FD";
        int RS = 1666666.667;
        int TC = 4;
        bool single_station = false;
	
	vector<string> file_rdef_a_list;
	vector<string> file_rdef_b_list;
        file_rdef_a_list.push_back(rdef_1);
        file_rdef_b_list.push_back(rdef_2);

	printf("\nTEST Standard FSC CORRELATOR\n");
	int T;
	
	// Inizialize Init Object 
	InitObject init;	
        init.weights_mode = Wmode::Tables;                //input
        init.comb_scheme = COMB_SCHEME::SFSC;           //input
        init.mod_scheme = MOD_SCHEME::GMSK;             //input
        init.mod_idx = asin(1);                         //input
        init.sym_rate = RS;                             //input
        init.acquisition_bw = 1000;      //input
        init.tracking_bw = init.acquisition_bw/2;       //input
        if (TC == 2) {
                init.coding_scheme = CODING_SCHEME::TC1_2;      //input  [1/2 1/4 1/6]
                init.ES_N0_t = -1.66;                           //input [-1.66 -5.74 -7.81] //RS+CC -1.3
        }
        else if (TC == 4) {
                init.coding_scheme = CODING_SCHEME::TC1_4;      //input  [1/2 1/4 1/6]
                init.ES_N0_t = -5.74;                           //input [-1.66 -5.74 -7.81] //RS+CC -1.3
        }
        else if (TC==6) {
                init.coding_scheme = CODING_SCHEME::TC1_6;      //input  [1/2 1/4 1/6]
                init.ES_N0_t = -7.81;                           //input [-1.66 -5.74 -7.81] //RS+CC -1.3
        }
	init.single_station = single_station;	
	
	// Inizialize DataFlow (1 and 2)
	DataFlow data_flow_1;
	DataFlow data_flow_2;

	//output inizialization
	vector<MonitorObject> monitoring;
	DataFlow data_flow_c;

	// INPUT Files-------------------------------------------------------------------------------------------- 
	
	string pf = "/home/giulia/correlatore_nuovo/data/Polyphase_Filter.txt";

	// PRINT DI CHECK
	printf("RDEF_1 = \t %s \n", rdef_1.c_str());
	printf("RDEF_2 = \t %s \n", rdef_2.c_str());
	printf("FD_1 = 	 \t %s \n", fd_1.c_str());
	printf("FD_2 = 	 \t %s \n", fd_2.c_str());
		
	// RDEF align function --------------------------------------------------------------------------------------
	
	DataFlow df1;	
	DataFlow df2;	
	fstream rdef_file_1 (rdef_1, std::ios::in | std::ios::binary);
	fstream rdef_file_2 (rdef_2, std::ios::in | std::ios::binary);
	int num_records = 0;
        RDEF_align_ORCA(file_rdef_a_list, file_rdef_b_list, init, df1, df2, num_records);
	
	rdef_file_1.seekg(0,rdef_file_1.beg);
	rdef_file_2.seekg(0,rdef_file_2.beg);

	printf("\n---------------------------\n");
	init.corr_time = 0.2;
        init.corr_update_rate = 1.0;
	printf("\nInit Structure :\n");
	init.print();
	printf("\n----------------------------\n");
	
	// ------------------------------------------------------------------------------------------------------------
		
	// Polyphase filter matrix	
	ifstream pf_file(pf);
	vector<float> Fvec;
	read_polyphase_filter_matrix(pf_file, Fvec);

	//settings (known)	
	Settings settings;
	settings.C_polyphase = Fvec;
	settings.tau_pre = 0;
	settings.phi_pre = 0;		
	settings.w1_pre = 0.5;
	settings.w2_pre = 0.5;
	
	//init FSC
	FSC myFSC;
	myFSC.is_real_time_job = true;
       	myFSC.ichunk = 0;	
	myFSC.init = init;
	myFSC.set = settings;
	myFSC.time0 = init.time_tag0;
	
	int ts = init.time_span;
	int chunks = floor((init.total_time_span - 2)/ts) + 1;
	printf("MAX NUMBER OF CHUNKS: %d \n", chunks);

	// FD handler ---------------------------------------------------------------------------------------------
	FDD_File FD1(fd_1, true);	
	FDD_File FD2(fd_2, true);
	
	// CICLO SUI CHUNK ------------------------------------------------------------------------------------------------- 	
	int flag_1 = 0;
	int flag_2 = 0;
	int file_iterator = 0;
	//for (int j=0; j<2; j++)
	int j = 0;
	while (flag_1 == 0 && flag_2 == 0 && (j < 4))
	{
		DataFlow data_flow_1;
		DataFlow data_flow_2;

		auto T01 = chrono::steady_clock::now();
		// RDEF read function --------------------------------------------------------------------------------------
	
		if (j == 0)
			init.time_span = ts + 2;
		else init.time_span = ts;
		
		RDEF_read_pro(rdef_file_1, init.seconds2skip_A, init.time_span, data_flow_1, flag_1, file_iterator);	
		RDEF_read_pro(rdef_file_2, init.seconds2skip_B, init.time_span, data_flow_2, flag_2, file_iterator);
		printf("RDEF reader done, flag_1 : %d falg_2 %d \n", flag_1, flag_2);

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

		FDFile_interpolator_bis(FD1, FD2, init, data_flow_1, data_flow_2);
		printf("FD interpolator done \n");
		data_flow_1.chunk_header.weight = 0.5;
		data_flow_2.chunk_header.weight = 0.5;

		// -------------------------------------------------------------------------------------------------------
			
		auto T02 = chrono::steady_clock::now();
		auto elapsed_0 = std::chrono::duration_cast<std::chrono::microseconds>(T02- T01).count();
				
		if (flag_1 == 0 && flag_2 == 0) 
		{
			printf("**************** RUN CHUNK %d *****************\n", j);
	  		
			auto T1 = chrono::steady_clock::now(); 
		
			myFSC.RUN(data_flow_1, data_flow_2, data_flow_c, monitoring);

			auto T2 = chrono::steady_clock::now();
		
			auto elapsed_21 = std::chrono::duration_cast<std::chrono::microseconds>(T2- T1).count();
	
			printf("************************************************\n");
		
		}

		int ns = monitoring.size();		
		j++;
	}
		

	rdef_file_1.close();
	rdef_file_2.close();	
	printf("\n...End of Correlator...\n");

	return 0;

}