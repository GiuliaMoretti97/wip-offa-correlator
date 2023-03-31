#include "module_FSC.h"

//Method of FSC class
//
//It concatenates buffer_1 with signal_1 and buffer_2 with signal_2
//It concatenates: samples, phaseLO_polynomial, phaseLO_T0, fd.T0, fd.polynomial 
//Buffers are created during ichunk-1 RUN
//For ichunk = 0 buffers are empty
//It creates buffers for next operation


int FSC::merge_buffers()
{	
	//----------------------- merge old buffer with current signal
		
	//stationID (keep the same)
	//station (keep the same)	
	
	printf(" buffer 1 size = %d \n", buffer_1.samples.size());	
	printf(" buffer 2 size = %d \n", buffer_2.samples.size());
	
	//samples
	signal_1.samples.insert(signal_1.samples.begin(), buffer_1.samples.begin(), buffer_1.samples.end());
	signal_2.samples.insert(signal_2.samples.begin(), buffer_2.samples.begin(), buffer_2.samples.end());

	//Fsampling (keep the same) 
	
	//T0 (the same)
	 
	//phaseLO_polynomial 
	signal_1.phaseLO_polynomial.insert(signal_1.phaseLO_polynomial.begin(), buffer_1.phaseLO_polynomial.begin(), buffer_1.phaseLO_polynomial.end());
	signal_2.phaseLO_polynomial.insert(signal_2.phaseLO_polynomial.begin(), buffer_2.phaseLO_polynomial.begin(), buffer_2.phaseLO_polynomial.end());

	//phaseLO_T0 
	signal_1.phaseLO_T0.insert(signal_1.phaseLO_T0.begin(), buffer_1.phaseLO_T0.begin(), buffer_1.phaseLO_T0.end());
	signal_2.phaseLO_T0.insert(signal_2.phaseLO_T0.begin(), buffer_2.phaseLO_T0.begin(), buffer_2.phaseLO_T0.end());


	//recordsize 
	//signal_1._recordsize.insert(signal_1._recordsize.begin(), buffer_1._recordsize.begin(), buffer_1._recordsize.end());
	//signal_2._recordsize.insert(signal_2._recordsize.begin(), buffer_2._recordsize.begin(), buffer_2._recordsize.end());

	//fd 
	fd.T0.insert(fd.T0.begin(), fd_buffer.T0.begin(), fd_buffer.T0.end());
	fd.polynomial.insert(fd.polynomial.begin(), fd_buffer.polynomial.begin(), fd_buffer.polynomial.end());

	// buffer offset
	signal_1.buffer_offset = buffer_1.buffer_offset;
	signal_2.buffer_offset = buffer_2.buffer_offset;

	//nominal_frequency
	//modulation_scheme
	//modulation_index
	//subcarrier_frequency
	//symbol_rate
	//SN0
	
	//
	//SNR
	//pll_phase
	//samples_interpolated
	//samples_rotated
	//fft_filtered
	//samples_stopped
	//
	//
	
	//------------------------------------ update buffer for next operation
	
	int buffer_length = int(init.buffer_time*signal_1.Fsampling); 	//sample per buffer
	int buffer_records_1 = ceil(init.buffer_time);
	int buffer_records_2 = ceil(init.buffer_time);
	buffer_1.buffer_offset = int( double(buffer_records_1)*signal_1.Fsampling) - buffer_length;
	buffer_2.buffer_offset = int( double(buffer_records_2)*signal_2.Fsampling) - buffer_length;
	
	/*
	// entire records in a buffer
	int buffer_records_1 = 0; 
	int buffer_records_2 = 0; 
	
        // count number of records in buffer_1
        int k = 0;
        int R = buffer_length;
        while (R > 0)
        {
                R = R - signal_1._recordsize[signal_1._recordsize.size() - 1 - k];
                k ++;
                buffer_records_1 ++;
        }

        // count number of records in buffer_2
        k = 0;
        R = 2*buffer_length;
        while (R > 0)
        {
                R = R - signal_2._recordsize[signal_2._recordsize.size() - 1 - k];
                k ++;
                buffer_records_2 ++;
        }
	*/

	
	printf("buffer time = %f \n", init.buffer_time);
	printf("buffer length = %d \n", buffer_length);
	printf("buffer_records_1 = %d \n", buffer_records_1);
	printf("buffer_records_2 = %d \n", buffer_records_2);
	
	buffer_1.samples = {};
	buffer_2.samples = {};
	
	fd_buffer.T0.resize(buffer_records_1);
	fd_buffer.polynomial.resize(buffer_records_1, vector<double>(3));
	
	buffer_1.phaseLO_T0.resize(buffer_records_1);
	buffer_1.phaseLO_polynomial.resize(buffer_records_1, vector<double>(5));
	buffer_2.phaseLO_T0.resize(buffer_records_2);
	buffer_2.phaseLO_polynomial.resize(buffer_records_2, vector<double>(5));

	//buffer_1._recordsize.resize( buffer_records_1 );
	//buffer_2._recordsize.resize( buffer_records_2 );

	//samples of s1	
	for (int k=0; k<buffer_length; k++)
	{
		buffer_1.samples.push_back(signal_1.samples[ signal_1.samples.size() - buffer_length + k ]);
	}
	//samples of s2
	for (int k=0; k<(2*buffer_length); k++)
	{
		buffer_2.samples.push_back(signal_2.samples[ signal_2.samples.size() - (2*buffer_length) + k ]);
	}		
	
	//fd
	for (int k=0; k<buffer_records_1; k++)
	{
		fd_buffer.T0[k] = fd.T0[ fd.T0.size() - buffer_records_1 + k ];
		for (int j=0; j<3; j++)	
		{	
			fd_buffer.polynomial[k][j] = fd.polynomial[ fd.T0.size() - buffer_records_1 + k ][j];

		}
	}

	int tot_samples_buffer_records = 0;
	//phase and recordsize of s1
        for (int k=0; k<buffer_records_1; k++)
        {	
		// effective size of each record
                //buffer_1._recordsize[k] = signal_1._recordsize[ signal_1._recordsize.size() - buffer_records_1 + k];
		
		// effective number of samples for all records
		//tot_samples_buffer_records += buffer_1._recordsize[k];
		
		buffer_1.phaseLO_T0[k] = signal_1.phaseLO_T0[ signal_1.phaseLO_T0.size() - buffer_records_1 + k ];
                for (int j=0; j<5; j++)
                {
                        buffer_1.phaseLO_polynomial[k][j] = signal_1.phaseLO_polynomial[ signal_1.phaseLO_T0.size() - buffer_records_1 + k ][j];
                }
        }

	//buffer_1.buffer_offset = tot_samples_buffer_records - buffer_length; 

	tot_samples_buffer_records = 0;
	//phase of s2
       	for (int k=0; k<buffer_records_2; k++)
        {
		// effective size of each record
                //buffer_2._recordsize[k] = signal_2._recordsize[ signal_2._recordsize.size() - buffer_records_2 + k];

		// effective number of samples for all records
                //tot_samples_buffer_records += buffer_2._recordsize[k];
		
		buffer_2.phaseLO_T0[k] = signal_2.phaseLO_T0[ signal_2.phaseLO_T0.size() - buffer_records_2 + k ];
                for (int j=0; j<5; j++)
                {
                        buffer_2.phaseLO_polynomial[k][j] = signal_2.phaseLO_polynomial[ signal_2.phaseLO_T0.size() - buffer_records_2 + k ][j];
                }
	
        }

	//buffer_2.buffer_offset = tot_samples_buffer_records - 2*buffer_length;
		
	return 0;
		
}
