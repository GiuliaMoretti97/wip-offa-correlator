#include "module_SSC.h"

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
//      nitSubChunks()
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
	
	// merge buffers and update buffers for next step
	merge_buffers();
	printf("--- merge buffer done ---\n");
        printf("signal_1 + buffer sample size = %d, signal 2 + buffer  sample size = %d \n", signal_1.samples.size(), signal_2.samples.size());
        printf("fd records + buffer size = %d \n", fd.T0.size());

	//calculate num_subchunks

	//initSubChunks();

	//processSubChunks();

	/*
	//Save Reference time = time0 of first record of first chunk
        TimeTag TimeTag0;
        if (ichunk == 0)
        {
                TimeTag0.year = data_flow_1.records[0].header.timetag0_year;
                TimeTag0.doy = data_flow_1.records[0].header.timetag0_doy;
                TimeTag0.sod = data_flow_1.records[0].header.timetag0_sod;
                TimeTag0.pico = data_flow_1.records[0].header.timetag0_pico;

        }
	*/
	
	//MonitorObject * tm = new MonitorObject[num_subchunks];
	//getMonitor(tm, TimeTag0);
	//monitoring = tm
	
	//DataFlow * dfc = new DataFlow;
	//getCombinedSignal(dfc, TimeTag0);
	//data_flow_c = *dfc;
	
	return 0;
}

