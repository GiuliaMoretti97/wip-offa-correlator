#include "STDM.h"
#include <string>
// STDM First Date (2025, 1, 16, 0, 0, 0.000)

int main() {
	
	// DOY 198
	int sod = 32400;
        int doy = 317;
	string path = "./STDM0.txt";
	FILE * out_1 = fopen("/home/giulia/correlatore_nuovo/FDvsSTDM198/stdm_dynamics.txt", "w");
	FILE * out_2 = fopen("/home/giulia/correlatore_nuovo/FDvsSTDM198/stdm_delay.txt", "w");
	
	// DOY 185
        //int doy = 185;
        //int sod = 12115;
	//string path = "/home/giulia/correlatore_nuovo/FDvsSTDM185/DS.JUIC.Stdm.0.185.txt";
        //FILE * out_1 = fopen("/home/giulia/correlatore_nuovo/FDvsSTDM185/stdm_dynamics.txt", "w");
        //FILE * out_2 = fopen("/home/giulia/correlatore_nuovo/FDvsSTDM185/stdm_delay.txt", "w");

	// Reference Time Tag
	TimeTag reference_tt(2025, doy, sod, 0);
	
	int nrecords = 4;
	// From Initial TimeTag to Initial Date
        Date reference_date = TimeTag2Date(reference_tt);
	std::cout << "Reference TimeTag: " << reference_tt.printDate() <<std::endl;
	std::cout << "Reference Date: "; reference_date.print();

	// Earth Station
	EarthStation NN01("NN01", -31.048223, 116.191502, 252.224);
	EarthStation NN03("NN03", -31.04697, 116.19257, 255.211894);
	
	// Create Init Object
	InitObject init;
	init.time_span = nrecords;
	init.time_tag0 = reference_tt;
	init.total_time_span = nrecords;
	init.comb_scheme = COMB_SCHEME::SFSC;
	// Create Data Flows
	DataFlow data_flow_1;
	data_flow_1.chunk_header.nrecords = nrecords;
	data_flow_1.records.resize(nrecords);
	for (int i = 0; i < nrecords; i++) {
		data_flow_1.records[i].header.timetag0_year = reference_tt.year;
		data_flow_1.records[i].header.timetag0_doy = reference_tt.doy;
		data_flow_1.records[i].header.timetag0_sod = reference_tt.sod + i;
		data_flow_1.records[i].header.timetag0_pico = reference_tt.pico;
	}
	DataFlow data_flow_2 = data_flow_1;


	// #########################################################################################
	// STDM File
	STDM_File stdm(path, NN01, NN03);
	stdm.setup(reference_tt);
	// STDM File interpolator	
	STDMFile_interpolator(stdm, init, data_flow_1, data_flow_2);
	// #########################################################################################

	// Print Results
	for (int rec=0; rec<data_flow_2.chunk_header.nrecords; rec++) {
                int sod = data_flow_2.records[rec].header.timetag0_sod;
                double d0 = data_flow_2.records[rec].header.dynamics_polynomial[0];
                double d1 = data_flow_2.records[rec].header.dynamics_polynomial[1];
                double d2 = data_flow_2.records[rec].header.dynamics_polynomial[2];
                printf("%d\t%.8e\t%.8e\t%.8e\n", sod, d0, d1, d2);
        }
	double dt = 0.05;
        int chunks = nrecords/dt;
        for (int i = 0; i < chunks; i++) {
                double t = double(i) * dt;
                int rec = floor(t);
                double t0 = double(rec);
                double d0 = data_flow_2.records[rec].header.dynamics_polynomial[0];
                double d1 = data_flow_2.records[rec].header.dynamics_polynomial[1];
                double d2 = data_flow_2.records[rec].header.dynamics_polynomial[2];
                //A priori delay vector 
		double delay = ( d0 + d1*(t-t0) + d2*(t-t0)*(t-t0) );
                //printf("%.8e\t%.12e\n", t, delay);
        }
	return 0;
}
