#include "module_FSC.h"

int FSC::getCombinedSignal()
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
	

	//era tutto sbagliato
	//
		
	return 0;
}
