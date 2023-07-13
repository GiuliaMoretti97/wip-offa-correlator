#include "correlator_utils.h"

//Method of SSC class
//
//INPUT:
// DataFlow &data_flow_1                reference to DataFlow obj of S1
// DataFlow &data_flow_2                reference to DataFlow obj of S2
//OUTPUT:
// DataFlow &data_flow_2                reference to DataFlow obj of the combined signal
// MonitorObject *&monitoring           reference to a list of MonitorObject [] / one for each processed subchunk
//
//It calls the following functions:
//      set_signals(...)
//      merge_buffers()
//      initSubChunks()
//      processSubChunks()
//      getMonitor(...)
//      getCombinedSignal(...)

int SSC::RunCorrelation(DataFlow &data_flow_1, DataFlow &data_flow_2, DataFlow &data_flow_c, vector<MonitorObject> &monitoring)
{
	
	// set signals according to chunks
	this->set_signals(data_flow_1, data_flow_2);
	printf("--- set signals done ---\n");
	//printf("signal_1 sample size = %d, signal 2 sample size = %d \n", signal_1.samples.size(), signal_2.samples.size());
    //printf("signal 1 T0 = %.10f, signal 2 T0 = %.10f \n", signal_1.T0, signal_2.T0);

	
	// merge buffers and update buffers for next step
	this->merge_buffers();
	printf("--- merge buffer done ---\n");
    //printf("signal_1 + buffer sample size = %d, signal 2 + buffer  sample size = %d \n", signal_1.samples.size(), signal_2.samples.size());
    //printf("fd records + buffer size = %d \n", fd.T0.size());
		

	// --------------------------------------------------------------------------------------------------------------------------------------------
	// 	Subchunk logic
	
	double SymRate = signal_1.symbol_rate;
    int SL = signal_1.samples.size();
	int bL = int(SymRate*init.buffer_time);

    int START, STOP;
    int  subchunk_length, num_subchunks;

    if (ichunk == 0)
	{
		START = bL;
	}
	else
	{
		START = 0;
	}
    STOP = SL - bL;
    int process_length = STOP - START;

	subchunk_organization(init.corr_time, SymRate, process_length, subchunk_length, num_subchunks);	
	printf("START = %d, STOP = %d, num_subchunks = %d, calculated subchunk length = %d \n", START, STOP, num_subchunks, subchunk_length);

	//---------------------------------------------------------------------------------------------------------------------------------------------

	this->initSubChunks(START, STOP);
	printf("--- init Sub Chunks done ---\n");
    printf("list of %d subchunks of %d length inizialized into SSC class\n", num_subchunks, subchunk_length);

	//inizialize processSuchunk outputs
	signal_2.samples_aligned.resize(signal_1.samples.size());	//dove non processa mette zeri
	signal_c.samples.resize(signal_1.samples.size());		//dove non processa mette zeri
	signal_c.bitsign.resize(signal_1.samples.size());		//dove non processa mette zeri

	this->processSubChunks(START, STOP);
	printf("--- process Sub Chunk done --- \n");
	
	this->getMonitor(START, STOP, monitoring);
	
	DataFlow * dfc = new DataFlow;
	this->getCombinedSignal(START, STOP, dfc);
	data_flow_c = *dfc;
	
	// ---------------------------------------------------------------------------------------------------------

	ichunk++;
	
	return 0;

}

