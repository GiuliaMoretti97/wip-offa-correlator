//#include "module_FSC.h"
#include "correlator_utils.h"
//Method of FSC class
//Inizialize signal_1 and signal_2 obj
//
//INPUT:
//DataFlow &data_flow_1		reference to DataFlow obj of S1
//DataFlow &data_flow_2		reference to DataFlow obj of S2

int FSC::set_signals(DataFlow &data_flow_1, DataFlow &data_flow_2)
{

	int records_1 = data_flow_1.chunk_header.nrecords;
	int records_2 = data_flow_2.chunk_header.nrecords;
	int nbits = init.sample_size_out;

	//station id
	signal_1.station_id = data_flow_1.chunk_header.istat;
	signal_2.station_id = data_flow_2.chunk_header.istat;
	
	//station name
	signal_1.station = Cebreros;
	signal_2.station = Malargue;

	//buffer offset
	signal_1.buffer_offset = 0;
	signal_2.buffer_offset = 0;

	// samples
	signal_1.samples = {};
	signal_2.samples = {};
	
	// resize 	
	signal_1.phaseLO_polynomial.resize( records_1, vector<double>(5) );
	signal_2.phaseLO_polynomial.resize( records_2, vector<double>(5) );
	signal_1.phaseLO_T0.resize(records_1);
	signal_2.phaseLO_T0.resize(records_2);

	//signal_1._recordsize.resize(records_1);
	//signal_2._recordsize.resize(records_2);
	
	fd.T0.resize(records_2);
	fd.polynomial.resize(records_2, vector<double>(3));

	// Fill FD from data_flow_2
	for (int rec_ind = 0; rec_ind< records_2; rec_ind++)
	{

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
			
		//FD
		fd.T0[rec_ind] = signal_1.T0 + double(dt) + dpico*pow(10,-12);


		for (int k=0; k<3; k++) 		
		{	
			fd.polynomial[rec_ind][k] = data_flow_2.records[rec_ind].header.dynamics_polynomial[k];
		}

	}
	
	//int ns1 = 0;
	// Fill Signal_1
	for (int rec_ind = 0;  rec_ind < records_1; rec_ind++) 
	{	
		// unpack data 
		vector< complex<int> > sig_record;
		unpack_function(nbits, data_flow_1.records[rec_ind].data.samplesI, sig_record);
	
		for (int ind=0; ind<data_flow_1.records[rec_ind].header.nsamples; ind++)
		{
			signal_1.samples.push_back( complex<float>( float(real(sig_record[ind]))+0.5, float(imag(sig_record[ind]))+0.5 )  );
		}
		//ns1 += data_flow_1.records[rec_ind].header.nsamples;
		
		//signal_1._recordsize[rec_ind] = data_flow_1.records[rec_ind].header.nsamples; 
		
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
		
		//phaseLO
		signal_1.phaseLO_T0[rec_ind] = signal_1.T0 + double(dt) + dpico*pow(10,-12); 
		signal_1.phaseLO_polynomial[rec_ind][0] = data_flow_1.records[rec_ind].header.RFtoCHfreq;

		for (int k=1; k<5; k++)
		{
			signal_1.phaseLO_polynomial[rec_ind][k] = data_flow_1.records[rec_ind].header.phase_polynomial[k-1];
		}
	
		
	}
	
	// x made of sign of s
	signal_1.x.resize(signal_1.samples.size());
	for (int ind=0; ind<signal_1.samples.size(); ind++)
	{
		signal_1.x[ind] = complex<float> ( sign(real(signal_1.samples[ind])), sign(imag(signal_1.samples[ind])) );
	}
	
	//int ns2 = 0;
	// Fill signal_2
	for (int rec_ind = 0;  rec_ind < records_2; rec_ind++) 
	{	
		
		// unpack data
		vector< complex<int> > sig_record;
		unpack_function(nbits, data_flow_2.records[rec_ind].data.samplesI, sig_record);
			
		for (int ind=0; ind<data_flow_2.records[rec_ind].header.nsamples; ind++)
		{
			signal_2.samples.push_back( complex<float>( float(real(sig_record[ind]))+0.5, float(imag(sig_record[ind]))+0.5 ) );
		}
		//ns2 += data_flow_2.records[rec_ind].header.nsamples;
			
		//signal_2._recordsize[rec_ind] = data_flow_2.records[rec_ind].header.nsamples;

		//phaseLO
		signal_2.phaseLO_T0[rec_ind] = fd.T0[rec_ind]; //the same as FD
		signal_2.phaseLO_polynomial[rec_ind][0] = data_flow_2.records[rec_ind].header.RFtoCHfreq;

		for (int k=1; k<5; k++)
		{
			signal_2.phaseLO_polynomial[rec_ind][k] = data_flow_2.records[rec_ind].header.phase_polynomial[k-1];
		}	
		
	}


	// x made of sign of s
	signal_2.x.resize(signal_2.samples.size());
	for (int ind=0; ind<signal_2.samples.size(); ind++)
	{
		signal_2.x[ind] = complex<float> ( sign(real(signal_2.samples[ind])), sign(imag(signal_2.samples[ind])) );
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
	signal_1.SN0 = pow(10, data_flow_1.chunk_header.s_n0/10);	//linear
	signal_2.SN0 = pow(10, data_flow_2.chunk_header.s_n0/10);	//linear
	
	
	return 0;	
}
