//#include "module_SSC.h"
#include "correlator_utils.h"

int SSC::set_signals(DataFlow &data_flow_1, DataFlow &data_flow_2)
{
	
	int records = data_flow_1.chunk_header.nrecords;

	cout << "records = " <<records <<endl;

	//station id
        signal_1.station_id = data_flow_1.chunk_header.istat;
        signal_2.station_id = data_flow_2.chunk_header.istat;

        //station name
        signal_1.station_name = Cebreros;
        signal_2.station_name = Malargue;

	//number of frames
	signal_1.nframes = {};
	signal_2.nframes = {};

	//inizialize samples
	signal_1.samples = {};
	signal_2.samples = {};
	signal_1.bitsign = {};
	signal_2.bitsign = {};
	
	//T0 
	
	//symbol rate
	signal_1.symbol_rate = init.sym_rate;
	signal_2.symbol_rate = init.sym_rate;

	//EsN0
	signal_1.EsN0 = data_flow_1.chunk_header.es_n0;
	signal_2.EsN0 = data_flow_2.chunk_header.es_n0;


	signal_1.dem_lock_status.resize(records, vector<short int>(3) );
	signal_2.dem_lock_status.resize(records, vector<short int>(3) );
	fd.T0.resize(records);
	fd.polynomial.resize(records, vector<double>(3));

	for (int rec_ind=0; rec_ind<records; rec_ind++)
	{	
		int abs_rec = records*ichunk + rec_ind; //record index with respect to first chunk
				
		//FD
		fd.T0[rec_ind] = signal_1.T0 + abs_rec;
		for (int k=0; k<3; k++)
		{
			fd.polynomial[rec_ind][k] = data_flow_2.records[rec_ind].header.dynamics_polynomial[k];
		}
		
		//dem lock status
		for (int k=0; k<3; k++)
		{
			signal_1.dem_lock_status[rec_ind][k] = data_flow_1.records[rec_ind].header.demod_lock_status[k];
			signal_2.dem_lock_status[rec_ind][k] = data_flow_2.records[rec_ind].header.demod_lock_status[k];
		}

		//fill bit stream 
		//non so se si fa cosi
		for (int samp=0; samp<data_flow_1.records[rec_ind].data.samplesI.size() ; samp++)
		{
			signal_1.samples.push_back( float(data_flow_1.records[rec_ind].data.samplesI[samp]) );
			signal_1.bitsign.push_back(1);  //temporaneo
		}

		for (int samp=0; samp<data_flow_2.records[rec_ind].data.samplesI.size() ; samp++)
		{
			signal_2.samples.push_back( float(data_flow_2.records[rec_ind].data.samplesI[samp]) );
			signal_2.bitsign.push_back(1);	//temporaneo
		}
		

	} 

	return 0;
}
