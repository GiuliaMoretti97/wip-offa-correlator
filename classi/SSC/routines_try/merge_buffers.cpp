//#include "module_SSC.h"
#include "correlator_utils.h"

int SSC::merge_buffers()
{	
	//----------------------- merge old buffer with current signal

        //stationID (keep the same)
        //station (keep the same)

        printf(" buffer 1 size = %d \n", buffer_1.samples.size());
        printf(" buffer 2 size = %d \n", buffer_2.samples.size());
	
	//samples
        signal_1.samples.insert(signal_1.samples.begin(), buffer_1.samples.begin(), buffer_1.samples.end());
        signal_2.samples.insert(signal_2.samples.begin(), buffer_2.samples.begin(), buffer_2.samples.end());
	
	//dem_lock_status
	signal_1.dem_lock_status.insert(signal_1.dem_lock_status.begin(), buffer_1.dem_lock_status.begin(), buffer_1.dem_lock_status.end());
	signal_2.dem_lock_status.insert(signal_2.dem_lock_status.begin(), buffer_2.dem_lock_status.begin(), buffer_2.dem_lock_status.end());

	//sigma
	signal_1.sigma.insert(signal_1.sigma.begin(), buffer_1.sigma.begin(), buffer_1.sigma.end());
	signal_2.sigma.insert(signal_2.sigma.begin(), buffer_2.sigma.begin(), buffer_2.sigma.end());

	//EsN0
	signal_1.EsN0.insert(signal_1.EsN0.begin(), buffer_1.EsN0.begin(), buffer_1.EsN0.end());
	signal_2.EsN0.insert(signal_2.EsN0.begin(), buffer_2.EsN0.begin(), buffer_2.EsN0.end());
	

	//bitsign
        signal_1.bitsign.insert(signal_1.bitsign.begin(), buffer_1.bitsign.begin(), buffer_1.bitsign.end());
        signal_2.bitsign.insert(signal_2.bitsign.begin(), buffer_2.bitsign.begin(), buffer_2.bitsign.end());


	//fd merge
        fd.T0.insert(fd.T0.begin(), fd_buffer.T0.begin(), fd_buffer.T0.end());
        fd.polynomial.insert(fd.polynomial.begin(), fd_buffer.polynomial.begin(), fd_buffer.polynomial.end());

	//framesize
        signal_1._framesize.insert(signal_1._framesize.begin(), buffer_1._framesize.begin(), buffer_1._framesize.end());
        signal_2._framesize.insert(signal_2._framesize.begin(), buffer_2._framesize.begin(), buffer_2._framesize.end());

	// buffer offset
	signal_1.buffer_offset = buffer_1.buffer_offset;
        signal_2.buffer_offset = buffer_2.buffer_offset;

	

	// ---------- update buffer for next operation -----------------------------------------------------------
	
    int buffer_length = int(init.buffer_time*signal_1.symbol_rate);   	//sample per buffer (around 1 sec)
	   
        
	//int buffer_records = ceil(init.buffer_time);                    	//entire records in a buffer
	int buffer_records_1 = 0;
	int buffer_records_2 = 0;
	
	// count number of records in buffer_1
	int k = 0;
	int R = buffer_length;
	while (R > 0)
	{
		R = R - signal_1._framesize[signal_1._framesize.size() - 1 - k];
		k ++;
		buffer_records_1 ++;
	}
	// count number of records in buffer_2
	k = 0;
	R = 2*buffer_length;
	while (R > 0)
	{
		R = R - signal_2._framesize[signal_2._framesize.size() - 1 - k];
		k ++;
		buffer_records_2 ++;
	}
	
	printf(" buffer_records_1 = %d, buffer_records_2 = %d \n", buffer_records_1, buffer_records_2);

	buffer_1.samples = {};
	buffer_2.samples = {};

	buffer_1.bitsign = {};
	buffer_2.bitsign = {};

	buffer_1.sigma.resize(buffer_records_1);
	buffer_2.sigma.resize(buffer_records_2);

	buffer_1.EsN0.resize(buffer_records_1);
	buffer_2.EsN0.resize(buffer_records_1);
	
	buffer_1._framesize.resize(buffer_records_1);
	buffer_2._framesize.resize(buffer_records_2);

	buffer_1.dem_lock_status.resize(buffer_records_1, vector<short int>(3));
	buffer_2.dem_lock_status.resize(buffer_records_2, vector<short int>(3));

	fd_buffer.T0.resize(buffer_records_1);
        fd_buffer.polynomial.resize(buffer_records_1, vector<double>(3));

	//samples
        for (int k=0; k<buffer_length; k++)
        {
                buffer_1.samples.push_back(signal_1.samples[ signal_1.samples.size() - buffer_length + k ]);
                buffer_1.bitsign.push_back(signal_1.bitsign[ signal_1.bitsign.size() - buffer_length + k ]);

        }
	for (int k=0; k<(2*buffer_length); k++)
        {
                buffer_2.samples.push_back(signal_2.samples[ signal_2.samples.size() - (2*buffer_length) + k ]);
                buffer_2.bitsign.push_back(signal_2.bitsign[ signal_2.bitsign.size() - (2*buffer_length) + k ]);
        }
	
	printf(" buffer samples created \n");

	int tot_samples_buffer_records = 0;
        for (int k=0; k<buffer_records_1; k++)
        {
		
		// sigma_1
		buffer_1.sigma[k] = signal_1.sigma[ signal_1.sigma.size() - buffer_records_1 + k ];
		
		// EsN0
		buffer_1.EsN0[k] = signal_1.EsN0[ signal_1.EsN0.size() - buffer_records_1 + k ];

		// dem_lock_status_1
               	for (int j=0; j<3; j++)
		{
			buffer_1.dem_lock_status[k][j] = signal_1.dem_lock_status[ signal_1.dem_lock_status.size() - buffer_records_1 + k][j];
		}
		
		// effective size of each record
                buffer_1._framesize[k] = signal_1._framesize[ signal_1._framesize.size() - buffer_records_1 + k];
		

		// effective number of samples for all records
                tot_samples_buffer_records += buffer_1._framesize[k];
		
		// fd
		fd_buffer.T0[k] = fd.T0[ fd.T0.size() - buffer_records_1 + k ];
                for (int j=0; j<3; j++)
                {
                        fd_buffer.polynomial[k][j] = fd.polynomial[ fd.T0.size() - buffer_records_1 + k ][j];

                }


        }

	buffer_1.buffer_offset = tot_samples_buffer_records - buffer_length;

	tot_samples_buffer_records = 0;
	for (int k=0; k<buffer_records_2; k++)
        {
		// sigma_2	
		buffer_2.sigma[k] = signal_2.sigma[ signal_2.sigma.size() - buffer_records_2 + k ];

		//EsN0
		buffer_2.EsN0[k] = signal_2.EsN0[ signal_2.EsN0.size() - buffer_records_2 + k ];
			
                // dem_lock_status_2
                for (int j=0; j<3; j++)
		{
			buffer_2.dem_lock_status[k][j] = signal_2.dem_lock_status[ signal_2.dem_lock_status.size() - buffer_records_2 + k][j];
		}

                // effective size of each record
                buffer_2._framesize[k] = signal_2._framesize[ signal_2._framesize.size() - buffer_records_2 + k];

                // effective number of samples for all records
                tot_samples_buffer_records += buffer_2._framesize[k];
		
	}

	buffer_2.buffer_offset = tot_samples_buffer_records - 2*buffer_length;

	return 0;
}
