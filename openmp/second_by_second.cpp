#include "giulia_module.h"

using Eigen::MatrixXf;
using Eigen::VectorXf;
using namespace std;

int nthreads;
const double pi = 3.141592653589793; //pi greco 
const double secs=0; // 1secondo
		   
int main(int argc, char* argv[])
{	
	
	
	int sample; //iterator
	int num; //num tot of samples 
	int tot; //num of sample calculated each second
	int sec; //number of seconds
	
      	double fc; //frequency hz (1sec=num of samples)
	int span; //correlation span
	int plus = 150000; //addidion to the buffer
			  
	auto start=chrono::steady_clock::now();
	
	//first guess value 
	double tau_clock = 0;
	float w1 = 0.5;
	float w2 = 0.5;


	int ampcorr = 15; //correlation input

	nthreads = atoi(argv[1]);

	omp_set_num_threads(nthreads);

	//read polyphase filter matrix
	ifstream PF_data ("../data/Polyphase_Filter.txt");
	vector<float> Fvec;
	Fvec.reserve(128*64);
	read_polyphase_filter_matrix(PF_data, Fvec);

	//read signals files
        vector<float> q1;
        vector<float> i1;
        vector<float> q2;
        vector<float> i2;
        ifstream Q1_file ("../TESTREALDATA2/stationQ_1",ios::binary);
        ifstream I1_file ("../TESTREALDATA2/stationI_1",ios::binary);
        ifstream Q2_file ("../TESTREALDATA2/stationQ_2",ios::binary);
        ifstream I2_file ("../TESTREALDATA2/stationI_2",ios::binary);
        read_2byte_vect(Q1_file, q1);
        read_2byte_vect(I1_file, i1);
        read_2byte_vect(Q2_file, q2);
        read_2byte_vect(I2_file, i2);

	//read dynamics file
        ifstream dyn_file("../TESTREALDATA2/dynamics");
        vector<double> dt0;
        vector<double> d0;
        vector<double> d1;
        vector<double> d2;
        read_real_dynamics(dyn_file, dt0, d0, d1, d2);

	//read phase file
        ifstream phase1_file ("../TESTREALDATA2/phase_coeff1");
        ifstream phase2_file ("../TESTREALDATA2/phase_coeff2");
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
	
	/*
	printf("dt0_size = %d \n", dt0.size());
	printf("d0_size = %d \n", d0.size());
	printf("d1_size = %d \n", d1.size());
	printf("d2_size = %d \n", d2.size());
	*/

	/*
	for (int i=0; i<dt0.size(); i++)
        {
                printf("controllo tempo d  = %f \n", dt0[i]);
                printf("controllo tempo f = %f, %f \n", ft0_1[i], ft0_2[i]);
                printf("controllo dynamics = %e, %e, %e \n", d0[i], d1[i], d2[i] );
                printf("controllo phase 1 = %e, %e, %e, %e \n", f0_1[i], f1_1[i], f2_1[i], f3_1[i] );
                printf("controllo phase 2 = %e, %e, %e, %e \n", f0_2[i], f1_2[i], f2_2[i], f3_2[i] );
	}
	*/

	num = q1.size();
	sec = dt0.size();
	fc = double(num/sec);
	span = (double) 60*fc/1000; //cambia num per cambiare  ms di correlazione 
	printf("campioni num = %d \n", num);
	printf("seconsi = %d \n", sec);
	printf(" fc = %f \n", fc); 
	double conv = pow((1/fc),pow(10,9)); //from sample to ns
	
		
	//complex signals creatiotern	
	vector< complex<float> > complex_signal_1;
	vector< complex<float> > complex_signal_2;
	complex_signal(num,i1,q1,complex_signal_1);
	complex_signal(num,i2,q2,complex_signal_2);

	//signal num1 file check
	ofstream s1 ("./s1.txt");
	s1.precision(6);
	for (int i=0; i<i1.size(); i++)
	{
		s1<<"    " <<i1[i] <<"   " <<q1[i] <<"\n";
	}
	
	//open output files
	ofstream s2_int("./s2_int.txt");
	s2_int.precision(6);
	ofstream s2_rot("./s2_rot.txt");
	s2_rot.precision(6);
	ofstream CC_file("./CC_file.txt");
	CC_file.precision(10);


	double phase_clock = 0;

	//ITERATIONS ON SECONDS
	num = fc;
	for (int iter=0; iter<1; iter++)
	{
		if (iter == sec-1)
		{ 
			//tot = 50*fc/1000 -plus;
			tot = int(fc) - plus ;
		}
		else
		{	
			tot = int(fc);
			//tot = 50*fc/1000;
		}

		int first = iter*int(fc); 
		int last = first + tot  + plus - 1; 
		//int last = first + tot -1 ;

		//s1 buffer (1sec)
		vector< complex<float> > s1_new;
		for (sample = first; sample < (first+tot); sample++)
		{
			s1_new.push_back(complex_signal_1[sample]);
		}	
		printf(" SECOND = %d, length s1 = %d \n", iter, s1_new.size());

		//s2 buffer (1sec)
		vector< complex<float> > s2_buffer;
		for (sample = first; sample <= last; sample++)
		{
			s2_buffer.push_back(complex_signal_2[sample]);
		}
		printf("SECOND = %d, first sample index  = %d , last sample index = %d \n",iter, first, last);
		printf("size of s2 = %d (second = %d ) \n", s2_buffer.size(), iter);

		//dyn creation --> dyn = [d2, d1, d0, dt0] at each second
		vector<double> dyn;
		dyn.resize(4);
		dyn[0] = d2[iter];
		dyn[1] = d1[iter];
		dyn[2] = d0[iter];
		dyn[3] = dt0[iter];
		
		// filtro polifase 
		vector< complex<float> > s2_out;
		polyphase_filter(num, fc, tot, Fvec, tau_clock, dyn, s2_buffer, s2_out);	
		printf("filtro polifase finito \n");
		for (sample=0; sample<s2_out.size(); sample++)
		{
			s2_int <<"   " << real(s2_out[sample]) <<"     " << imag(s2_out[sample]) <<"\n";
		}	

		//fringe rotation
		vector< complex<float> > s2_new;
		complete_fringe_rotation(num, iter, fc, phase_clock, dyn, f0_1, f0_2, f1_1, f1_2, f2_1, f2_2, f3_1, f3_2, ft0_1, ft0_2, s2_out, s2_new);
		printf("fringe rotation finita \n");
		for (sample=0; sample<s2_new.size(); sample++)
		{
			s2_rot <<"   " << real(s2_new[sample]) <<"     " << imag(s2_new[sample]) <<"\n";
		}

		//sigma 
		complex<float> sigma_1, sigma_2;
		standard_deviation(s1_new, sigma_1);
		standard_deviation(s2_new, sigma_2);
		printf("Second = %d, sigma_1 = %f , sigma_2 = %f \n ", iter, sigma_1, sigma_2);


		// cross correalzion
		printf("span = %d \n", span);
		vector< complex<float> > s1_corr;
		vector< complex<float> > s2_corr;
		for (int i=0; i<span; i++)
		{
			s1_corr.push_back(s1_new[i]);
			s2_corr.push_back(s2_new[i]);
		}

		vector< complex<float> > CC;
		vector<float> CCnorm;
		vector<int> nc;
		seq_cross_correlation(ampcorr, s1_corr, s2_corr, sigma_1, sigma_2, CC, nc);

		for (sample=0; sample < nc.size(); sample++)
		{
			CCnorm.push_back(sqrt(norm(CC[sample])));
		}
		
		//parabilic fitting del coefficiente di correlazione
		float CC_max=  *max_element(CCnorm.begin(), CCnorm.end());
		int ind_max = max_element(CCnorm.begin(), CCnorm.end()) - CCnorm.begin();
		printf("SEC = %d, maximum not interpolated is %f at index %d corresponding to %d  \n", iter, CC_max, ind_max, nc[ind_max]);

		vector<float> cc_points;
		vector<int> time_points;
		vector<int> index;
		for (sample=0; sample < CC.size(); sample++)
		{
			if (CCnorm[sample] >= (CC_max/2))
			{
				index.push_back(sample); //indici che rispettano la condizione
			}
		}
		for (sample=index[0]-1; sample <= index[index.size()-1]+1; sample++)
		{
			cc_points.push_back(CCnorm[sample]);
			time_points.push_back(nc[sample]);
		}
	
		float max_value;
		float max_time;
		parabolic_fitting(cc_points, time_points, max_value, max_time);

		printf("SEC = %d, max_value = %f \n", iter, max_value);
		printf("SEC = %d, max_time = %e s \n", iter, max_time/fc);
		

		//combination
		vector< complex<float> > combined_signal;
		combination(s1_new, s2_new, w1, w2, combined_signal);
		printf("s_comb length = %d \n", combined_signal.size());
		
		phase_clock += atan2( imag(CC[ind_max]), real(CC[ind_max]));
		tau_clock += max_time/fc;
		printf("phase_clock = %f \n", phase_clock);
	
		//auto correlation coefficients
		float ac1, ac2, ac_comb;
		auto_correlation(s1_new, ac1);
		auto_correlation(s2_new, ac2);
		auto_correlation(combined_signal, ac_comb);
		printf("ac_1 = %f \n", ac1);
		printf("ac_2 = %f \n", ac2);
		printf("ac_comb = %f \n", ac_comb);


		//calcolo dei pesi
		double N01= pow(10, -66.2431143/10);
		double N1= (double) N01*fc;
		double SNR1,SNR2,SNR_comb;
		double P1 = ac1- N1;
		double A1=sqrt(P1);
		SNR1=P1/N1;
		double aux=SNR1/(1+SNR1);
		SNR2 = (pow(max_value,2))/(aux-(pow(max_value,2)));
		double N2=ac2/(1+SNR2);
		double P2=SNR2*N2;
		double A2=sqrt(P2);
		double Ncomb = (pow(w1,2))*N1 + (pow(w2,2))*N2;
		//weigths
		//w1=A1/norm(sigma_1);
		//w2=A2/norm(sigma_2);
		//gain
		double Gain1 = SNR_comb/SNR1;
		double Gain2 = SNR_comb/SNR2;


		



	}

	/*
	// cross correalzion
	printf("span = %d \n", span);
	vector< complex<float> > s1_corr;
	vector< complex<float> > s2_corr;
	for (int i=0; i<span; i++)
	{
		s1_corr.push_back(s1_new[i]);
		s2_corr.push_back(s2_new[i]);
	}

	vector< complex<float> > CC;
	vector<float> CCnorm;
	vector<int> nc;
	seq_cross_correlation(ampcorr, s1_corr, s2_corr, sigma_1, sigma_2, CC, nc);

	for (sample=0; sample < nc.size(); sample++)
	{
		CCnorm.push_back(sqrt(norm(CC[sample])));
	}
	
	ofstream CC_file ("./CC_file.txt");
	CC_file.precision(16);
	CC_file <<" " <<"nc_index" <<"   " <<"CC_I" << " , " <<"CC_Q" <<"   " <<"CC_norm" <<"\n";	
	for (sample=0; sample<nc.size(); sample++)
	{
		CC_file <<" " <<nc[sample] <<"   " <<real(CC[sample]) <<" , " <<imag(CC[sample]) <<"   " <<CCnorm[sample] <<"\n";
	}
	
	
	//parabilic fitting del coefficiente di correlazione
	float CC_max=  *max_element(CCnorm.begin(), CCnorm.end());
	int ind_max = max_element(CCnorm.begin(), CCnorm.end()) - CCnorm.begin();
	printf("maximum not interpolated is %f at index %d corresponding to %d  \n", CC_max, ind_max, nc[ind_max]);

	vector<float> cc_points;
	vector<int> time_points;
	vector<int> index;
	for (sample=0; sample < CC.size(); sample++)
	{
		if (CCnorm[sample] >= (CC_max/2))
		{
			index.push_back(sample); //indici che rispettano la condizione
		}
	}
	for (sample=index[0]-1; sample <= index[index.size()-1]+1; sample++)
	{
		cc_points.push_back(CCnorm[sample]);
		time_points.push_back(nc[sample]);
	}
	ofstream cc_tofit ("./cc_tofit.txt");
	cc_tofit.precision(10);
	cc_tofit <<" " <<"cc_points" <<"    " <<"time_points" <<"\n";
	for (sample = 0; sample<cc_points.size(); sample++)
	{
		cc_tofit <<" " <<cc_points[sample]  <<"    " <<time_points[sample] <<"\n";
	}
	
	float max_value;
	float max_time;
	parabolic_fitting(cc_points, time_points, max_value, max_time);

	printf("max_value = %f \n", max_value);
	printf("max_time = %f samples \n", max_time);

	
	//combination
	vector< complex<float> > combined_signal;
	combination(s1_new, s2_new, w1, w2, combined_signal);
	printf("s_comb length = %d \n", combined_signal.size());

	
	//auto correlation coefficients
	float ac1, ac2, ac_comb;
	auto_correlation(s1_new, ac1);
	auto_correlation(s2_new, ac2);
	auto_correlation(combined_signal, ac_comb);
	printf("ac_1 = %f \n", ac1);
	printf("ac_2 = %f \n", ac2);
	printf("ac_comb = %f \n", ac_comb);

	//---------- info print -----------------------------------------------------------------------
	printf(" fc = %d , seconds = %d \n", fc, sec);
	printf(" num = %d , used_samples = %d \n", num, tot);	
	//---------- results print ---------------------------------------------------------------------
	*/
	
	return 0;
}





