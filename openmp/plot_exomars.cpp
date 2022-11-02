#include <iostream>
#include <cmath>
#include <fstream>
#include <string>
#include <cstring>
#include <sstream>
#include <vector>
#include <complex>
#include <algorithm>
#include <Eigen/Dense>
#include <ctime>
#include <omp.h>
#include <chrono>
#include "giulia_module.h"
double pi = 3.141592653589793;

int main()
{
	double fc = 8*1000000;
	int secondi = 300;
	int tot;
	tot = fc*secondi;
	printf("fc = %f \n", fc);
	printf("secondi = %d \n",secondi);
	printf("tot = %d \n", tot);
	//read dynamics file
	ifstream dyn_file("./dynamics_exomars");
	ifstream phase1_file("./phase1_exomars");
	ifstream phase2_file("./phase2_exomars");

	vector<double> dt0;
	vector<double> d0;
	vector<double> d1;
	vector<double> d2;
	read_real_dynamics(dyn_file, dt0, d0, d1, d2);

	vector<double> ft0_1;
	vector<double> ft0_2;
	vector<double> f0_1;
	vector<double> f0_2;
	vector<double> f1_1;
	vector<double> f1_2;
	vector<double> f2_1;
	vector<double> f2_2;
	vector<double> f3_1;
	vector<double> f3_2;
	read_real_phase(phase1_file, ft0_1, f0_1, f1_1, f2_1, f3_1);
	read_real_phase(phase2_file, ft0_2, f0_2, f1_2, f2_2, f3_2);
	
	vector<double> delay;
	vector<double> phase1;
	vector<double> phase2;
	delay.reserve(tot);
	phase1.reserve(tot);
	phase2.reserve(tot);
	for (int i=0; i<tot; i++)
	{
		double t = (double) i/fc + dt0[0];
		int now = int(t-dt0[0]);
		//printf("now = %d \n",now);

		delay.push_back( d0[now] + d1[now]*(t-dt0[now]) + d2[now]*(t-dt0[now])*(t-dt0[now]));


		phase1.push_back( (double)( 8410655488.0*ft0_1[now] + (double)(f0_1[now] + f1_1[now]*(t-ft0_1[now]) + f2_1[now]*pow((t-ft0_1[now]),2) + f3_1[now]*pow((t-ft0_1[now]),3))-8410655488.0*ft0_1[0] ));



		int index;
		if ( t + delay[i] > dt0[now] +1 )
		{
			index = now +1;
		}
		else 
		{
			index = now;
			//printf("index = %d \n", index);
		}	
			
		phase2.push_back( (double)( 8410395700.186916*ft0_2[index]+ (double)(f0_2[index] + f1_2[index]*(t+delay[i]-ft0_2[index]) + f2_2[index]*pow((t+delay[i]-ft0_2[index]),2) + f3_2[index]*pow((t+delay[i]-ft0_2[index]),3))-  8410395700.186916*ft0_2[0] ));
	
	}

	ofstream delay_exomars ("./delay_exomars");
	ofstream phi1_exomars ("./phi1_exomars");
	ofstream phi2_exomars ("./phi2_exomars");
	ofstream delta_phi_exomars ("./delta_phi_exomars");
	delay_exomars.precision(16);
	phi1_exomars.precision(16);
	phi2_exomars.precision(16);
	delta_phi_exomars.precision(16);
	for (int i=0; i<tot; i++)
	{
		delay_exomars << delay[i] <<"\n";
		phi1_exomars << 2*pi*phase1[i] <<"\n";
		phi2_exomars <<2*pi*phase2[i] <<"\n";
		delta_phi_exomars << 2*pi*(phase2[i]-phase1[i]) <<"\n";

	}
}
