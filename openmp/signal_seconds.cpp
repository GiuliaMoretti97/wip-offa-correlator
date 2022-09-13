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
	int tot; //num of sample calculated each second
	int sec; //number of seconds
	int chunks; //number of chunks
	int cl; //chunk lenght
	int cps;//cunks per second
	
      	double fc; //frequency hz (1sec=num of samples)
	int plus = 150000; //addidion to the buffer
			  
	auto start=chrono::steady_clock::now();
	
	//first guess value 
	double tau_clock = 0;
	float w1 = 0.5;
	float w2 = 0.5;

	fc = 8000000; //MHz
	sec = 5;
	cl = 50*fc/1000; //50ms
	chunks = sec*fc/cl; //100
	cps = chunks/sec; //20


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
	

	int num;
	num = q1.size();
	//sec = dt0.size();
	//fc = double(num/sec);
	printf("chunks = %d \n", chunks);
	printf("chunk length = %d \n", cl);
	printf("chunks per seocond = %d \n", cps);
	printf("campioni num = %d \n", num);
	printf("seconsi = %d \n", sec);
	printf(" fc = %f \n", fc); 
	
		
	//complex signals creatiotern	
	vector< complex<float> > complex_signal_1;
	vector< complex<float> > complex_signal_2;
	complex_signal(num,i1,q1,complex_signal_1);
	complex_signal(num,i2,q2,complex_signal_2);

	//signal num1 file check
	ofstream s1 ("../outcorr/s1.txt");
	s1.precision(6);
	for (int i=0; i<i1.size(); i++)
	{
		s1<<"    " <<i1[i] <<"   " <<q1[i] <<"\n";
	}
	
	//open output files
	ofstream s2_buffer_file ("../outcorr/s2_buffer.txt");
	s2_buffer_file.precision(6);
	ofstream s2_int("../outcorr/s2_int.txt");
	s2_int.precision(6);
	ofstream s2_rot("../outcorr/s2_rot.txt");
	s2_rot.precision(6);
	ofstream CC_file("../outcorr/CC_file.txt");
	CC_file.precision(10);
	ofstream SNR_file ("../outcorr/SNR_file.txt");
	SNR_file.precision(10);
	ofstream gain_file ("../outcorr/gain_file.txt");
	gain_file.precision(10);
	ofstream clock_file ("../outcorr/clock_file.txt");
	clock_file.precision(10);
	ofstream phase_file ("../outcorr/phase_file.txt");
	phase_file.precision(10);


	double phase_clock = 0;

	//ITERATIONS ON SECONDS
	for (int iter=0; iter<chunks; iter++)
	{
		if (iter == chunks-1)
		{ 
			tot = cl  - plus ;
			//tot = cl;
		}
		else
		{	
			tot = cl ;
		}

		int first = iter*cl; 
		int last = first + cl + plus  -1 ;
		printf("tot = %d \n", tot);
		printf(" first = %d, last = %d \n", first, last);

		//s1 buffer (1sec)
		vector< complex<float> > s1_new;
		for (sample = first; sample < (first+tot); sample++)
		{
			s1_new.push_back(complex_signal_1[sample]);
		}	
		printf(" iter = %d, length s1 = %d \n", iter, s1_new.size());

		//s2 buffer (1sec)
		vector< complex<float> > s2_buffer;
		for (sample = first; sample <= last; sample++)
		{
			s2_buffer.push_back(complex_signal_2[sample]);
		}
		printf("iter = %d, first sample index  = %d , last sample index = %d \n",iter, first, last);
		printf("size of s2 buffer = %d ( iter  = %d ) \n", s2_buffer.size(), iter);
		
		for (sample=0; sample< s2_buffer.size(); sample++)
		{
			s2_buffer_file <<"    " <<real(s2_buffer[sample]) <<"    " <<imag(s2_buffer[sample]) <<"\n";
		}

		//current scond
		int now;
		now = floor(iter*sec/chunks);
		printf(" now = %d \n", now);
		//dyn creation --> dyn = [d2, d1, d0, dt0] at each second
		vector<double> dyn;
		dyn.resize(4);
		dyn[0] = d2[now];
		dyn[1] = d1[now];
		dyn[2] = d0[now];
		dyn[3] = dt0[now];
		printf(" dyn at iter %d = %e, %e, %e, %e \n", iter, dyn[0], dyn[1], dyn[2], dyn[3]);
		
		// filtro polifase 
		vector< complex<float> > s2_out;
		try_polyphase_filter(now, iter, fc, tot, Fvec, tau_clock, dyn, s2_buffer, s2_out);	
		printf("filtro polifase finito \n");
		printf("s2 interpolato size = %d \n", s2_out.size());
		for (sample=0; sample<s2_out.size(); sample++)
		{
			s2_int <<"   " << real(s2_out[sample]) <<"     " << imag(s2_out[sample]) <<"\n";
		}	

		//fringe rotation
		vector< complex<float> > s2_new;
		try_complete_fringe_rotation(iter, now, fc, phase_clock, dyn, f0_1, f0_2, f1_1, f1_2, f2_1, f2_2, f3_1, f3_2, ft0_1, ft0_2, s2_out, s2_new);
		printf("fringe rotation finita \n");
		for (sample=0; sample<s2_new.size(); sample++)
		{
			s2_rot <<"   " << real(s2_new[sample]) <<"     " << imag(s2_new[sample]) <<"\n";
		}

		//sigma 
		complex<float> sigma_1, sigma_2;
		standard_deviation(s1_new, sigma_1);
		standard_deviation(s2_new, sigma_2);



		vector< complex<float> > CC;
		vector<float> CCnorm;
		vector<int> nc;
		seq_cross_correlation(ampcorr, s1_new, s2_new, sigma_1, sigma_2, CC, nc);

		for (sample=0; sample < nc.size(); sample++)
		{
			CCnorm.push_back(sqrt(norm(CC[sample])));
		}
		
		//parabilic fitting del coefficiente di correlazione
		float CC_max=  *max_element(CCnorm.begin(), CCnorm.end());
		int ind_max = max_element(CCnorm.begin(), CCnorm.end()) - CCnorm.begin();
		printf("iter = %d, maximum not interpolated is %f at index %d corresponding to %d  \n", iter, CC_max, ind_max, nc[ind_max]);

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
		//printf("s_comb length = %d \n", combined_signal.size());
		
		double Dphi = atan2( imag(CC[ind_max]), real(CC[ind_max]));
		phase_clock +=  atan2( imag(CC[ind_max]), real(CC[ind_max]));
		tau_clock += (double) max_time/fc;
		//tau_clock =0;
		printf("tau_clock = %e \n", tau_clock);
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
		double N01= pow(10, -65.71853736/10);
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
		double Pcomb = ac_comb - Ncomb;
	        SNR_comb = Pcomb/Ncomb;	
		//weigths
		//w1=A1/norm(sigma_1);
		//w2=A2/norm(sigma_2);
		//gain
		double Gain1 = SNR_comb/SNR1;
		double Gain2 = SNR_comb/SNR2;

		printf(" SNR_1 = %f dB \n", 10*log10(SNR1));
		printf(" SNR_2 = %f dB \n", 10*log10(SNR2));
		printf(" SNR_comb = %f dB \n", 10*log10(SNR_comb));
		printf("gain = %f dB \n", 10*log10(Gain1));
		


		//output files print
		CC_file <<" " <<iter <<"    " <<max_value <<"     " <<max_time <<"\n";
		SNR_file <<" " <<iter <<"    " <<10*log10(SNR1) <<"    " <<10*log10(SNR2) <<"    " <<10*log10(SNR_comb) <<"\n";
	       	gain_file <<" " <<iter <<"    " <<Gain1 <<"    " <<10*log10(Gain1) <<"\n";
		clock_file <<" " <<iter <<"    " <<max_time/fc <<"    " <<tau_clock <<"\n";
		phase_file <<" " <<iter <<"    " <<Dphi <<"    " <<phase_clock <<"\n";	

	}

	
	return 0;
}





