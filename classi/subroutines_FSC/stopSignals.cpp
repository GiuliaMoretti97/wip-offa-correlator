#include "module_FSC.h"

int Subchunk::stopSignals()
{	
	// DO PLL
	
	float i1, i2, q1, q2;		// samples
	float ibb1, ibb2, qbb1, qbb2;	// base band samples
	float carr_phase_1, carr_phase_2;

	signal_1->samples_stopped.resize(end-start);
	signal_2->samples_stopped.resize(end-start);

	for (int ind=start; ind<end; ind++)
	{
		i1 = real( signal_1->samples[ind]);
		i2 = real( signal_2->samples_rotated[ind]);
		q1 = imag( signal_1->samples[ind]);
		q2 = imag( signal_2->samples_rotated[ind]);

		// lock before doing clock
		carrier_locked_1 = signal_1->rem_carr_demod.GetCarrierLockStatus();
		carrier_locked_2 = signal_2->rem_carr_demod.GetCarrierLockStatus();
		// clock
		//signal_1->pll_phase[ind] = signal_1->rem_carr_demod.Clock(i1, q1, ibb1, qbb1);
		//signal_2->pll_phase[ind] = signal_2->rem_carr_demod.Clock(i2, q2, ibb2, qbb2);
		
		carr_phase_1 = signal_1->rem_carr_demod.Clock(i1, q1, ibb1, qbb1);
		carr_phase_2 = signal_2->rem_carr_demod.Clock(i2, q2, ibb2, qbb2);
		
		// save
		signal_1->samples_stopped[ind - start] = complex<float> (ibb1, qbb1);
		signal_2->samples_stopped[ind - start] = complex<float> (ibb2, qbb2);
	}
	
	
 	/* // NO PLL
	//temporaneo
	printf("Skip PLL function --> samples_stopped_1 = samples_1 and samples_stopped_2 = samples_rotated_2\n");
	for (int ind=0; ind<signal_1->samples.size(); ind++)
	{
		signal_1->samples_stopped[ind-start] = signal_1->samples[ind];
	}

	for (int ind=0; ind<signal_2->samples_rotated.size(); ind++)
	{
		signal_2->samples_stopped[ind-start] = signal_2->samples_rotated[ind];
	}
 	*/

	
	return 0;
}
