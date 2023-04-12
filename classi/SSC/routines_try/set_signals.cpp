#include "correlator_utils.h"

int SSC::set_signals(DataFlow &data_flow_1, DataFlow &data_flow_2)
{
	
	int records_1 = data_flow_1.chunk_header.nrecords;
	int records_2 = data_flow_2.chunk_header.nrecords;
	int nbits = init.sample_size_out;

	//station id
        signal_1.station_id = data_flow_1.chunk_header.istat;
        signal_2.station_id = data_flow_2.chunk_header.istat;

        //station name
        signal_1.station_name = Cebreros;
        signal_2.station_name = Malargue;

	//number of frames
	signal_1.nframes = data_flow_1.chunk_header.nrecords;
	signal_2.nframes = data_flow_2.chunk_header.nrecords;

	//inizialize samples
	signal_1.samples = {};
	signal_2.samples = {};
	signal_1.bitsign = {};
	signal_2.bitsign = {};
	
	//T0 
	
	//symbol rate
	signal_1.symbol_rate = init.sym_rate;
	signal_2.symbol_rate = init.sym_rate;

	signal_1.dem_lock_status.resize(records_1, vector<short int>(3) );
	signal_2.dem_lock_status.resize(records_2, vector<short int>(3) );
	
	fd.T0.resize(records_2);
	fd.polynomial.resize(records_2, vector<double>(3));
	
	signal_1.sigma.resize(records_1);
	signal_2.sigma.resize(records_2);

	signal_1.EsN0.resize(records_1);
	signal_2.EsN0.resize(records_2);

	signal_1._framesize.resize(records_1);
	signal_2._framesize.resize(records_2);
	
	// FIIL Bitrstream_1	
	for (int rec_ind=0; rec_ind<records_1; rec_ind++)
	{	
		
		//dem lock status
		for (int k=0; k<3; k++)
		{
			signal_1.dem_lock_status[rec_ind][k] = data_flow_1.records[rec_ind].header.demod_lock_status[k];
		}
		
		// unpack
		vector<int> signal_record;
		unpack_function(nbits, data_flow_1.records[rec_ind].data.samplesI, signal_record);
		
		//fill bit stream 
		//non so se si fa cosi
		for (int samp=0; samp<data_flow_1.records[rec_ind].header.nsamples; samp++)
		{
			signal_1.samples.push_back( float(signal_record[samp]) );
			signal_1.bitsign.push_back( sign(signal_record[samp]));  //temporaneo
		}

		// sigma (one per record)
		double sigma_1;
		standard_deviation(signal_1.samples, 0, data_flow_1.records[rec_ind].header.nsamples, sigma_1);
		signal_1.sigma[rec_ind] = sigma_1;
		signal_2.EsN0[rec_ind] = pow(10, data_flow_1.records[rec_ind].header.es_n0/10);
		signal_1._framesize[rec_ind] = data_flow_1.records[rec_ind].header.nsamples;

	} 
	
	// FIIL Bitstream_2
	for (int rec_ind=0; rec_ind<records_2; rec_ind++)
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
		
		//dem lock status
		for (int k=0; k<3; k++)
		{
			signal_2.dem_lock_status[rec_ind][k] = data_flow_2.records[rec_ind].header.demod_lock_status[k];
		}

		//fill bit stream 
		
		// unpack
		vector<int> signal_record;
		unpack_function(nbits, data_flow_2.records[rec_ind].data.samplesI, signal_record);
		
		for (int samp=0; samp<data_flow_2.records[rec_ind].header.nsamples; samp++)
		{
			signal_2.samples.push_back( float(signal_record[samp]) );
			signal_2.bitsign.push_back( sign(float(signal_record[samp])) );	//temporaneo
		}

		// sigma (one per record)
		double sigma_2;
		standard_deviation(signal_2.samples, 0, data_flow_2.records[rec_ind].header.nsamples, sigma_2);
		signal_2.EsN0[rec_ind] = pow(10, data_flow_2.records[rec_ind].header.es_n0/10);
		signal_2.sigma[rec_ind] = sigma_2;
		signal_2._framesize[rec_ind] = data_flow_2.records[rec_ind].header.nsamples;
	
	} 

	return 0;
}
