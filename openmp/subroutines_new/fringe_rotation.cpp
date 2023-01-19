#include "module.h"

const double pi = 3.141592653589793; //pi greco 
const complex<double> i (0,1); //complex unit	

//now = secondo corrente 
//iter = intervallino corrente 
//fringe rotation
int fringe_rotation(int cl, int iter, int now, double fc, double phase_clock, vector<double> &dyn, vector<double> &f0_1, vector<double> &f0_2, vector<double> &ff_1, vector<double> &ff_2,  vector<double> &f1_1, vector<double> &f1_2, vector<double> &f2_1, vector<double> &f2_2, vector<double> &f3_1, vector<double> &f3_2, vector<double> &ft_1, vector<double> &ft_2, vector< complex<float> > &s, vector< complex<float> > &s_rot)
{
	
	double da = dyn[0];
	double db = dyn[1];
	double dc = dyn[2];
	double dt0 = dyn[3];

	s_rot.resize(s.size());

	//ofstream s2_rot ("../output_correlator/s2_rot.txt");
        //s2_rot.precision(16);
	//ofstream s2_rot_phase ("../output_correlator/s2_rot_phase.txt");
        //s2_rot_phase.precision(16);

	#pragma omp parallel for schedule(dynamic,1000000)
       	for (int sample=0; sample<s.size(); sample ++)
	{
			
		double t = (double)dt0 + (double) sample/fc + (double(iter)*double(cl)/fc) - (double)now;
		double tau = (double)da*(t-dt0)*(t-dt0) + (double)db*(t-dt0) + (double)dc;
		//double tau = (double)(delay);
		int intsamp = floor((double)tau*fc);	
		int index;


		if ( (t+tau) <= (dt0 + 1) && (t+tau) >= dt0 )
		{	
			index = now;
		}
		if ( (t+tau) < dt0)
		{
			index = now -1;
		}
		if ( (t+tau) > (dt0+1) )
		{
			index = now+1;
		}

			//printf("sample= %d, intsamp = %d \n",  sample, intsamp);
			//printf("sample+intsamp = %d \n", sample+intsamp);
			//printf( " %d, %d, %f \n", sample,  index, t+delay );
			//printf(" coeff = %f, %f, %f, %f, %f \n", f0_2[index], f1_2[index], f2_2[index], f3_2[index], ft_2[index]);
			//printf(" f1_1 = %f \n", f1_1[now]);
			printf(" t-ft1 = %e \n", t-ft_1[now]);

		//double time1=t-ft_1[now];
		//double time2=t+tau-ft_2[index];

		//printf(" iter = %d, ff_1 = %f , ff_2 = %f \n", iter, ff_1[now], ff_2[index]);
		long double phi_1 = (long double)(ff_1[now]*t) + (double)(f0_1[now] + f1_1[now]*(t-ft_1[now]) + f2_1[now]*pow((t-ft_1[now]),2) + f3_1[now]*pow((t-ft_1[now]),3));
			
		long double phi_2 = (long double)(ff_2[index]*(t+tau))  + (double)(f0_2[index] + f1_2[index]*(t+tau-ft_2[index]) + f2_2[index]*pow((t+tau-ft_2[index]),2) + f3_2[index]*pow((t+tau-ft_2[index]),3));
		//printf( " %f, %f %.9e \n", phi_1,  phi_2, t+tau-ft_2[index] );

		long double delta_phi = (long double) 2.0*pi*(phi_2-phi_1) +  (double)phase_clock;
		
		if (sample == 8000000)
		{
			printf("%.10f          %.10f \n", phi_1, phi_2);
		}

		s_rot[sample] = s[sample]*complex<float>(exp(i*delta_phi));
			
		//s2_rot <<"    " <<t+tau <<"     " <<real(s_rot[sample]) <<"     " <<imag(s_rot[sample])<< "\n";
		//s2_rot_phase <<"    " <<delta_phi <<"     " <<phi_2*2*pi <<"     "<<tau << "\n";
		//
		//printf(" fringe rot sample = %d \n", sample);
	}

	return 0;


}


