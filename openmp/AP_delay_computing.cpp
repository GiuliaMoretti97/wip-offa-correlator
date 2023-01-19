#include "module.h"
#include <iomanip>
#include <cmath>
using Eigen::MatrixXf;
using Eigen::VectorXf;
using namespace std;

int nthreads;
int print;
const double pi = 3.141592653589793; //pi greco
const complex<double> img (0,1);
				     //
int main()
{
        
	//read polyphase filter matrix
	ifstream PF_data ("../data/Polyphase_Filter.txt");
	vector<float> Fvec;
	Fvec.reserve(128*64);
	read_polyphase_filter_matrix(PF_data, Fvec);

	//read dynamics file
        ifstream dyn_file("../TESTREAL_INPUT/TESTREALDATA_60SEC/dynamics");
        vector<double> dt0;
        vector<double> d0;
        vector<double> d1;
        vector<double> d2;
        read_real_dynamics(dyn_file, dt0, d0, d1, d2);

	//read signals files
        vector<char> q2;
        vector<char> i2;
        ifstream Q2_file ("../TESTREAL_INPUT/TESTREALDATA_60SEC/stationQ_2",ios::binary);
        ifstream I2_file ("../TESTREAL_INPUT/TESTREALDATA_60SEC/stationI_2",ios::binary);	
        read_char_vect(Q2_file, q2);
        read_char_vect(I2_file, i2);


	//read phase file
        ifstream phase1_file ("../TESTREAL_INPUT/TESTREALDATA_60SEC/phase_coeff1_new");
        ifstream phase2_file ("../TESTREAL_INPUT/TESTREALDATA_60SEC/phase_coeff2_new");
        vector<double> ft0_1;
        vector<double> ft0_2;
        vector<double> f0_1;
        vector<double> f0_2;
        vector<double> ff_1;
        vector<double> ff_2;
	vector<double> f1_1;
        vector<double> f1_2;
        vector<double> f2_1;
        vector<double> f2_2;
        vector<double> f3_1;
        vector<double> f3_2;
        read_real_phase(phase1_file, ft0_1, f0_1, ff_1, f1_1, f2_1, f3_1);
        read_real_phase(phase2_file, ft0_2, f0_2, ff_2, f1_2, f2_2, f3_2);

	for (int i=0; i<60; i++)
	{
		dt0[i] = i;
		ft0_1[i] = i;
		ft0_2[i] = i;
	}


	int tot_sec = 10;
	double fs = 8000000;
	int tot_samples = tot_sec*fs;
	double t0 = dt0[0];

	vector<double> delay;
	vector<double> t;
	vector<double> t2;
	vector<double> int_delay;
	vector<double> frac_delay;
	vector<int> now;
	vector<int> now2;
	delay.resize(tot_samples);
	int_delay.resize(tot_samples);
	frac_delay.resize(tot_samples);
	now.resize(tot_samples);
	now2.resize(tot_samples);
	vector< complex<float> > s2;
	s2.resize(tot_samples);
	t.resize(tot_samples);
	t2.resize(tot_samples);

	ofstream check_delay_file ("./check_delay_file");
	ofstream s2_int_check ("./s2_int_check_file");
	ofstream s2_rot_check ("./s2_rot_check_file");
	ofstream phi_check ("./phi_check_file");
	check_delay_file.precision(16);
	phi_check.precision(16);
	s2_int_check.precision(6);
	s2_rot_check.precision(6);


	omp_set_num_threads(16);
	

	#pragma omp parallel for 
	for (int ind = 0; ind<tot_samples; ind++)
	{
		//time
		t[ind] = double(ind)/fs + t0;
		now[ind] = floor(double(ind)/fs);

		delay[ind] = d0[now[ind]] + d1[now[ind]]*(t[ind]-dt0[now[ind]])  + d2[now[ind]]*(t[ind]-dt0[now[ind]])*(t[ind]-dt0[now[ind]]);
		int_delay[ind] = floor((double)delay[ind]*fs);
		frac_delay[ind] = (double)delay[ind]*fs - double(int_delay[ind]);

		//time2
		t2[ind] = t[ind] + delay[ind];
		now2[ind] = floor(t2[ind]-t0);
		
		//signal_2 
		s2[ind] = complex<float> (float(i2[ind]), float(q2[ind]));
	}

	vector< complex<float> > s2_int;
	s2_int.resize(tot_samples);
	//polyphase filter on 3seconds of data
	for (int ind = 32000000; ind<(tot_samples-8000000); ind++)
	{
                if ( abs(frac_delay[ind]) >=  numeric_limits<double>::epsilon() )
                {
                        //frac delay grande
                        int Row = round(frac_delay[ind]*128);
                        if (Row == 128)
                        {
                                //prendi quello dopo
				s2_int[ind] = s2[ind+int_delay[ind]+1];
                        }
                        else
                        {
                                complex<float> sum = 0;
                                for (int col=0; col<64; col++)
                                {
                                        sum += (s2[ind+int_delay[ind]-31+col])*(Fvec[Row*64+63-col]);
                                }
                                s2_int[ind] = sum;
                        }

                }
                else
                {
                        //frac delay piccolissimo
                        s2_int[ind] = s2[ind+int_delay[ind]];
                }

	}
	
	vector<double> phi_1;
	vector<double> phi_2;
	vector<double> delta_phi;
	vector < complex<double> >  s2_rot;;
	phi_1.resize(tot_samples);
	phi_2.resize(tot_samples);
	delta_phi.resize(tot_samples);
	s2_rot.resize(tot_samples);
	
	//fringe rotation on 3seconds of data
	for (int ind = 8000000; ind<(tot_samples-8000000); ind++)
	{


		//phi_1
		phi_1[ind] = (double)f0_1[now[ind]] + (double)ff_1[now[ind]]*t[ind] + (double)f1_1[now[ind]]*(t[ind] - ft0_1[now[ind]]) + (double)f2_1[now[ind]]*pow((t[ind] - ft0_1[now[ind]]),2) + (double)f3_1[now[ind]]*pow((t[ind] - ft0_1[now[ind]]),3);
		
		//phi_2
		phi_2[ind] = (double)f0_2[now2[ind]] + (double)ff_2[now2[ind]]*t2[ind] + (double)f1_2[now2[ind]]*(t2[ind] - ft0_2[now2[ind]]) + (double)f2_2[now2[ind]]*pow((t2[ind] - ft0_2[now2[ind]]),2) + (double)f3_2[now2[ind]]*pow((t2[ind] - ft0_2[now2[ind]]),3);
		
		//deltaPhi 
		delta_phi[ind] = (double) 2.0*pi*(phi_2[ind]-phi_1[ind]);		
		
		//s2_rot
		s2_rot[ind] = s2_int[ind]*complex<float>(exp(img*delta_phi[ind]));



	}
			


	for (int ind = 0; ind<tot_samples; ind++)
	{ 
		 check_delay_file <<now[ind] <<"   "<<delay[ind] <<"          " <<int_delay[ind] <<"          " <<frac_delay[ind] <<"          " <<frac_delay[ind]*128 <<endl;
	
		s2_int_check<<s2[ind] <<"      " <<s2_int[ind] <<endl;

		//phi_check <<phi_1[ind] <<"          " <<phi_2[ind] <<"          " <<(phi_2[ind] - phi_1[ind])  <<endl;

		//s2_rot_check <<s2_rot[ind] <<endl;
	
	}	
	check_delay_file.close();

	return 0;
}
