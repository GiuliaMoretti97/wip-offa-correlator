#include "module_FSC.h"

int FSC::getCombinedSignal(DataFlow data_flow_c)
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

	//-----------------------------------------------------------------------------------------------------
	
	printf(" ***** Get Combined Signal ***** \n");
	printf("not processed samples are set equal to samples of signal_1 \n");
	printf("processed samples are set equal to samples of signal_c \n");

	//fill where you have not processed on the first part 
	for (int samp=0; samp<START; samp++)
	{
		int rec_iter = floor(double(samp)/Fs);
		//fill with s1 samples beacuse you do not have combined
		float ic = real(signal_1.samples[samp]);
		float qc = imag(signal_1.samples[samp]);
		
		//i&q order
		data_flow_c.records[rec_iter].data.samples.push_back(ic);	
		data_flow_c.records[rec_iter].data.samples.push_back(qc);	
		if (samp == 0)
		{
			printf("float ic = %f, qc = %f \n", ic, qc);
			printf(" int() ic = %d, qc = %d \n", int(ic), int(qc));

		}


	}	
	
	//fill where you have processed
	for (int samp=START; samp<STOP; samp++)
	{

                int rec_iter = floor(double(samp)/Fs);
                //fill with the combined signal
                float ic = real(signal_c.samples[samp]);
                float qc = imag(signal_c.samples[samp]);

                //i&q order
                data_flow_c.records[rec_iter].data.samples.push_back(ic);
                data_flow_c.records[rec_iter].data.samples.push_back(qc);

	}

	//fill where you have not processed on the last part
	for (int samp=STOP; samp<signal_1.samples.size(); samp++)
	{
		int rec_iter = floor(double(samp)/Fs);
		//fill with s1 samples because you do not have combined
                float ic = real(signal_1.samples[samp]);
                float qc = imag(signal_1.samples[samp]);

		//i&q order
                data_flow_c.records[rec_iter].data.samples.push_back(ic);
                data_flow_c.records[rec_iter].data.samples.push_back(qc);
	}
	
	return 0;
}
