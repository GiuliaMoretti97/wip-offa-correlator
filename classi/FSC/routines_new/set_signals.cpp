#include "module_FSC.h"

int FSC::set_signals(DataFlow data_flow_1, DataFlow data_flow_2)
{

	double master_time;
	if (ichunk == 0 )
	{	

		//da controllare questo modo un po assurdo di calcolare i time tag
		int delta_year_21 = data_flow_2.records[0].header.timetag0_year - data_flow_1.records[0].header.timetag0_year;
		double aux_year = delta_year_21*day_per_year*sec_per_day;
		if (delta_year_21 != 0 )
		{
			printf("I due chunk iniziano in due anni diversi, delta =  %d \n", delta_year_21);
		}
		//master time (in this case t0 at chunk0 at record0)
        	double master_day = double((data_flow_1.records[0].header.timetag0_doy - 1)*sec_per_day);
        	double master_sod = double(data_flow_1.records[0].header.timetag0_sod);
        	double master_pico = double(data_flow_1.records[0].header.timetag0_pico*pow(10,-12));
		master_time = double(master_day + master_sod + master_pico);
		//t01
		double day_01 = double((data_flow_1.records[0].header.timetag0_doy -1)*sec_per_day);
                double sod_01 = double(data_flow_1.records[0].header.timetag0_sod);
                double pico_01 = double(data_flow_1.records[0].header.timetag0_pico*pow(10,-12));
		double t01 = day_01 + sod_01 + pico_01; //from year_1
		//t02
		double day_02 = double(data_flow_2.records[0].header.timetag0_doy*sec_per_day);
                double sod_02 = double(data_flow_2.records[0].header.timetag0_sod);
                double pico_02 = double(data_flow_2.records[0].header.timetag0_pico*pow(10,-12));
		double t02 = day_02 + sod_02 + pico_02 + aux_year; //from year_1

		//T0
		signal_1.T0 = t01 - master_time;
		signal_2.T0 = t02 - master_time;

	}
	
		
	int records = data_flow_1.chunk_header.nrecords;
	int tot_samp = data_flow_1.records[0].data.samples.size();
	//inizialize signals
	signal_1 = {};
	signal_2 = {};

	//station id
	signal_1.station_id = {};
	signal_2.station_id = {};
	//station name
	signal_1.station = Cebreros;
	signal_2.station = Malargue;
	
	signal_1.phaseLO_polynomial.resize( records, vector<double>(6) );
	signal_2.phaseLO_polynomial.resize( records, vector<double>(6) );
	signal_1.phaseLO_T0.resize(records);
	signal_2.phaseLO_T0.resize(records);
	fd.T0.resize(records);
	fd.polynomial.resize(records, vector<double>(3));

	//from records
	for (int rec_ind = 0;  rec_ind < records; rec_ind++) 
	{	
		
		int abs_rec = records*ichunk + rec_ind; //record index with respect to first chunk 
		//FD
		fd.T0[rec_ind] = signal_1.T0 + abs_rec;
		//printf("ichunk = %d, rec_ind = %d, t0 = %.10f \n", ichunk, rec_ind,  fd.T0[rec_ind]);
			for (int k=0; k<3; k++) 		
			{	
				fd.polynomial[rec_ind][k] = data_flow_2.records[rec_ind].header.dynamics_polynomial[k];
				//printf("dyn pol coef + %.10f \n", data_flow_2.records[rec_ind].header.dynamics_polynomial[k]);
			}
		//phaseLO
		signal_1.phaseLO_T0[rec_ind] = fd.T0[rec_ind]; 
		signal_2.phaseLO_T0[rec_ind] = fd.T0[rec_ind]; 
		signal_1.phaseLO_polynomial[rec_ind][0] = data_flow_1.records[rec_ind].header.RFtoCHfreq;
		signal_2.phaseLO_polynomial[rec_ind][0] = data_flow_2.records[rec_ind].header.RFtoCHfreq;

			for (int k=1; k<6; k++)
			{
				signal_1.phaseLO_polynomial[rec_ind][k] = data_flow_1.records[rec_ind].header.phase_polynomial[k-1];
				signal_2.phaseLO_polynomial[rec_ind][k] = data_flow_2.records[rec_ind].header.phase_polynomial[k-1];
			}
	
		for (int samp_ind = 0; samp_ind<tot_samp; samp_ind += 2) 
		{	
			//samples
			complex<float> complex_sample_1 (float(data_flow_1.records[rec_ind].data.samples[samp_ind]), float(data_flow_1.records[rec_ind].data.samples[samp_ind+1]) );
			complex<float> complex_sample_2 (float(data_flow_2.records[rec_ind].data.samples[samp_ind]), float(data_flow_2.records[rec_ind].data.samples[samp_ind+1]) );
			signal_1.samples.push_back(complex_sample_1);
			signal_2.samples.push_back(complex_sample_2);
		}
	}
	//Fsampling
	signal_1.Fsampling = data_flow_1.chunk_header.sample_rate;
	signal_2.Fsampling = data_flow_2.chunk_header.sample_rate;
	
	//nominal frequency
	signal_1.nominal_frequency = init.nominal_freq;
	signal_2.nominal_frequency = init.nominal_freq;

	//modulation_scheme
	signal_1.modulation_scheme = init.mod_scheme;
	signal_2.modulation_scheme = init.mod_scheme;
	
	//subcarrier frequency
	signal_1.subcarrier_frequency = init.sc_freq;
	signal_2.subcarrier_frequency = init.sc_freq;

	//symbol rate
	signal_1.symbol_rate = init.sym_rate;
	signal_2.symbol_rate = init.sym_rate;

	//SN0
	signal_1.SN0 = data_flow_1.chunk_header.s_n0;
	signal_2.SN0 = data_flow_2.chunk_header.s_n0;
	
	
	return 0;	
}
