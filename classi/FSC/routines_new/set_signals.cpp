#include "module_FSC.h"

int FSC::set_signals(DataFlow data_flow_1, DataFlow data_flow_2)
{	
	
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
	
	//from records
	for (int rec_ind = 0;  rec_ind < records; rec_ind++) 
	{	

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
	
	//T0
	//double year = data_flow_1.records[0].header.timetag0_year;
	double days_1 = (data_flow_1.records[0].header.timetag0_doy - 1)*sec_per_day;
	double int_seconds_1 = data_flow_1.records[0].header.timetag0_sod;
	double frac_seconds_1 = data_flow_1.records[0].header.timetag0_pico*pow(10,-12);
	signal_1.T0 =  days_1 + int_seconds_1 + frac_seconds_1;

	double days_2 = (data_flow_2.records[0].header.timetag0_doy - 1)*sec_per_day;
	double int_seconds_2 = data_flow_2.records[0].header.timetag0_sod;
	double frac_seconds_2 = data_flow_2.records[0].header.timetag0_pico*pow(10,-12);
	signal_2.T0 =  days_2 + int_seconds_2 + frac_seconds_2;

	//phaseLO_polynomial
	//phaseLO_T0
	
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
	

	//set FD

	return 0;	
}
