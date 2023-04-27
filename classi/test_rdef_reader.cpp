#include "RDEFFiles_module.h"

int main()
{
	
	// INPUT SETTING -------------------------------------------------------------------------------------------- 
	
	string path_1 = "/home/off-a/OFF-A-input-files/rdef/EXMO/18157/EXMOn001tSsMG11rOPc01-18157073903.prd";
	string path_2 = "/home/off-a/OFF-A-input-files/rdef/EXMO/18157/EXMOn001tSsCB11rOPc01-18157073905.prd";
	
	fstream file_1 (path_1, std::ios::in | std::ios::binary);
	fstream file_2 (path_2, std::ios::in | std::ios::binary);

	double B;
	int s2skip[2];
	int time_span;
	TimeTag time_tag0;
	rdef_align(path_1, path_2, B, s2skip, time_tag0, time_span);
	
	int T = 5;
	
	// ----------------------------------------------------------------------------------------------------------
	

	// OUTPUT SETTING ------------------------------------------------------------------------------------------
	FILE * out_1;
	FILE * out_2;
	FILE * bitw_1;
	FILE * bitw_2;
	out_1 = fopen("./output/rdef_out_1.txt","w");	
	out_2 = fopen("./output/rdef_out_2.txt","w");
	bitw_1 = fopen("./output/rdef_32bitw_1.txt", "w");	
	bitw_2 = fopen("./output/rdef_32bitw_2.txt", "w");	
	
	DataFlow data_flow_1;
	DataFlow data_flow_2;
	
	// RDEF READER (FUNCTION CALL) -----------------------------------------------------------------------------	
	RDEF_read(file_1, s2skip[0], T, data_flow_1);
	RDEF_read(file_2, s2skip[1], T, data_flow_2);
	// ---------------------------------------------------------------------------------------------------------
	
	// OUTPUT CHECK ---------------------------------------------------------------------------------------------
	
	TimeTag tt1;
	for (int i=0; i<T; i++)
	{	
		tt1.year = data_flow_1.records[i].header.timetag0_year;
		tt1.doy = data_flow_1.records[i].header.timetag0_doy;
		tt1.sod = data_flow_1.records[i].header.timetag0_sod;
		tt1.pico = data_flow_1.records[i].header.timetag0_pico;
		string s = tt1.printDate();
		double rf2ch = data_flow_1.records[i].header.RFtoCHfreq;
		double c0 = data_flow_1.records[i].header.phase_polynomial[0];
		double c1 = data_flow_1.records[i].header.phase_polynomial[1];
		double c2 = data_flow_1.records[i].header.phase_polynomial[2];
		double c3 = data_flow_1.records[i].header.phase_polynomial[3];
		int nbits = data_flow_1.chunk_header.sample_size;

		fprintf(out_1, "%-s \t %d \t %.10f \t %.10f \t %.10f \t %.10f \t %.10f \n", s.c_str(), data_flow_1.records[i].header.nsamples, rf2ch, c0, c1, c2, c3);
		
		vector< complex<int> > unpacked_samples;
		unpack_function(nbits, data_flow_1.records[i].data.samplesI, unpacked_samples);
			
		for (int k=0; k<unpacked_samples.size(); k++)
		{
			fprintf(bitw_1, "(%-d, \t %d) \n", 2*real(unpacked_samples[k])+1, 2*imag(unpacked_samples[k])+1 );
		}
		
	}	


	TimeTag tt2;
	for (int i=0; i<T; i++)
	{	
		tt2.year = data_flow_2.records[i].header.timetag0_year;
		tt2.doy = data_flow_2.records[i].header.timetag0_doy;
		tt2.sod = data_flow_2.records[i].header.timetag0_sod;
		tt2.pico = data_flow_2.records[i].header.timetag0_pico;
		string s = tt2.printDate();
		double rf2ch = data_flow_2.records[i].header.RFtoCHfreq;
		double c0 = data_flow_2.records[i].header.phase_polynomial[0];
		double c1 = data_flow_2.records[i].header.phase_polynomial[1];
		double c2 = data_flow_2.records[i].header.phase_polynomial[2];
		double c3 = data_flow_2.records[i].header.phase_polynomial[3];
		int nbits = data_flow_2.chunk_header.sample_size;

		fprintf(out_2, "%-s \t %d \t %.10f \t %.10f \t %.10f \t %.10f \t %.10f \n", s.c_str(), data_flow_2.records[i].header.nsamples, rf2ch, c0, c1, c2, c3);


		vector< complex<int> > unpacked_samples;
		unpack_function(nbits, data_flow_2.records[i].data.samplesI, unpacked_samples);
			
		for (int k=0; k<unpacked_samples.size(); k++)
		{
			fprintf(bitw_2, "(%-d, \t %d) \n", 2*real(unpacked_samples[k])+1, 2*imag(unpacked_samples[k])+1 );
		}
	}
	
	
	return 0;
}
