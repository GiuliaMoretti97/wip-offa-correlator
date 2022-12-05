#include "module_FSC.h"

//classi
//FSC
//Signal
//Subchunk
//Settings
//FD

int FSC::RunCorrelation()
{	

	//set s1, s2, buffer su s2
	//qui prendo i segnali
	FSC::set_signals(s1_new, s2_new);
	
	//merge s2+buffers e aggiorna signal_2
	FSC::merge_buffers();

	//allocate outputs 
	vector<double> h_SNR1;
	vector<double> h_SNR2;
	vector<double> h_SNRc;
	vector<double> h_time_res;
	vector<double> h_phase_res;
	vector<double> h_maxcorr;


	for (//ciclo sui subchunks)
	{
		//set subChunks
		FSC::initSubChunks();

		//processSubChunks
		FSC::processSubChunks();
	
		//get outputs
		FSC::getCombinedSignal();
		FSC::getAncillaryData(h_SNR1, h_SNR2, h_SNRc, h_time_res, h_phase_res, h_maxcorr);
	}

	return 0;
}

int main()
{
	FSC::RunCorrelation();
	return 0;
}

