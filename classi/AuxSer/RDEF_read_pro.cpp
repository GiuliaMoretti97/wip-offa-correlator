#include "RDEFFiles_module.h"
#include <stdexcept>
#include "aux_utils.h"

// RDEF_read
// INPUT:
// 	fstream &file		opened RDEF file
// 	int s2skip		number of seconds to skip in reading (from init obj) 
// 	int T			number of seconds to read (from inti obj)
// 	int file_iterator
// 	int flag		
// 		0 : Data Flow completed, do not need another file
// 		1 : Data Flow completed, file at its end
// 		-1: Data Flow not completed, need a new file 
// 			
// INPUT/OUTPUT
// 	DataFlow &data_flow	DataFlow object filled with data from RDEF 

int RDEF_read_pro(fstream &file, int s2skip, int T, DataFlow &data_flow, int &flag, int file_iterator)
{
	
	// Flag from previous reading
	if (flag == 0)
	{
		// inizialize a new data flow
		data_flow = {};
		data_flow.records.resize(T);	

	}
	else if (flag == 1)
	{
		throw std::invalid_argument("End of file was reached, need a new file to continue");
	}


	auto read_pos = file.tellg();

	RDEF_Record temp;
	file.read((char*)&temp.header, sizeof(RDEF_Header));
	int bytes_to_skip;
	bytes_to_skip = s2skip*temp.header.irec_length;
	
	if (read_pos == 0 && file_iterator == 0)
	{
		// skip seconds
		file.seekg(bytes_to_skip, ios::beg);
	}
	else
	{
		// do not skip
		file.seekg(read_pos, ios::beg);
	}

	int nwords;
	int counter;
	while (data_flow.chunk_header.nrecords < T)
	{

		counter = data_flow.chunk_header.nrecords;

		// read header startig from current pos
		RDEF_Record first;
		file.read((char*)&first.header, sizeof(RDEF_Header));
		
		// check iend_label
		if (first.header.iend_label != -99999)
		{
			throw std::invalid_argument("RDEF File corrputed: iend_lablel not equal to -99999 ");
		}
		
			
		// read symbols starting from current pos
		nwords = first.header.isample_rate*2*first.header.usample_size/32;
		vector<unsigned int> samples;
		samples.resize(nwords);
		file.read((char*)&samples[0], nwords*sizeof(unsigned int));

		std::cout <<"SOD : "<< first.header.ittag_sod <<std::endl;


		// data_flow.record[counter]
		data_flow.records[counter].header.timetag0_year = first.header.uttag_year;
		data_flow.records[counter].header.timetag0_doy = first.header.uttag_doy;
		data_flow.records[counter].header.timetag0_sod = first.header.ittag_sod;
		data_flow.records[counter].header.timetag0_pico = first.header.vttag_pico;
		data_flow.records[counter].header.nsamples = first.header.isample_rate;
		data_flow.records[counter].header.RFtoCHfreq = first.header.vif2ch_lo + first.header.vir2if_lo;
		data_flow.records[counter].header.phase_polynomial[0] = first.header.subchann_phase_pol_coeff0 + first.header.subchann_phase_accumul;
		data_flow.records[counter].header.phase_polynomial[1] = first.header.subchann_phase_pol_coeff1;		
		data_flow.records[counter].header.phase_polynomial[2] = first.header.subchann_phase_pol_coeff2;		
		data_flow.records[counter].header.phase_polynomial[3] = first.header.subchann_phase_pol_coeff3;
		// dynamics pol from FD
		// demod lock status from demodulator
		// quantization factor to set

		// carrier rate and carrier offset comp
		// convention t=t0;
		//

		// unpack data into data_flow.records[counter].data.samples
		data_flow.records[counter].data.samples = {};
		unpack_data(first.header.usample_size, samples, data_flow.records[counter].data.samples);
		
		/*
		data_flow.records[counter].data.samplesI.resize(nwords);
		for (int i=0; i<nwords; i++)
		{
			data_flow.records[counter].data.samplesI[i] = samples[i];
		}
		*/
		
		// update number of records
		data_flow.chunk_header.nrecords++;

		// flag update
		if( file.eof() && data_flow.chunk_header.nrecords == T)	
		{
			// at the end of the file, need a new one later
			// data flow completed, you can send it to the run
			flag = 1;
		}
		else if (file.eof() && data_flow.chunk_header.nrecords < T)
		{
			// at the endo of the file, need a new one
			// data flow not completed, you can NOT send it to run
			flag = -1;
			break;
		}
		else if ( !file.eof() && data_flow.chunk_header.nrecords == T)
		{
			// keep the file, not at the end
			// data flow completed, send it to run
			flag = 0;
		}

	}
	

	return 0;
}
