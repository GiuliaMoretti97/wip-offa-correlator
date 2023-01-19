#include "module_FSC.h"

const double pi = 3.141592653589793;	//pi 
const complex<double> img (0,1);	//complex unit

int Subchunk::fringeRotation()
{	
	double Fs = signal_1->Fsampling;
	
	//OpenMP use
	omp_set_num_threads(init->nthreads);
		
	int buffer_offset; 
	if (ichunk == 0)
	{
		buffer_offset = 0;
	}
	else
	{
		buffer_offset = int(init->buffer_time*Fs);
	}

	double bt = init->buffer_time; //effective buffer time
	int br_1 = ceil(bt);	//entire records in a buffer in chunk_1
	int br_2 = ceil(2*bt);	//entire records in a buffer in chunk_2
	
	//t0 of the first record in the chunk
	double t01 = signal_1->phaseLO_T0[0];
	double t02 = signal_2->phaseLO_T0[0];

	#pragma omp parallel for schedule(dynamic,1000000)
	for (int samp=start; samp<end; samp++)
	{
			
		double t1 = double(samp)/Fs + ( double(br_1)-bt) + t01;	//time wrt chunk0 
		int now_1 = floor((double)(t1 - t01));			//index of the record into the chunk_1
		double t2 = t1 + AP_delay[samp-start];			// t+tau
		int now_2 = floor((double)(t2 - t02));			//index of the record into the chunk_2

		double RFtoCH_1 = signal_1->phaseLO_polynomial[now_1][0];
		double acc_1 = signal_1->phaseLO_polynomial[now_1][1];
		double f0_1 = signal_1->phaseLO_polynomial[now_1][2];
		double f1_1 = signal_1->phaseLO_polynomial[now_1][3];
		double f2_1 = signal_1->phaseLO_polynomial[now_1][4];
		double f3_1 = signal_1->phaseLO_polynomial[now_1][5];
		double ft0_1 = signal_1->phaseLO_T0[now_1];
		
		double RFtoCH_2 = signal_2->phaseLO_polynomial[now_2][0];
		double acc_2 = signal_2->phaseLO_polynomial[now_2][1];
		double f0_2 = signal_2->phaseLO_polynomial[now_2][2];
		double f1_2 = signal_2->phaseLO_polynomial[now_2][3];
		double f2_2 = signal_2->phaseLO_polynomial[now_2][4];
		double f3_2 = signal_2->phaseLO_polynomial[now_2][5];
		double ft0_2 = signal_2->phaseLO_T0[now_2];


		double phi_1 = (double)(RFtoCH_1*t1) + (double)(acc_1 + f0_1 + f1_1*(t1-ft0_1) + f2_1*pow((t1-ft0_1),2) + f3_1*pow((t1-ft0_1),3));
		double phi_2 = (double)(RFtoCH_2*t2) + (double)(acc_2 + f0_2 + f1_2*(t2 - ft0_2) + f2_2*pow((t2 - ft0_2),2) + f3_2*pow((t2 - ft0_2),3));
		double delta_phi = 2.0*pi*(phi_2 - phi_1) + (set->phi_pre);
		
		//save phase (to delete)
		signal_1->Phi[samp] = phi_1;
		signal_2->Phi[samp] = phi_2;
		
		//samples rotated 
		signal_2->samples_rotated[samp] = signal_2->samples_interpolated[samp]*complex<float>(exp(img*delta_phi));

		
		if (samp == start)
		{
			printf("phase_res at samp %d = %.10f rad \n", samp,  phase_res);
			/*
			printf("coefficienti phase_1 = %.10f, %.10f, %.10f, %.10f, %.10f, %.10f, %.10f \n", RFtoCH_1, acc_1, f0_1, f1_1, f2_1, f3_1, ft0_1);
			printf("coefficienti phase_2 = %.10f, %.10f, %.10f, %.10f, %.10f, %.10f, %.10f \n", RFtoCH_2, acc_2, f0_2, f1_2, f2_2, f3_2, ft0_2);
			printf("t = %.10f,   t+tau = %.10f \n", t1, t2);
			*/
		}


	}
	
	
	return 0;

}
