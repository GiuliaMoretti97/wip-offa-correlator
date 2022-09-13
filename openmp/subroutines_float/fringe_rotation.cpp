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
