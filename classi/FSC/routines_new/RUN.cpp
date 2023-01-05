#include "module_FSC.h"

int FSC::RUN(DataFlow data_flow_1, DataFlow data_flow_2)
{	
	//set signals according to chunks
	set_signals(data_flow_1, data_flow_2);
	printf("--- set signals done ---\n");
	printf("signal_1 sample size = %d, signal 2 sample size = %d \n", signal_1.samples.size(), signal_2.samples.size());
	printf("signal 1 T0 = %.10f, signal 2 T0 = %.10f \n", signal_1.T0, signal_2.T0);
	
	//merge buffers and update buffers for next step
	merge_buffers(); //merge and update
	printf("--- merge buffer done ---\n");
	printf("signal_1 + buffer sample size = %d, signal 2 + buffer  sample size = %d \n", signal_1.samples.size(), signal_2.samples.size());
	printf("fd records + buffer size = %d \n", fd.T0.size());
	printf("phase records + buffer size = %d , %d \n", signal_1.phaseLO_T0.size(), signal_2.phaseLO_T0.size());
        printf("corr_time = %f s \n", init.corr_time);
	
	//--------------------------------- non necessario qui ------------------------------------------------------	
	//set START and END of the entire process (on the chunk)
	int START, STOP;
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
	int minimum_subchunk = ceil(init.corr_time*signal_1.Fsampling);
	printf("START = %d, STOP = %d, process length = %d \n", START, STOP, process_length);
	printf("minimum subchunk length = %d \n", minimum_subchunk);
	//algoritmo da controllare
	while ((double(process_length)/double(minimum_subchunk)) - floor(double(process_length)/double(minimum_subchunk)) != 0)
	{
		minimum_subchunk++;
	}
	if (minimum_subchunk > process_length)
	{
		minimum_subchunk = process_length;
	}
	int num_subchunks = process_length/minimum_subchunk;
	printf("new subchunk length = %d\n", minimum_subchunk);

	//-------------------------------------------------------------------------------------------------------------------------
	
	//initSubchunks 
	initSubChunks();
	printf("--- init Sub Chunks done ---\n");
	printf("list of %d subchunks of %d length inizialized into FSC class\n", num_subchunks, minimum_subchunk);
	
	//process sub chunks
	processSubChunks(1);

	return 0;

}
