#include "module_FSC.h"
// merge signal_2 with the buffers (right and left wings)
//
int FSC::merge_buffers()
{	
	//stationID (keep the same)
	//station (keep the same)	
	
	//samples
	signal_2.samples.insert(signal_2.samples.begin(), buffer_1.samples.begin(), buffer_1.samples.end());	
	signal_2.samples.insert(signal_2.samples.end(), buffer_2.samples.begin(), buffer_2.samples.end());
	
	//Fsampling (keep the same) 
	
	//T0 
	
	//phaseLO_polynomial 
	signal_2.phaseLO_polynomial.insert(signal_2.phaseLO_polynomial.begin(), buffer_1.phaseLO_polynomial.begin(), buffer_1.phaseLO_polynomial.end());
	signal_2.phaseLO_polynomial.insert(signal_2.phaseLO_polynomial.end(), buffer_2.phaseLO_polynomial.begin(), buffer_2.phaseLO_polynomial.end());

	//phaseLO_T0 
	signal_2.phaseLO_T0.insert(signal_2.phaseLO_T0.begin(), buffer_1.phaseLO_T0.begin(), buffer_1.phaseLO_T0.end());
	signal_2.phaseLO_T0.insert(signal_2.phaseLO_T0.end(), buffer_2.phaseLO_T0.begin(), buffer_2.phaseLO_T0.end());

	//nominal_frequency
	//modulation_scheme
	//modulation_index
	//subcarrier_frequency
	//symbol_rate
	//N0
	
	//---------------------
	//SNR
	//pll_phase
	//samples_interpolated
	//samples_rotated
	//fft_filtered
	//samples_stopped
	//
	
	return 0;
	
	
	
}
