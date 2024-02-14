
#include "RDEFFiles_module.h"
#include "FDD_classes.h"
#include "TransferClasses.h"
#include "module_FSC.h"
#include "read_utils.h"

int main(int argc, char *argv[])
{
	string rdef_1 = argv[1];
        string rdef_2 = argv[2];
        string fd_1 = argv[3];
        string fd_2 = argv[4];
        int RS = atoi(argv[5]);
        int TC = atoi(argv[6]);
        bool single_station = atoi(argv[7]);
	
	vector<string> file_rdef_a_list;
	vector<string> file_rdef_b_list;
        file_rdef_a_list.push_back(rdef_1);
        file_rdef_b_list.push_back(rdef_2);

	printf("\nTEST Standard FSC CORRELATOR\n");
	int T;
	
	// Inizialize Init Object 
	
	InitObject init;	
        init.weights_mode = Wmode::Tool;                //input
        init.comb_scheme = COMB_SCHEME::SFSC;           //input
        init.mod_scheme = MOD_SCHEME::GMSK;             //input
        init.mod_idx = asin(1);                         //input
        init.sym_rate = RS;                             //input
        init.acquisition_bw = init.sym_rate/10000;      //input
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
	
	// OUTPUT FILES --------------------------------------------------------------------------------------------
	FILE * out_1;
	FILE * out_2;
	FILE * out_4;
	FILE * out_5;
	FILE * out_6;

	out_4 = fopen("./output/elapsed.txt","w");
	out_5 = fopen("./output/latency.txt","w");
	out_6 = fopen("./output/monitor.txt","w");
	
	// RDEF align function --------------------------------------------------------------------------------------
	
	DataFlow df1;	
	DataFlow df2;	
	fstream rdef_file_1 (rdef_1, std::ios::in | std::ios::binary);
	fstream rdef_file_2 (rdef_2, std::ios::in | std::ios::binary);
	int num_records = 0;
        RDEF_align(file_rdef_a_list, file_rdef_b_list, init, df1, df2, num_records);
	
	rdef_file_1.seekg(0,rdef_file_1.beg);
	rdef_file_2.seekg(0,rdef_file_2.beg);

	printf("\n---------------------------\n");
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
       	myFSC.ichunk = 0;	
	myFSC.init = init;
	myFSC.set = settings;
	myFSC.time0 = init.time_tag0;
	
	int ts = init.time_span;
	int chunks = floor((init.total_time_span - 2)/ts) + 1;
	printf("MAX NUMBER OF CHUNKS: %d \n", chunks);

	double Elapsed_time[chunks] = {};
	double Lat_time[chunks] = {};
	double tot_elapsed_time = 0.0;
	double tot_latency = 0.0;
	
	
	// CICLO SUI CHUNK ------------------------------------------------------------------------------------------------- 	
	int flag_1 = 0;
	int flag_2 = 0;
	int file_iterator = 0;
	//for (int j=0; j<2; j++)
	int j = 0;
	while (flag_1 == 0 && flag_2 == 0)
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

		// FD handler ---------------------------------------------------------------------------------------------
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

		FDFile_interpolator_bis(FD1, FD2, init, data_flow_1, data_flow_2);
	
		printf("FD interpolator done \n");
		
		// TODO
		data_flow_1.chunk_header.weight = 0.5;
		data_flow_2.chunk_header.weight = 0.5;

		// -------------------------------------------------------------------------------------------------------
			
		auto T02 = chrono::steady_clock::now();
		auto elapsed_0 = std::chrono::duration_cast<std::chrono::microseconds>(T02- T01).count();
		Lat_time[j] = elapsed_0;
		tot_latency += elapsed_0;
		fprintf(out_5, "%-3d\t\t%.6f \n", j, Lat_time[j]);
		
		//FSC class update
			
		// FSC RUN
		
		if (flag_1 == 0 && flag_2 == 0) 
		{
			printf("**************** RUN CHUNK %d *****************\n", j);
	  		
			auto T1 = chrono::steady_clock::now(); 
		
			myFSC.RUN(data_flow_1, data_flow_2, data_flow_c, monitoring);

			//for (int sub=0; sub<myFSC.subchunk.size(); sub++)
			//{
			//	for (int ind=myFSC.subchunk[sub].start; ind<myFSC.subchunk[sub].end; ind++) 
			//	{
			//		float i1 = real(myFSC.signal_1.samples[ind]);
			//		float q1 = imag(myFSC.signal_1.samples[ind]);
			//		float i2 = real(myFSC.signal_2.samples_rotated[ind]);
			//		float q2 = imag(myFSC.signal_2.samples_rotated[ind]);
			//		fprintf(out_1, "%f\t%f\n", i1, q1);
			//		fprintf(out_2, "%f\t%f\n", i2, q2);
			//	}
			//}
			auto T2 = chrono::steady_clock::now();
		
			auto elapsed_21 = std::chrono::duration_cast<std::chrono::microseconds>(T2- T1).count();
		
			Elapsed_time[j] = elapsed_21;
			tot_elapsed_time += elapsed_21;

			printf("************************************************\n");
		
			fprintf(out_4, "%-3d\t\t%.6f \n", j, Elapsed_time[j]);
		}

		int ns = monitoring.size();
		for (int ind=0; ind<ns; ind++)
		{
			fprintf(out_6, "%-d\t%d\t%d\t%d\t\t%3.6f\t\t%3.4f\t\t%3.4e\t\t%3.4e\t\t%.4f\t\t%.4f\t\t%.4f\n", ind, monitoring[ind].timetag_year, monitoring[ind].timetag_doy, monitoring[ind].timetag_sod, monitoring[ind].timetag_pico, monitoring[ind].maxcorr, monitoring[ind].res_phase, monitoring[ind].res_delay,  monitoring[ind].SNR_1, monitoring[ind].SNR_2, monitoring[ind].SNR_c);
		}	
		
		
			
			
/*  		// print data flow info in a file
		fprintf(out_1, "%-22s %d \n", " --- CHUNK HEADER --- ",j);
		fprintf(out_1, "%-22s \t %d \n", "nrecords", data_flow_1.chunk_header.nrecords);
		fprintf(out_1, "%-22s \t %.6f \n", "carrier offset", data_flow_1.chunk_header.carrier_offset);	
		fprintf(out_1, "%-22s \t %.6f \n", "carrier rate", data_flow_1.chunk_header.carrier_rate);	
		fprintf(out_1, "%-22s \t %d \n", "nBitQ_in", data_flow_1.chunk_header.nBitQ_in);	
		fprintf(out_1, "%-22s \t %d \n", "nBitQ_out", data_flow_1.chunk_header.nBitQ_out);	
		fprintf(out_1, "%-22s \t %d \n", "weight", data_flow_1.chunk_header.weight);	 
	

 		fprintf(out_2, "%-22s %d \n", " --- CHUNK HEADER --- ",j);
		fprintf(out_2, "%-22s \t %d \n", "nrecords", data_flow_2.chunk_header.nrecords);
		fprintf(out_2, "%-22s \t %.6f \n", "carrier offset", data_flow_2.chunk_header.carrier_offset);	
		fprintf(out_2, "%-22s \t %.6f \n", "carrier rate", data_flow_2.chunk_header.carrier_rate);	
		fprintf(out_2, "%-22s \t %d \n", "nBitQ_in", data_flow_2.chunk_header.nBitQ_in);	
		fprintf(out_2, "%-22s \t %d \n", "nBitQ_out", data_flow_2.chunk_header.nBitQ_out);
		fprintf(out_2, "%-22s \t %d \n", "weight", data_flow_2.chunk_header.weight); 	
		
		if (flag_1 ==0 && flag_2 == 0)
		{
			T = init.time_span;
			for (int i=0; i<int(T); i++)
			{
				fprintf(out_1, "\n----- Record %d Header -----\n", i+1);
				fprintf(out_1, "%-s\t\t%d \n", "Time Tag Year:", data_flow_1.records[i].header.timetag0_year);
				fprintf(out_1, "%-s\t\t%d \n", "Time Tag DOY:", data_flow_1.records[i].header.timetag0_doy);
				fprintf(out_1, "%-s\t\t%d \n", "Time Tag SOD:", data_flow_1.records[i].header.timetag0_sod);
				fprintf(out_1, "%-s\t\t%.6f \n", "Time Tag PICO:", data_flow_1.records[i].header.timetag0_pico);
				fprintf(out_1, "%-s\t\t%d \n", "nsamples", data_flow_1.records[i].header.nsamples);
				fprintf(out_1, "%-s\t\t%.6f \n", "RF_to_CH", data_flow_1.records[i].header.RFtoCHfreq);
				fprintf(out_1, "%-s\t\t%.6f \n", "c0_coeff", data_flow_1.records[i].header.phase_polynomial[0]);
				fprintf(out_1, "%-s\t\t%.6f \n", "c1_coeff", data_flow_1.records[i].header.phase_polynomial[1]);
				fprintf(out_1, "%-s\t\t%.6f \n", "c2_coeff", data_flow_1.records[i].header.phase_polynomial[2]);
				fprintf(out_1, "%-s\t\t%.6f \n", "c3_coeff", data_flow_1.records[i].header.phase_polynomial[3]);
				fprintf(out_1, "%-s\t\t%.6e \n", "dyn coeff0", data_flow_1.records[i].header.dynamics_polynomial[0]);
				fprintf(out_1, "%-s\t\t%.6e \n", "dyn coeff1", data_flow_1.records[i].header.dynamics_polynomial[1]);
				fprintf(out_1, "%-s\t\t%.6e \n", "dyn coeff2", data_flow_1.records[i].header.dynamics_polynomial[2]);
				fprintf(out_1, "\n----- First samples[I,Q]-----\n");
				for (int ind=0; ind<20; ind+=2)
				{
					fprintf(out_1, "%-d\t%d\n", data_flow_1.records[i].data.samples[ind], data_flow_1.records[i].data.samples[ind+1]); 
				}


				fprintf(out_2, "\n----- Record %d Header -----\n", i+1);
				fprintf(out_2, "%-s\t\t%d \n", "Time Tag Year:", data_flow_2.records[i].header.timetag0_year);
				fprintf(out_2, "%-s\t\t%d \n", "Time Tag DOY:", data_flow_2.records[i].header.timetag0_doy);
				fprintf(out_2, "%-s\t\t%d \n", "Time Tag SOD:", data_flow_2.records[i].header.timetag0_sod);
				fprintf(out_2, "%-s\t\t%.6f \n", "Time Tag PICO:", data_flow_2.records[i].header.timetag0_pico);
				fprintf(out_2, "%-s\t\t%d \n", "nsamples", data_flow_2.records[i].header.nsamples);
				fprintf(out_2, "%-s\t\t%.6f \n", "RF_to_CH", data_flow_2.records[i].header.RFtoCHfreq);
				fprintf(out_2, "%-s\t\t%.6f \n", "c0_coeff", data_flow_2.records[i].header.phase_polynomial[0]);
				fprintf(out_2, "%-s\t\t%.6f \n", "c1_coeff", data_flow_2.records[i].header.phase_polynomial[1]);
				fprintf(out_2, "%-s\t\t%.6f \n", "c2_coeff", data_flow_2.records[i].header.phase_polynomial[2]);
				fprintf(out_2, "%-s\t\t%.6f \n", "c3_coeff", data_flow_2.records[i].header.phase_polynomial[3]);
				fprintf(out_2, "%-s\t\t%.6e \n", "dyn coeff0", data_flow_2.records[i].header.dynamics_polynomial[0]);
				fprintf(out_2, "%-s\t\t%.6e \n", "dyn coeff1", data_flow_2.records[i].header.dynamics_polynomial[1]);
				fprintf(out_2, "%-s\t\t%.6e \n", "dyn coeff2", data_flow_2.records[i].header.dynamics_polynomial[2]);
				fprintf(out_2, "\n----- First samples[I,Q]-----\n");
				for (int ind=0; ind<20; ind+=2)
				{
					fprintf(out_2, "%-d\t%d\n", data_flow_2.records[i].data.samples[ind], data_flow_2.records[i].data.samples[ind+1]); 
				}


			} 
		}

		fprintf(out_3," \n --- CHUNK HEADER of combined signal : iteration %d --- \n",j);
		fprintf(out_3, "%-22s \t %d \n", "nrecords", data_flow_c.chunk_header.nrecords);
		fprintf(out_3, "%-22s \t %.6f \n", "carrier offset", data_flow_c.chunk_header.carrier_offset);	
		fprintf(out_3, "%-22s \t %.6f \n", "carrier rate", data_flow_c.chunk_header.carrier_rate);	
		fprintf(out_3, "%-22s \t %d \n", "nBitQ_in", data_flow_c.chunk_header.nBitQ_in);	
		fprintf(out_3, "%-22s \t %d \n", "nBitQ_out", data_flow_c.chunk_header.nBitQ_out);	
		for (int i=0; i<data_flow_c.records.size(); i++)
		{

			fprintf(out_3, "\n----- Record %d Header of Combined Signal -----\n", i+1);
			fprintf(out_3, "%-s\t\t%d \n", "Time Tag Year:", data_flow_c.records[i].header.timetag0_year);
			fprintf(out_3, "%-s\t\t%d \n", "Time Tag DOY:", data_flow_c.records[i].header.timetag0_doy);
			fprintf(out_3, "%-s\t\t%d \n", "Time Tag SOD:", data_flow_c.records[i].header.timetag0_sod);
			fprintf(out_3, "%-s\t\t%.6f \n", "Time Tag PICO:", data_flow_c.records[i].header.timetag0_pico);
			fprintf(out_3, "%-s\t\t%d \n", "nsamples", data_flow_c.records[i].header.nsamples);
			fprintf(out_3, "%-s\t\t%.6f \n", "carrier level", data_flow_c.records[i].header.carrier_level);
			fprintf(out_3, "\n----- First samples of the combined record [I,Q]-----\n");
			for (int ind=0; ind<20; ind+=2)
			{
				fprintf(out_3, "%-d\t%d\n", data_flow_c.records[i].data.samples[ind], data_flow_c.records[i].data.samples[ind+1]); 
			}
		}  */
	
		j++;
	}
	

	fprintf(out_4, "%-3s\t\t%.6f \n", "TOT", tot_elapsed_time);
	fprintf(out_5, "%-3s\t\t%.6f \n", "MEAN", tot_latency/double(chunks));
	

	rdef_file_1.close();
	rdef_file_2.close();	
	printf("\n...End of Correlator...\n");

	return 0;
}
