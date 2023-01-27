#include "module_FSC.h"

int FSC::getCombinedSignal(DataFlow * data_flow_c)
{

        // ---- initial usefull variables ----------------------------------------------------------------------
        int START, STOP;
	double Fs = signal_1.Fsampling;
        STOP = signal_1.samples.size() - int(init.buffer_time*signal_1.Fsampling);
        if (ichunk == 0)
        {
                START = int(init.buffer_time*signal_1.Fsampling); //can not process first part
        }
        else
        {
                START = 0;
        }
	int process_length = STOP - START;

	int processed_records = ceil(double(process_length)/Fs);

	//-----------------------------------------------------------------------------------------------------
	

	//era tutto sbagliato
	//
	
	cout<< "sono in getCombinedSignal e questo e s1.size() " << signal_1.samples.size() <<endl;
	//cout<< "sono in getCombinedSignal e questo e nrecords  " << data_flow_c->chunk_header.nrecords <<endl;
	cout<< "sono in getCombinedSignal e questo e processed_records  " << processed_records <<endl;

	Record * record_c = new Record[processed_records];
	
	for (int rec_iter=0; rec_iter<processed_records; rec_iter++)
	{
		
		record_c[rec_iter].header.timetag0_year = {};
		record_c[rec_iter].header.timetag0_doy = {};
		record_c[rec_iter].header.timetag0_sod = {};
		record_c[rec_iter].header.timetag0_pico = {};
		record_c[rec_iter].header.nsamples = {};
		
		int start = rec_iter*Fs;
		int end = start + Fs;
		if (end > process_length)
		{
			int end = process_length;
		}

		for (int samp=0; samp<end; samp++)
		{
			record_c[rec_iter].data.samples.push_back(real(signal_c.samples[samp+start+START]));
			record_c[rec_iter].data.samples.push_back(imag(signal_c.samples[samp+start+START]));
		}

	}	


	data_flow_c->records = record_c; 	
	return 0;
}
