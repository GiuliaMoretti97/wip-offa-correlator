#include "module.h"
#include <iomanip>
using Eigen::MatrixXf;
using Eigen::VectorXf;
using namespace std;

int nthreads;
int print;
const double pi = 3.141592653589793; //pi greco 


int main(int argc, char* argv[])
{	

	nthreads = atoi(argv[1]);
	omp_set_num_threads(nthreads);
	print = atoi(argv[2]); //

	
	int sample; //iterator
	int tot; //num of sample calculated each second
	int sec; //number of seconds
	double N01; //noise spectrum of first station
      	double fc; //frequency hz (1sec=num of samples)
	int plus = 60000; //addidion to the buffer
			  
	auto start=chrono::steady_clock::now();
	
	//first guess value 
	double tau_clock = 0;
	double phase_clock = 0;
	float w1 = 0.5;
	float w2 = 0.5;
	
	//input
	N01= pow(10, -65.71853736/10);
	//N01= pow(10, -36.4288178/10);
	fc = 8000000; //MHz
	sec = 60;
	
	int cl;
	int chunks;
	int cps;
	cl = 50*fc/1000; //chunk ms
	chunks = sec*fc/cl; //number of chunks
	cps = chunks/sec; //chunks per second
	
	int ampcorr = 15; //correlation input
	
	//read polyphase filter matrix
	ifstream PF_data ("../data/Polyphase_Filter.txt");
	vector<float> Fvec;
	Fvec.reserve(128*64);
	read_polyphase_filter_matrix(PF_data, Fvec);

	//read signals files
        vector<char> q1;
        vector<char> i1;
        vector<char> q2;
        vector<char> i2;
        ifstream Q1_file ("../TESTREAL_INPUT/TESTREALDATA_60SEC/stationQ_1",ios::binary);
        ifstream I1_file ("../TESTREAL_INPUT/TESTREALDATA_60SEC/stationI_1",ios::binary);
        ifstream Q2_file ("../TESTREAL_INPUT/TESTREALDATA_60SEC/stationQ_2",ios::binary);
        ifstream I2_file ("../TESTREAL_INPUT/TESTREALDATA_60SEC/stationI_2",ios::binary);	
        read_char_vect(Q1_file, q1);
        read_char_vect(I1_file, i1);
        read_char_vect(Q2_file, q2);
        read_char_vect(I2_file, i2);
	//printf("controllo q1, i1, q2, i2 = %d, %d, %d, %d \n", q1.size(), i1.size(), q2.size(), i2.size());

	//read dynamics file
        ifstream dyn_file("../TESTREAL_INPUT/TESTREALDATA_60SEC/dynamics");
        vector<double> dt0;
        vector<double> d0;
        vector<double> d1;
        vector<double> d2;
        read_real_dynamics(dyn_file, dt0, d0, d1, d2);

	//printf("controllo dynamic syze = %d, %d, %d, %d \n", dt0.size(), d0.size(), d1.size(), d2.size());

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

	//printf(" size of phase 1 : %d, %d, %d, %d, %d \n", ft0_1.size(), f0_1.size(), ff_1.size(), f1_1.size(), f2_1.size(), f3_1.size());

	//printf(" size of phase 1 : %d, %d, %d, %d, %d \n", ft0_2.size(), f0_2.size(), ff_2.size(), f1_2.size(), f2_2.size(), f3_2.size());
	
	printf(" ----- GENERAL INFO ----- \n"); 
	printf("chunks = %d \n", chunks);
	printf("chunk length = %d corresponding to %e s \n", cl, double(cl)/fc);
	printf("chunks per seocond = %d \n", cps);
	printf("secondi = %d \n", sec);
	printf(" fc = %f \n", fc); 
	printf("-------------------------------\n");
	
	ofstream max_corr ("../output_correlator_new/max_corr.txt"); //max_corr
	max_corr.precision(8);
	ofstream delay_res_updated ("../output_correlator_new/delay_res_updated.txt"); //delay_res
	ofstream phase_res_updated ("../output_correlator_new/phase_res_updated.txt"); //phase_res
	delay_res_updated.precision(16); 
	phase_res_updated.precision(16);
	ofstream snr_1 ("../output_correlator_new/snr_1.txt"); //snrs
	ofstream snr_2 ("../output_correlator_new/snr_2.txt");
	ofstream snr_c ("../output_correlator_new/snr_c.txt");
	ofstream gain_1 ("../output_correlator_new/gain_1.txt"); //gains
	ofstream gain_2 ("../output_correlator_new/gain_2.txt");
	snr_1.precision(8);
	snr_2.precision(8);
	snr_c.precision(8);
	gain_1.precision(8);
	gain_2.precision(8);
	ofstream clock_offset ("../output_correlator_new/clock_offset.txt"); //offsets
	ofstream phase_offset ("../output_correlator_new/phase_offset.txt");
	clock_offset.precision(16);
	phase_offset.precision(16);
	ofstream w1_file ("../output_correlator_new/w1_file.txt"); //w
	ofstream w2_file ("../output_correlator_new/w2_file.txt");
	w1_file.precision(8);	
	w2_file.precision(8);	

	//output file creation
	ofstream clock_file ("../output_correlator_new/clock_file.txt");
	ofstream phase_file ("../output_correlator_new/phase_file.txt");
	ofstream SNR_file ("../output_correlator_new/SNR_file.txt");
	ofstream CC_file("../output_correlator_new/CC_file.txt");
	ofstream gain_file("../output_correlator_new/gain_file.txt");
	ofstream s2_int ("../output_correlator_new/s2_int.txt");
	clock_file.precision(16);
	phase_file.precision(16);
	CC_file.precision(10);
	SNR_file.precision(10);
	gain_file.precision(10);
	s2_int.precision(6);
	
	

	clock_file <<"iter" <<"          "  <<"clock_offset" <<"          " <<"error_on_clock_offset (time_cc_max)" <<"\n";
	phase_file <<"iter" <<"          " <<"phase_offset" <<"          " <<"CC_phase" <<"\n";
	gain_file <<"iter" <<"          " <<"Gain_1" <<"          " <<"Gain_2" <<"\n";
	CC_file <<"iter" <<"          " <<"max of cross correlation" <<"          " <<"offset time" <<"\n";
	SNR_file <<"iter" <<"          "  <<"SNR_1" <<"          " <<"SNR_2" <<"          " <<"SNR_comb" <<"\n";
	

	//ITERATIONS ON SECONDS
	for (int iter=0; iter < chunks; iter++)
	{
		// iter = chunk attuale
		// now = secondo attuale corrispondente al chunk
		// tot = lunghezza del chunk (a meno che non sto alla fine allora lo faccio più piccolo)
		// first, last = seleziono buffer
		int now;
		now = floor(iter*sec/chunks); //current second

		if (iter == chunks-1)
		{ 
			tot = cl  - plus ;
		}
		else
		{	
			tot = cl ;
		}

		int first = iter*cl; 
		int last = first + tot + plus  -1 ;

		//s1 buffer (1sec)
		vector< complex<float> > s1_new;
		for (sample = first; sample < (first+tot); sample++)
		{
			s1_new.push_back( complex<float> (float(i1[sample]), float(q1[sample])));
		}
		

		//printf("s1_new fatto %d, size = %d  \n", iter, s1_new.size());	

		//s2 buffer (1sec)
		vector< complex<float> > s2_buffer;
		for (sample = first; sample <= last; sample++)
		{
			//s2_buffer.push_back(complex_signal_2[sample]);
			s2_buffer.push_back(complex<float> (float(i2[sample]), float(q2[sample])));
		}

		//printf("s2_buffer fatto %d, size = %d  \n",iter, s2_buffer.size());

		
		//dyn creation --> dyn = [d2, d1, d0, dt0] at each second
		vector<double> dyn;
		//dyn.resize(4);
		dyn.reserve(4);
		dyn[0] = d2[now];
		dyn[1] = d1[now];
		dyn[2] = d0[now];
		dyn[3] = dt0[now];

		//printf("dynamic vector creato iter %d  \n", iter);
		
		// filtro polifase 
		vector< complex<float> > s2_out;
		polyphase_filter(cl, now, iter, fc, tot, Fvec, tau_clock, dyn, s2_buffer, s2_out);	
		
		for (sample=0; sample<s2_out.size(); sample++)
		{
			s2_int <<" " <<real(s2_out[sample]) <<"     " <<imag(s2_out[sample]) <<"\n";
		}
		
		printf("filtro polifase fatto %d size = %d \n",iter, s2_out.size());

		//fringe rotation
		vector< complex<float> > s2_new;
		fringe_rotation(cl, iter, now, fc, phase_clock, dyn, f0_1, f0_2, ff_1, ff_2, f1_1, f1_2, f2_1, f2_2, f3_1, f3_2, ft0_1, ft0_2, s2_out, s2_new);
		
		printf("fringe rotation fatta %d, size = %d  \n",iter, s2_new.size());
		
		/*
		vector< complex<float> > s1_corr;
		vector< complex<float> > s2_corr;
		int Tcorr = 50*fc/1000; //50 ms
		for (sample=0; sample<Tcorr; sample++)
		{
			s1_corr.push_back(s1_new[sample]);
			s2_corr.push_back(s2_new[sample]);
		}
		*/ 

		//sigma 
		complex<float> sigma_1, sigma_2;
		standard_deviation(s1_new, sigma_1);
		standard_deviation(s2_new, sigma_2);
		printf("sigma_1 = %f, sigma_2 = %f", sigma_1, sigma_2);

		//cross correlation 
		vector< complex<float> > CC;
		vector<float> CCnorm;
		vector<int> nc;
		cross_correlation(nthreads, ampcorr, s1_new, s2_new, sigma_1, sigma_2, CC, nc);

		for (sample=0; sample < nc.size(); sample++)
		{
			CCnorm.push_back(sqrt(norm(CC[sample])));
		}
		
		//parabilic fitting del coefficiente di correlazione
		float CC_max=  *max_element(CCnorm.begin(), CCnorm.end());			//max element into the vector
		int ind_max = max_element(CCnorm.begin(), CCnorm.end()) - CCnorm.begin();	//index corresponding to max element 

		vector<float> cc_points;	//points of CC to interpolate 
		vector<int> time_points;	//corresponding times
		vector<int> index;		//corresponding index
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
	
		float max_value;	//interpolated value
		float max_time;		//corresponding time in samples unit
		parabolic_fitting(cc_points, time_points, max_value, max_time);	

		//printf("cross correlation fatta %d, max = %f  \n",iter, max_value);
		

		//combination
		vector< complex<float> > combined_signal;
		combination(s1_new, s2_new, w1, w2, combined_signal);

		//printf(" combination fatta %d \n",iter);
		
		//phase and offset update 
		double CC_phase =  atan2( imag(CC[ind_max]), real(CC[ind_max]));
		phase_clock += atan2( imag(CC[ind_max]), real(CC[ind_max]));
		tau_clock += (double) max_time/fc;
	
		//auto correlation coefficients
		float ac1, ac2, ac_comb;
		auto_correlation(s1_new, ac1);
		auto_correlation(s2_new, ac2);
		auto_correlation(combined_signal, ac_comb);

		//calcolo dei pesi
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
		//weigths update
		if (iter == 0 || iter == (now*cps + cps -1))
		{
			w1=(A1/N1)/((A1/N1)+(A2/N2));
			w2=(A2/N2)/((A1/N1)+(A2/N2));
		}

		//gain
		double Gain1 = SNR_comb/SNR1;
		double Gain2 = SNR_comb/SNR2;
		
		if (print == 1 && iter == (now*cps + cps -1))
		{
				printf(" ----- OUTPUT INFO AT SECOND %d ----- \n", now);
				printf("max_value of correlation function = %f \n", max_value);
				printf("time at max of cc  = %e s \n", max_time/fc);
				printf("tau_clock = %.6e s \n", tau_clock);
				printf("phase_clock = %.6f rad \n", phase_clock);
				printf("ac_1 = %f \n", ac1);
				printf("ac_2 = %f \n", ac2);
				printf("ac_comb = %f \n", ac_comb);
				printf(" gain = %f \n", 10*log10(Gain1));
				printf(" w1 = %.6f, w2 = %.6f , w1+w2 = %f \n", w1, w2, w1+w2);
		}

		
		max_corr <<max_value <<"\n";
		delay_res_updated <<tau_clock <<"\n";
		phase_res_updated <<phase_clock <<"\n";
		snr_1 <<10*log10(SNR1) <<"\n";
		snr_2 <<10*log10(SNR2) <<"\n";
		snr_c <<10*log10(SNR_comb) <<"\n";
		gain_1 <<10*log10(Gain1) <<"\n";
		gain_2 <<10*log10(Gain2) <<"\n";
		clock_offset <<max_time/fc <<"\n";
		phase_offset <<CC_phase <<"\n";
		w1_file <<w1 <<"\n";
		w2_file <<w2 <<"\n";

		
		/*
		//output files print
		CC_file <<iter  <<"          " <<max_value <<"           " <<max_time <<"\n"; 
		SNR_file <<iter <<"          " <<10*log10(SNR1) <<"          " <<10*log10(SNR2) <<"          " <<10*log10(SNR_comb) <<"\n"; 
		gain_file  <<iter <<"          " <<10*log10(Gain1) <<"          "  <<10*log10(Gain2) <<"\n";
		clock_file <<iter <<"          " <<tau_clock <<"          " <<max_time/fc <<"\n";
		phase_file <<iter <<"          " <<phase_clock <<"          " <<CC_phase <<"\n";
		//}
		*/

		

	}
	
	ofstream for_next_operation ("../for_next_operation.txt");
	for_next_operation <<tau_clock <<"\n" <<phase_clock <<"\n" <<w1;

	
	return 0;
}





