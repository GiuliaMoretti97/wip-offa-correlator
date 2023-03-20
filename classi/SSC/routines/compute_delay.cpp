#include "correlator_utils.h"

int Subchunk::compute_delay()
{
	//compute delay with FD polynomials
	
	double SymRate = signal_1->symbol_rate;
	int record = 0;
	int samp_count = signal_1->_framesize[record];

	// one per subchunk (convention)
        AP_delay.resize(1);

                //t relative to T0
                //double(( double(br)-bt)) : because the buffer_time can be a fraction of second(s) but ....
                //...fd->T0[0] is the time_zero of the record corresponding to the initiall buffer in signal_1

                double t = double(start)/SymRate + double(signal_1->buffer_offset)/SymRate + fd->T0[0];
		
		while( start + signal_1->buffer_offset >= samp_count && record < signal_1->_framesize.size() - 1) 
		{
			record++;
			samp_count += signal_1->_framesize[record];
		}

		int now = record;

		//index of the record into the chunk
                //int now = floor(t - fd->T0[0] );

                //Flight Dynamics polynomial coefficients
                double t0 = fd->T0[now];
                double d0 = fd->polynomial[now][0];
                double d1 = fd->polynomial[now][1];
                double d2 = fd->polynomial[now][2];

                //A priori delay vecto
		AP_delay[0]  =(d0) + (d1*(t-t0)) + (d2*(t-t0)*(t-t0));


	
	return 0;
}



