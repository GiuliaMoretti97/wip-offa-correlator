#include "module_FSC.h"

//Method of FSC class
//Inizialize signal_1 and signal_2 obj
//
//INPUT:
//DataFlow &data_flow_1		reference to DataFlow obj of S1
//DataFlow &data_flow_2		reference to DataFlow obj of S2

int FSC::set_signals(DataFlow &data_flow_1, DataFlow &data_flow_2)
{

	int records = data_flow_1.chunk_header.nrecords;
	int tot_samp = data_flow_1.records[0].data.samplesF.size();

	//station id
	signal_1.station_id = data_flow_1.chunk_header.istat;
	signal_2.station_id = data_flow_2.chunk_header.istat;
	
	//station name
	signal_1.station = Cebreros;
	signal_2.station = Malargue;

	signal_1.samples = {};
	signal_2.samples = {};
	
	//resize if num of records is changed 	
	if ( fd.T0.size() != records)
	{
		signal_1.phaseLO_polynomial.resize( records, vector<double>(5) );
		signal_2.phaseLO_polynomial.resize( records, vector<double>(5) );
		signal_1.phaseLO_T0.resize(records);
		signal_2.phaseLO_T0.resize(records);
		fd.T0.resize(records);
		fd.polynomial.resize(records, vector<double>(3));
	}

	//from records
	for (int rec_ind = 0;  rec_ind < records; rec_ind++) 
	{	
		
		int abs_rec = records*ichunk + rec_ind; //record index with respect to first chunk 
		
		//TimeTag of the current record 
		TimeTag rtt;
		rtt.year = data_flow_2.records[rec_ind].header.timetag0_year;
		rtt.doy = data_flow_2.records[rec_ind].header.timetag0_doy;
		rtt.sod = data_flow_2.records[rec_ind].header.timetag0_sod;
		rtt.pico = data_flow_2.records[rec_ind].header.timetag0_pico;
		
		//Difference between TimeTag of current record and TimeTag0
		int dt;
		double dpico;
		diff_TimeTag(time0, rtt, dt, dpico);
		
		printf("record_index = %d , dt = %d s + %e ps \n", rec_ind, dt, dpico);
		
		//FD
		fd.T0[rec_ind] = signal_1.T0 + double(dt) + dpico*pow(10,-12);

			for (int k=0; k<3; k++) 		
			{	
				fd.polynomial[rec_ind][k] = data_flow_2.records[rec_ind].header.dynamics_polynomial[k];
			}

		//phaseLO
		signal_1.phaseLO_T0[rec_ind] = fd.T0[rec_ind]; 
		signal_2.phaseLO_T0[rec_ind] = fd.T0[rec_ind]; 
		signal_1.phaseLO_polynomial[rec_ind][0] = data_flow_1.records[rec_ind].header.RFtoCHfreq;
		signal_2.phaseLO_polynomial[rec_ind][0] = data_flow_2.records[rec_ind].header.RFtoCHfreq;

		for (int k=1; k<5; k++)
		{
			signal_1.phaseLO_polynomial[rec_ind][k] = data_flow_1.records[rec_ind].header.phase_polynomial[k-1];
			signal_2.phaseLO_polynomial[rec_ind][k] = data_flow_2.records[rec_ind].header.phase_polynomial[k-1];
		}
	
		
		for (int samp_ind = 0; samp_ind<(2*data_flow_1.records[rec_ind].header.nsamples); samp_ind += 2) 
		{	
			//samples
			complex<float> complex_sample_1 (float(data_flow_1.records[rec_ind].data.samplesF[samp_ind]), float(data_flow_1.records[rec_ind].data.samplesF[samp_ind+1]) );
			signal_1.samples.push_back(complex_sample_1);
		}


		for (int samp_ind = 0; samp_ind<(2*data_flow_2.records[rec_ind].header.nsamples); samp_ind += 2) 
		{	
			//samples
			complex<float> complex_sample_2 (float(data_flow_2.records[rec_ind].data.samplesF[samp_ind]), float(data_flow_2.records[rec_ind].data.samplesF[samp_ind+1]) );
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

	//modulation index
	signal_1.modulation_index = init.mod_idx;
	signal_2.modulation_index = init.mod_idx;
	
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
