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

		//fd merge
		fd.T0.insert(fd.T0.begin(), fd_buffer.T0.begin(), fd_buffer.T0.end());
		fd.polynomial.insert(fd.polynomial.begin(), fd_buffer.polynomial.begin(), fd_buffer.polynomial.end());

	//nominal_frequency
	//modulation_scheme
	//modulation_index
	//subcarrier_frequency
	//symbol_rate
	//N0
	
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
	int buffer_records = ceil(init.buffer_time);			//entire records in a buffer 
	
	printf("buffer time = %f \n", init.buffer_time);
	printf("buffer length = %d \n", buffer_length);
	printf("buffer records = %d \n", buffer_records);
	
	buffer_1.samples = {};
	buffer_2.samples = {};
	
	if (fd_buffer.T0.size() != buffer_records)
	{	
		fd_buffer.T0.resize(buffer_records);
		fd_buffer.polynomial.resize(buffer_records, vector<double>(3));
		buffer_1.phaseLO_T0.resize(buffer_records);
		buffer_1.phaseLO_polynomial.resize(buffer_records, vector<double>(5));
		buffer_2.phaseLO_T0.resize(2*buffer_records);
		buffer_2.phaseLO_polynomial.resize(2*buffer_records, vector<double>(5));
	}

	//samples	
	for (int k=0; k<buffer_length; k++)
	{
		buffer_1.samples.push_back(signal_1.samples[ signal_1.samples.size() - buffer_length + k ]);
	}
	//printf("buffer 1 sample creato \n");

	for (int k=0; k<(2*buffer_length); k++)
	{
		buffer_2.samples.push_back(signal_2.samples[ signal_2.samples.size() - (2*buffer_length) + k ]);
	}		
	
	//printf("buffer 2 sample creato \n");

	//fd
	for (int k=0; k<buffer_records; k++)
	{
		fd_buffer.T0[k] = fd.T0[ fd.T0.size() - buffer_records + k ];
		for (int j=0; j<3; j++)	
		{	
			fd_buffer.polynomial[k][j] = fd.polynomial[ fd.T0.size() - buffer_records + k ][j];

		}
	}

	//printf("fd buffer creato \n");
	//phase
        for (int k=0; k<buffer_records; k++)
        {
                buffer_1.phaseLO_T0[k] = signal_1.phaseLO_T0[ signal_1.phaseLO_T0.size() - buffer_records + k ];
                for (int j=0; j<5; j++)
                {
                        buffer_1.phaseLO_polynomial[k][j] = signal_1.phaseLO_polynomial[ signal_1.phaseLO_T0.size() - buffer_records + k ][j];
                }
        }       
       	for (int k=0; k<(2*buffer_records); k++)
        {
                buffer_2.phaseLO_T0[k] = signal_2.phaseLO_T0[ signal_2.phaseLO_T0.size() - (2*buffer_records) + k ];
                for (int j=0; j<5; j++)
                {
                        buffer_2.phaseLO_polynomial[k][j] = signal_2.phaseLO_polynomial[ signal_2.phaseLO_T0.size() - (2*buffer_records) + k ][j];
                }
	
        }


	
	return 0;
	
	
	
}
