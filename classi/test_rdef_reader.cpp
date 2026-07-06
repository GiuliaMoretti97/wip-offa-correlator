#include "RDEFFiles_module.h"
#include "TransferClasses.h"

int main()
{
	FILE * out_1 = fopen("./output/iq_from_rdef.txt", "w");

	printf("\n----------------------------------------------------------------------------\n");
	printf("\nRDEF_read_pro(...)\n");
	printf("INPUT: \n");
	printf("\tfstream &file\t\topened RDEF file\n");
	printf("\tint s2skip\t\tnumber of seconds to skip in reading (from init obj)\n");
	printf("\tint T\t\tnumber of seconds to read (from inti obj)\n");
	printf("\tint file_iteraotr\t\titerator of the RDEF file\n");
	printf("INPUT/OUTPUT\n");		
	printf("\tDataFlow &data_flow\t\tDataFlow object filled with data from RDEF\n"); 
	printf("\tint flag \n");
	printf("\t\t0 : Data Flow completed, do not need another file\n");
	printf("\t\t1 : Data Flow completed, file at its end \n");
	printf("\t\t-1: Data Flow not completed, need a new file\n");
	printf("\n----------------------------------------------------------------------------\n");

	// Inizialize DataFlow (1 and 2)
	DataFlow data_flow_1;
	
	// INPUT SETTING -------------------------------------------------------------------------------------------- 
	int seconds2skip = 0;
	int time_span = 10;
	string path_1 = "/home/giulia/DEMOD/version_4/Demod_SourceSet_2023_08_22/GMSKDemod/SIMSSC/SOLOn001tSsTT11r00c01-24127100000.prd";
	//string path_1 = "/home/giulia/SIMULATOR/sub-rdr-01_01/SIMFn001tSsES01r00c01-20023073800.prd";
	fstream file_1 (path_1, std::ios::in | std::ios::binary);

	// RDEF READER (FUNCTION CALL) -----------------------------------------------------------------------------	
	file_1.seekg(0,file_1.beg);
	int flag_1 = 0;
	int fi_1 = 0;
	// --------------------------------------------------------------------------------------------------------
	// data_flow_1 is empty 

		printf("\nConfiguration :\n");
		printf("Input file path_1 (string) : %s \n", path_1.c_str());
		printf("Testing RDEF_read_pro(file_1, seconds2skip, time_span, data_flow_1, flag_1, fi_1);\n");
		printf("Inputs : \n");
		printf("\tfile_1 : fstream file_1 (path_1, std::ios::in | std::ios::binary);\n");
		printf("\tseconds2skip = %d \n", seconds2skip);
		printf("\ttime_span = %d \n", time_span);
		printf("\tflag_1 : %d \n", flag_1);
		printf("\tfile iterator : %d \n", fi_1);

		while (flag_1 == 0)
		{
			data_flow_1 = {};	
			RDEF_read_pro(file_1, seconds2skip, time_span, data_flow_1, flag_1, fi_1);

			printf("\n*** OUTPUT DATA FLOW ***\n");
			printf("Chunk header:\n");
			printf("nrecords\t\t%d\n", data_flow_1.chunk_header.nrecords);
			printf("is_symbolstream\t\t%d\n", data_flow_1.chunk_header.is_symbolstream);
			printf("carrier_offset\t\t not defined with this function\n");
			printf("carrier_rate\t\t not defined with this function\n");
			printf("weight\t\t not defined with this function\n");
			printf("nBitQ_in\t\t%d\n", data_flow_1.chunk_header.nBitQ_in);
			printf("nBitQ_out\t\t not defined with this function\n");
			for (int rec=0; rec<time_span; rec++)
			{
				printf("\nRecord num. %d\n", rec);
				printf("timetag0_year : %d\n", data_flow_1.records[rec].header.timetag0_year);
				printf("timetag0_doy : %d\n", data_flow_1.records[rec].header.timetag0_doy);
				printf("timetag0_sod : %d\n", data_flow_1.records[rec].header.timetag0_sod);
				printf("timetag0_pico : %12.0f\n", data_flow_1.records[rec].header.timetag0_pico);
				printf("nsamples : %d\n", data_flow_1.records[rec].header.nsamples);
				printf("RFtoCHfreq : %.9f\n", data_flow_1.records[rec].header.RFtoCHfreq);
				for (int i=0; i<4; i++)
				{
					printf("phase_polynomial[%d] : %.9f\n",i, data_flow_1.records[rec].header.phase_polynomial[i]);
				}
				for (int i=0; i<3; i++)
				{
					printf("dynamics_polynomial[%d] : %.9f\n",i, data_flow_1.records[rec].header.dynamics_polynomial[i]);
				}
				printf("Demodulator lock status not defined with this function\n");
				printf("Carrier Level not defined with this function\n");
				printf("Quantization facotr not defined with this function\n");
				printf("Es/N0 not defined with this function\n");
				printf("start_index not defined with this function\n");
				printf("end_index not defined with this function\n");

				printf("\nMax and Min of two's complement of data samples:\n");
				int min = *min_element(data_flow_1.records[rec].data.samples.begin(), data_flow_1.records[rec].data.samples.end());
				int max = *max_element(data_flow_1.records[rec].data.samples.begin(), data_flow_1.records[rec].data.samples.end());
				printf("Max: %d \t Min: %d\n", max, min);
				
				// samples
				//if (rec==0)
				//{
				//	for (int ind=0; ind<2*data_flow_1.records[rec].header.nsamples; ind+=2)
				//	{
				//		fprintf(out_1, "%-d\t\t%d\n", data_flow_1.records[rec].data.samples[ind], data_flow_1.records[rec].data.samples[ind+1]);
				//	}
				//}

			}
			printf("\n");
			printf("Flag : %d \n", flag_1);
			printf("File iterator : %d \n", fi_1);

		}
	// ---------------------------------------------------------------------------------------------------------
	printf("\nRFED reader done!\n");
	file_1.close();	
	
	
	return 0;
}
