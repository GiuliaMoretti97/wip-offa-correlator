#include "module_FSC.h"

int Subchunk::fringeRotation()
{	
	complex<double> imag (0,1); //complex unit
	double Fs = signal_1->Fsampling;
	//phase alignment 
	#pragma omp parallel for schedule(dynamic,1000000)
	for (int samp=start; samp<=end; samp++)
	{
		int now = floor(samp/Fs); //current second
		double tau = AP_delay[samp-start]; //delay
		double t0 = fd->t0[now]; //T0 of the current second
		double t = (signal_1->T0) + samp/Fs;
		int index; //index of the second for the phase
		double phi_1;
		double phi_2;
		double delta_phi;

		if ( (t+tau) <= (t0 + 1) && (t+tau) >= t0 )
                {
                        index = now;
                }
                if ( (t+tau) < t0)
                {
                        index = now -1;
                }
                if ( (t+tau) > (t0+1) )
                {
                        index = now+1;
                }
		
		double f0_1 = signal_1->phaseLO_polynomial[now][0];
		double ff_1 = signal_1->phaseLO_polynomial[now][1];
		double f1_1 = signal_1->phaseLO_polynomial[now][2];
		double f2_1 = signal_1->phaseLO_polynomial[now][3];
		double f3_1 = signal_1->phaseLO_polynomial[now][4];
		double ft0_1 = signal_1->phaseLO_T0[now];

		
		double f0_2 = signal_2->phaseLO_polynomial[index][0];
		double ff_2 = signal_2->phaseLO_polynomial[index][1];
		double f1_2 = signal_2->phaseLO_polynomial[index][2];
		double f2_2 = signal_2->phaseLO_polynomial[index][3];
		double f3_2 = signal_2->phaseLO_polynomial[index][4];
		double ft0_2 = signal_2->phaseLO_T0[index];

		phi_1 = (double)(ff_1*t) + (double)(f0_1 + f1_1*(t-ft0_1) + f2_1*pow((t-ft0_1),2) + f3_1*pow((t-ft0_1),3));
		phi_2 = (double)(ff_2*t) + (double)(f0_2 + f1_2*(t-ft0_2) + f2_2*pow((t-ft0_2),2) + f3_2*pow((t-ft0_2),3));
		delta_phi = phi_2 - phi_1;

		signal_2->samples_rotated[samp] = (signal_2->samples_interpolated[samp])*complex<float>(exp(imag*delta_phi));
		//cout <<"nella fase .................." <<signal_2->samples_interpolated[samp] <<endl;

	}
	
	return 0;

}
