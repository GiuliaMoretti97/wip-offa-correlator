#include "FDD_classes.h"
// STDM First Date (2025, 1, 16, 0, 0, 0.000)

int main() {
        //// DOY 198
        int sod = 33147;
        int doy = 198;
	string path_1 = "/home/giulia/correlatore_nuovo/FDvsSTDM198/NN10_JUIC_S0200_2025_198_025015_FD";
        string path_2 = "/home/giulia/correlatore_nuovo/FDvsSTDM198/NN30_JUIC_S0200_2025_198_025015_FD";
        FILE * out_1 = fopen("/home/giulia/correlatore_nuovo/FDvsSTDM198/fd_dynamics.txt", "w");
        FILE * out_2 = fopen("/home/giulia/correlatore_nuovo/FDvsSTDM198/fd_delay.txt", "w");
        
        // DOY 185
        //int doy = 185;
        //int sod = 12115;
	//string path_1 = "/home/giulia/correlatore_nuovo/FDvsSTDM185/NN10_JUIC_S0200_2025_185_025126_FD";
        //string path_2 = "/home/giulia/correlatore_nuovo/FDvsSTDM185/NN30_JUIC_S0200_2025_185_025126_FD";
        //FILE * out_1 = fopen("/home/giulia/correlatore_nuovo/FDvsSTDM185/fd_dynamics.txt", "w");
        //FILE * out_2 = fopen("/home/giulia/correlatore_nuovo/FDvsSTDM185/fd_delay.txt", "w");
        
        TimeTag reference_tt(2025, doy, sod, 0);
        int nrecords = 60;

        // Create init object
        InitObject init;
        init.time_span = nrecords;
	init.time_tag0 = reference_tt;
	init.total_time_span = nrecords;
	init.comb_scheme = COMB_SCHEME::SFSC;	
        init.weights_mode = Wmode::Tool;                //input
        init.mod_scheme = MOD_SCHEME::GMSK;             //input
       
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
		
        // Init FDD_File classes ------------------------------------------------------------------
        FDD_File FD1(path_1, true);
        FDD_File FD2(path_2, true);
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
        for (int rec=0; rec<data_flow_2.chunk_header.nrecords; rec++) {
                int sod = data_flow_2.records[rec].header.timetag0_sod;
                double d0 = data_flow_2.records[rec].header.dynamics_polynomial[0];
                double d1 = data_flow_2.records[rec].header.dynamics_polynomial[1];
                double d2 = data_flow_2.records[rec].header.dynamics_polynomial[2];
                fprintf(out_1, "%d\t%.8e\t%.8e\t%.8e\n",sod, d0, d1, d2);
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
                fprintf(out_2, "%.8e\t%.12e\n", t, delay);
        }
        
	return 0;
}