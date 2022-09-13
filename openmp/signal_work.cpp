#include "giulia_module.h"

using Eigen::MatrixXf;
using Eigen::VectorXf;
using namespace std;

int nthreads;
const double pi = 3.141592653589793; //pi greco 
const double secs=0; // 1secondo 

//----------------------------------------------MAIN -----------------------------------------------------------------------
int main(int argc, char* argv[])
{	
	

	int sample;
	int num; //num of samples 
	int tot; //used num of sample
	int sec; //number of seconds 
	string path_s1, path_s2, path_dyn, path_F, path_fr1, path_fr2;
		
		
	struct correlator_inputs ci;	
	string option;
	cout<<"Enter one between \n test_2_Mhz \n 40_Mhz \n" <<endl;
	cin >> option;
	printf("Prima di access_input\n");
	access_input(option, ci);
	printf("dopo access_input\n");

	printf("inizio assegnazione input\n");
	num = ci.numero_campioni;
	tot = ci.numero_campioni_usati;
	sec = ci.seconds;
	path_s1 = ci.path_to_s1;
	path_s2 = ci.path_to_s2;
	path_dyn = ci.path_to_dynamics;
	path_F = ci.path_to_F;
	path_fr1 = ci.path_to_fr1;
	path_fr2 = ci.path_to_fr2;
	printf("fine assegnazione input\n");
	printf("num = %d \n", num);
	printf("tot = %d \n", tot);
	printf("sec = %d \n", sec);

	
	int fc = num;
	int span;
	span = (double) 60*num/1000;

	auto start=chrono::steady_clock::now();


	double tau_clock = 0;
	int ampcorr = 6;
	double conv = pow((1/fc),pow(10,9)); //ns

	nthreads = atoi(argv[1]);

	omp_set_num_threads(nthreads);
	
	printf("Inizio input allocation\n");	
	//input allocation 
	vector<double> PHI0_1, PHI0_2, FLO_1, FLO_2;
	double *dyn_a = (double*) malloc( 20*sizeof(double) );
	double *dyn_b = (double*) malloc( 20*sizeof(double) );
	double *dyn_c = (double*) malloc( 20*sizeof(double) );
	vector<float> I1, I2, Q1, Q2;
	vector<float> Fvec;
	Fvec.resize(128*64);
	printf("Fine input allocation\n");

	ifstream station_data_1 (path_s1);
	ifstream station_data_2 (path_s2);
	ifstream LOfrequency_1 (path_fr1);
	ifstream LOfrequency_2 (path_fr2);
	ifstream PF_data (path_F);
	ifstream dynamics_data (path_dyn);

	//file reading 
	read_polyphase_filter_matrix(PF_data, Fvec);
	read_signal(station_data_1 ,num ,I1 ,Q1);
	read_signal(station_data_2, num, I2, Q2);
	read_frequency(LOfrequency_1,PHI0_1,FLO_1);
	read_frequency(LOfrequency_2,PHI0_2,FLO_2);
	read_dynamics(dynamics_data, dyn_a, dyn_b, dyn_c);

	
	//dynamic input
	vector<double> dyn;
	dyn.resize(3);
	dyn[0] = dyn_a[sec];
	dyn[1] = dyn_b[sec];
	dyn[2] = dyn_c[sec];
	//frequency input
	vector<double> ff;
	ff.resize(4);
	ff[0] = PHI0_1[sec];
	ff[1] = FLO_1[sec];
	ff[2] = PHI0_2[sec];
	ff[3] = FLO_2[sec];


	//complex signal 
	vector< complex<float> > complex_signal_1;
	vector< complex<float> > complex_signal_2;
	complex_signal(num,I1,Q1,complex_signal_1);
	complex_signal(num,I2,Q2,complex_signal_2);

	

	// buffer sig1
	vector< complex<float> > s1_new;
	for (sample=0; sample < tot ; sample++)
	{
		s1_new.push_back(complex_signal_1[sample]);
	}

	// filtro polifase 
	vector< complex<float> > s2_out;
	auto end_1=chrono::steady_clock::now();
	polyphase_filter(num, fc, tot, Fvec, tau_clock, dyn, complex_signal_2, s2_out);
	auto end_2=chrono::steady_clock::now();

	auto elapsed1 = std::chrono::duration_cast<std::chrono::microseconds>(end_2 - end_1).count();

	// fringe rotation
	vector< complex<float> > s2_new;
	auto end_3=chrono::steady_clock::now();
	fringe_rotation(num, tau_clock, dyn, ff,  s2_out, s2_new);
	auto end_4=chrono::steady_clock::now();


	auto elapsed2 = std::chrono::duration_cast<std::chrono::microseconds>(end_4 - end_3).count();


	// sigma
	auto end_5=chrono::steady_clock::now();
	complex<float> sigma_1, sigma_2;
	standard_deviation(s1_new, sigma_1);
	standard_deviation(s2_new, sigma_2);

	// cross correalzion
	vector< complex<float> > CC;
	vector<float> CCnorm;
	vector<int> nc;
	cross_correlation(nthreads, ampcorr, s1_new, s2_new, sigma_1, sigma_2, CC, nc);
	
	for (sample=0; sample < nc.size(); sample++)
	{ 
		CCnorm.push_back(sqrt(norm(CC[sample])));	
	}

	//parabilic fitting del coefficiente di correlazione
	float CC_max=  *max_element(CCnorm.begin(), CCnorm.end());
	int ind_max = max_element(CCnorm.begin(), CCnorm.end()) - CCnorm.begin();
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


	auto end_6=chrono::steady_clock::now();
	
	auto elapsed3 = std::chrono::duration_cast<std::chrono::microseconds>(end_6 - end_5).count();

	//combination
	float w1=0.5;
	float w2=0.5;
	vector< complex<float> > combined_signal;
	auto end_7=chrono::steady_clock::now();
	combination(s1_new, s2_new, w1, w2, combined_signal);
	auto end_8=chrono::steady_clock::now();

	auto elapsed4 = std::chrono::duration_cast<std::chrono::microseconds>(end_8 - end_7).count();

	auto end_9=chrono::steady_clock::now();

	//auto correlation coefficients
	float ac1, ac2, ac_comb;
	auto_correlation(s1_new, ac1);
	auto_correlation(s2_new, ac2);
	auto_correlation(combined_signal, ac_comb);

	//calcolo dei pesi
	double N01= pow(10, -30.11298/10);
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
	w1=A1/norm(sigma_1);
	w2=A2/norm(sigma_2);
	//gain
	double Gain1 = SNR_comb/SNR1;
	double Gain2 = SNR_comb/SNR2;
	
	auto end_10=chrono::steady_clock::now();

	auto elapsed5 = std::chrono::duration_cast<std::chrono::microseconds>(end_10 - end_9).count();

	//close files
	station_data_1.close();
	station_data_2.close();
	LOfrequency_1.close();
	LOfrequency_2.close();
	PF_data.close();
	dynamics_data.close();


	auto stop=chrono::steady_clock::now();
	auto total = std::chrono::duration_cast<std::chrono::microseconds>(stop - start).count();
	auto operations = std::chrono::duration_cast<std::chrono::microseconds>(end_10 -end_1 ).count();

	
	//PRINT ELAPSED TIMES
	printf(" \n----- ELAPSED TIMES -----\n");	
	printf("Elapsed time polyphase filter : %f s\n", (double)elapsed1/1000000.);
	printf("Elapsed time fringe rotation : %f s\n", (double)elapsed2/1000000.);
	printf("Elapsed time cross correlation : %f s\n", (double)elapsed3/1000000.);
	printf("Elapsed time combination: %f s\n", (double)elapsed4/1000000.);
	printf("Elapsed time autocorrelation and weights: %f s\n", (double)elapsed5/1000000.);

	printf("Elapsed time for main operations : %f s\n", (double)operations/1000000.);
	printf("Elapsed time TOTAL : %f s\n", (double)total/1000000.);

	//PRINT SOME OUTPUTS
	printf("\n----- RESULTS CHECK -----\n");
	//sig num1
	cout<< " Segnale num 1 " <<endl;
	for (sample=0; sample<10; sample++)
	{
		cout<< complex_signal_1[sample] <<"\n";
	}
	// sig num2
	cout<< " Segnale num 2 " <<endl;
	for (sample=0; sample<10; sample++)
	{
		cout<< complex_signal_2[sample] <<"\n";
	}
	//dynamics 
	cout<< "dynamics = " << dyn_a[0] <<"," << dyn_b[0] <<"," <<dyn_c[0] <<endl;
	// sig filtrato
	cout<<"filtro polifase check = " <<endl;
	for (sample=0; sample<10; sample++)
	{	
		cout<< s2_out[sample] <<"\n";
	}
	// sig fring rot 
	cout<<"fringe rotation check = " <<endl;
	for (sample=0; sample<10; sample++)
	{
		cout<< s2_new[sample] <<"\n";
	}
	//sigma
	cout<<" sigma_1 = " <<sigma_1 <<" sigma_2 = " <<sigma_2 <<endl;
	// complex corr coeff
	cout << " \n Correlation coefficient \n ";
	for (sample=0; sample < CC.size(); sample++)
	{ 	
		cout<< CC[sample] <<"\n"; 
	}
	// norm corr coeff	
	cout << " \n correlation coefficient modulo \n";
	for (sample=0; sample < nc.size(); sample ++)
	{ 	
		cout<< CCnorm[sample] <<"\n";
       	}
	// max corr coeff
	cout<< " massimo valore di CC e indice corrispondente " << CC_max <<"," <<ind_max <<"\n";
	// autocorr coeff	
	cout<<"\n ac1 = " <<ac1 <<" ac2 = " <<ac2  <<" ac_comb = " <<ac_comb <<endl;
	// snr
	printf(" SNR_1 = %f dB\n", 10*log10(SNR1));
	printf(" SNR_2 = %f dB\n", 10*log10(SNR2));
	// w
	cout <<"w1 = " <<w1 <<" w2 = " <<w2 <<endl; 
	//gains
	printf(" Gain 1 = %f dB\n", 10*log10(Gain1));
	printf(" Gain 2 = %f dB\n", 10*log10(Gain2));
	
	return 0;

}
