#include "giulia_module.h"

const double pi = 3.141592653589793; //pi greco 
const complex<double> i (0,1);	

//fringe rotation
int fringe_rotation(int num, double tau_clock, vector<double> &dyn, vector<double> &ff, vector< complex<float> > &s, vector< complex <float> > &s_rot)
{ 
	double phi0_1 = ff[0];
	double phi0_2 = ff[2];
	double fLO_1 = ff[1];
	double fLO_2 = ff[3];
	double da = dyn[0];
	double db = dyn[1];
	double dc = dyn[2];


	s_rot.resize(s.size());
	#pragma omp parallel for schedule(dynamic,1000000)
	for (int sample=0; sample < s.size(); sample++)
	{ 
		double tspan = (double) sample/num;
		double delay = da*tspan*tspan + db*tspan + dc;
		double tau = delay + tau_clock;
		
		double delta_phi = ( phi0_2 - phi0_1) + (2*pi*tspan*(fLO_2-fLO_1)) + (2*pi*fLO_2*tau);
		s_rot[sample] = s[sample]*complex<float>(exp(i*delta_phi));
	}

	return 0;

}


//fringe rotation dyn
int dyn_fringe_rotation(int num, double tau_clock, vector<double> &dyn, vector<double> &ff_1, vector<double> &ff_2, vector< complex<float> > &s, vector< complex <float> > &s_rot)
{ 

	ofstream phase_out ("./phase_out.txt");
	phase_out.precision(16);
	double da = dyn[0];
	double db = dyn[1];
	double dc = dyn[2];
	double dt0 = dyn[3];
	printf("dt0 = %e \n", dyn[3]);
	printf("ft0 = %e , %e \n", ff_1[4], ff_2[4]);

	s_rot.resize(s.size());
	#pragma omp parallel for schedule(dynamic,1000000)
	for (int sample=0; sample < s.size(); sample++)
	{ 
		double t = (double)dt0 + (double) sample/num;
		double delay = (double)da*(t-dt0)*(t-dt0) + (double)db*(t-dt0) + (double)dc;
		double tau = (double)(delay + tau_clock);
		
		double phi_1 = (double)(ff_1[0] + ff_1[1]*(t-ff_1[4]) + ff_1[2]*pow((t-ff_1[4]),2) + ff_1[3]*pow((t-ff_1[4]),3));
		double phi_2 = (double)(ff_2[0] + ff_2[1]*(t+tau-ff_2[4]) + ff_2[2]*pow((t+tau-ff_2[4]),2) + ff_2[3]*pow((t+tau-ff_2[4]),3));
		double delta_phi = (double) 2*pi*(phi_2-phi_1);
		s_rot[sample] = s[sample]*complex<float>(exp(i*delta_phi));

		phase_out<<" " <<t <<"   " <<2*pi*phi_1 <<"   " <<2*pi*phi_2 <<"   " <<delta_phi <<"\n";

	}

	return 0;
}


//fringe rotation complete
int complete_fringe_rotation(int num, int iter, double fc, double phase_clock, vector<double> &dyn, vector<double> &f0_1, vector<double> &f0_2, vector<double> &f1_1, vector<double> &f1_2, vector<double> &f2_1, vector<double> &f2_2, vector<double> &f3_1, vector<double> &f3_2, vector<double> &ft_1, vector<double> &ft_2, vector< complex<float> > &s, vector< complex<float> > &s_rot)
{
	
	double da = dyn[0];
	double db = dyn[1];
	double dc = dyn[2];
	double dt0 = dyn[3];

	s_rot.resize(s.size());
	ofstream phase ("./phase.txt");
	phase.precision(10);

	#pragma omp parallel for schedule(dynamic,1000000)
       	for (int sample=0; sample<s.size(); sample ++)
	{
			
		double t = (double)dt0 + (double) sample/fc;
		double delay = (double)da*(t-dt0)*(t-dt0) + (double)db*(t-dt0) + (double)dc;
		double tau = (double)(delay);
		int intsamp = floor((double)tau*fc);	
		int index;

		if ( (sample+intsamp) < fc )
		{	
			index = iter;
		}
		else 
		{
			//printf("sono enrato nel ciclo \n");
			index = iter+1;
		}
		if (sample == 1)
		{ 
			printf("sample= %d, intsamp = %d \n",  sample, intsamp);
			//printf("sample+intsamp = %d \n", sample+intsamp);
			//printf(" INDEX = %d \n", index);
			//printf(" coeff = %f, %f, %f, %f, %f \n", f0_2[index], f1_2[index], f2_2[index], f3_2[index], ft_2[index]);
			printf(" f1_1 = %f \n", f1_1[iter]);
			printf(" t-ft1 = %e \n", t-ft_1[iter]);
		}	

		double phi_1 = (double)(f0_1[iter] + f1_1[iter]*(t-ft_1[iter]) + f2_1[iter]*pow((t-ft_1[iter]),2) + f3_1[iter]*pow((t-ft_1[iter]),3));
			
		double phi_2 = (double)(f0_2[index] + f1_2[index]*(t+tau-ft_2[index]) + f2_2[index]*pow((t+tau-ft_2[index]),2) + f3_2[index]*pow((t+tau-ft_2[index]),3));
		
		double delta_phi = (double) 2*pi*(phi_2-phi_1) +  phase_clock;

		phase <<" " <<2*pi*phi_1 <<"    " <<2*pi*phi_2 	<<"    " <<delta_phi <<"\n";

		s_rot[sample] = s[sample]*complex<float>(exp(i*delta_phi));
			
	}

	return 0;


}


//now = secondo corrente 
//iter = intervallino corrente 
//fringe rotation try with 50ms
int try_complete_fringe_rotation(int iter, int now, double fc, double phase_clock, vector<double> &dyn, vector<double> &f0_1, vector<double> &f0_2, vector<double> &f1_1, vector<double> &f1_2, vector<double> &f2_1, vector<double> &f2_2, vector<double> &f3_1, vector<double> &f3_2, vector<double> &ft_1, vector<double> &ft_2, vector< complex<float> > &s, vector< complex<float> > &s_rot)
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
			
		double t = (double)dt0 + (double) sample/fc + (double(iter)*50.0/1000.0) - (double)now;
		double delay = (double)da*(t-dt0)*(t-dt0) + (double)db*(t-dt0) + (double)dc;
		double tau = (double)(delay);
		int intsamp = floor((double)tau*fc);	
		int index;

		int aux = 0;
		//int aux = (iter - 20*now)*400000 ; 

		//if ( (aux +sample+intsamp) < fc )
		if ( (t+delay) < (dt0 + 1) )
		{	
			index = now;
		}
		else 
		{
			index = now +1;
		}
			//printf("sample= %d, intsamp = %d \n",  sample, intsamp);
			//printf("sample+intsamp = %d \n", sample+intsamp);
			//printf( " %d, %d, %f \n", sample,  index, t+delay );
			//printf(" coeff = %f, %f, %f, %f, %f \n", f0_2[index], f1_2[index], f2_2[index], f3_2[index], ft_2[index]);
			//printf(" f1_1 = %f \n", f1_1[now]);
			//printf(" t-ft1 = %e \n", t-ft_1[now]);

		//double time1=t-ft_1[now];
		//double time2=t+tau-ft_2[index];

		double phi_1 = 8410655488.0*ft_1[now]+(double)(f0_1[now] + f1_1[now]*(t-ft_1[now]) + f2_1[now]*pow((t-ft_1[now]),2) + f3_1[now]*pow((t-ft_1[now]),3));
			
		double phi_2 = 8410395700.186916*ft_2[index]+(double)(f0_2[index] + f1_2[index]*(t+tau-ft_2[index]) + f2_2[index]*pow((t+tau-ft_2[index]),2) + f3_2[index]*pow((t+tau-ft_2[index]),3));
		
		//double phi_1 = 8410655488.0*ft_1[now]+(double)(f0_1[now] + f1_1[now]*(time1) + f2_1[now]*pow((time1),2) + f3_1[now]*pow((time1),3));
			
		//double phi_2 = 8410395700.186916*ft_2[index]+(double)(f0_2[index] + f1_2[index]*(time2) + f2_2[index]*pow((time2),2) + f3_2[index]*pow((time2),3));
		//printf( " %f, %f %.9e \n", phi_1,  phi_2, t+tau-ft_2[index] );

		double delta_phi = (double) 2.0*pi*(phi_2-phi_1) +  phase_clock;


		s_rot[sample] = s[sample]*complex<float>(exp(i*delta_phi));
			
		//s2_rot <<"    " <<t+tau <<"     " <<real(s_rot[sample]) <<"     " <<imag(s_rot[sample])<< "\n";
		//s2_rot_phase <<"    " <<delta_phi <<"     " <<phi_2*2*pi <<"     "<<tau << "\n";
		//
		//printf(" fringe rot sample = %d \n", sample);
	}

	return 0;


}


