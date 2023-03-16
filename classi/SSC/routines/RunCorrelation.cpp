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

int SSC::RunCorrelation(DataFlow &data_flow_1, DataFlow &data_flow_2, DataFlow &data_flow_c, MonitorObject *&monitoring)
{
	
	cout << "dentro run correlation " <<endl;

	// set signals according to chunks
	set_signals(data_flow_1, data_flow_2);
	printf("--- set signals done ---\n");
	printf("signal_1 sample size = %d, signal 2 sample size = %d \n", signal_1.samples.size(), signal_2.samples.size());
        printf("signal 1 T0 = %.10f, signal 2 T0 = %.10f \n", signal_1.T0, signal_2.T0);
	printf(" >> signla_1.sigma size = %d \n", signal_1.sigma.size());

	
	printf(" Sigma into signal: \n");
	for (int ind=0; ind < signal_1.sigma.size(); ind++)
	{
		printf("ind = %d, sigma = %f  \n", ind, signal_1.sigma[ind]);
	}
	

	// merge buffers and update buffers for next step
	merge_buffers();
	printf("--- merge buffer done ---\n");
        printf("signal_1 + buffer sample size = %d, signal 2 + buffer  sample size = %d \n", signal_1.samples.size(), signal_2.samples.size());
        printf("fd records + buffer size = %d \n", fd.T0.size());
	
	
	printf(" Sigma into signal after buffer : \n");
	for (int ind=0; ind< signal_1.sigma.size(); ind++)
	{
		printf("ind = %d, sigma = %f  \n", ind, signal_1.sigma[ind]);
	}
	

	// --------------------------------------------------------------------------------------------------------------------------------------------
	// 	Subchunk logic
	
	double SymRate = signal_1.symbol_rate;
        int SL = signal_1.samples.size();
        int bL = int(init.buffer_time*SymRate);

        int START, STOP;
        int  subchunk_length, num_subchunks;

        evaluate_START(fd, SymRate, bL, START);
        STOP = SL - bL;
        int process_length = STOP - START;

	subchunk_organization(init.corr_time, SymRate, process_length, subchunk_length, num_subchunks);	


	printf("calculated subchunk length = %d \n", subchunk_length);
        printf("START = %d, STOP = %d \n", START, STOP);
        printf(" num_subchunks = %d \n", num_subchunks);
	
	//---------------------------------------------------------------------------------------------------------------------------------------------

	initSubChunks();
	printf("--- init Sub Chunks done ---\n");
        printf("list of %d subchunks of %d length inizialized into SSC class\n", num_subchunks, subchunk_length);

	//inizialize processSuchunk outputs
	signal_2.samples_aligned.resize(signal_1.samples.size());	//dove non processa mette zeri
	signal_c.samples.resize(signal_1.samples.size());		//dove non processa mette zeri

	processSubChunks();
	printf("--- process Sub Chunk done --- \n");
	
	ofstream s2_aligned ("./output_txt/s2_aligned");
	s2_aligned.precision(6);
	for (int ind=0; ind<signal_2.samples_aligned.size(); ind++)
	{
		s2_aligned << signal_2.samples_aligned[ind] <<"		" <<signal_1.samples[ind] <<"		" <<signal_c.samples[ind]  <<endl;
	}

	//MonitorObject * tm = new MonitorObject[num_subchunks];
	//getMonitor(tm);
	//monitoring = tm
	
	//DataFlow * dfc = new DataFlow;
	//getCombinedSignal(dfc);
	//data_flow_c = *dfc;
	
	return 0;
}

