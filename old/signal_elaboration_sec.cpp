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
using Eigen::MatrixXf;
using Eigen::VectorXf;
using namespace std;


MatrixXf F(128,64);
vector<double> Fvec(128*64);
vector<double> PHI0_1;
vector<double> PHI0_2;
vector<double> FL0_1;
vector<double> FL0_2;
const double pi = 3.141592653589793; //pi greco 
const double fc = 2000000; //2MHz
const complex<double> i (0,1);

//read station signals
int read_signal(ifstream& station_data, int num, vector<double> &i, vector<double> &q)
{
	if (station_data.is_open())
	{ 
          std::cout<<"File aperto \n";
	  string line, element;
	  double value;
	  stringstream ss_line;
	  int counter=0;
	  	while (counter<num)
	  	{		
		std::getline(station_data,line);
                ss_line << line;
		int k=0;
		          while (ss_line >> value)
			  {	  
		          if (k % 2 ==0)
			  { i.push_back(value);}
		          else 
			  {q.push_back(value);}
			  k++;
			  }	
		
		ss_line.clear();
		counter++;                
	        }
	}		
	return 0;
}

// read phi0 and fLO
int read_frequency(ifstream& frequency_data, vector<double> &PHI0, vector<double> &FLO)
{
	if (frequency_data.is_open())
	{ 
	cout << "\n File frequenza aperto \n";
	string line;
	double value;
	stringstream ss_line;
		while (std::getline(frequency_data,line))
		{
		ss_line << line;
		int k=0;
			while (ss_line >> value)
			{
			if (k % 2 ==0)
			{ PHI0.push_back(value);}
			else
			{ FLO.push_back(value);}
			k++;
		        }
		ss_line.clear();
		}
	}		
return 0;
}

//read matrix filtro polifase 
int read_polyphase_filter_matrix(ifstream& PF_data) 
{  
	if (PF_data.is_open())
	{
	cout <<"Matrice filtro polifase aperta \n";
	string line;
	double value;
	stringstream ss_line;
	for (int row=0;row<128;row++)
		{
		getline(PF_data,line);
		ss_line << line;
		for (int col=0;col<64;col++)
			{
                        ss_line >> value;
			Fvec[row*64+col]=value;
			}
		ss_line.clear();
		}
	}
return 0;
}

/*
int read_dynamics_file(ifstream& dynamics, vector<double> &dyn_a, vector<double> &dyn_b, vector<double> &dyn_c)
{
	if (dynamics.is_open())
	{
	cout<<"Dynamics file aperto" <<endl;
	string line;
	double value;
	stringstream ss_line;
		while (getline(dynamics, line);)
		{
		ss_line << line;
		for (int col=0; col<3; col++)
		{
		ss_line >> value;
		

}
*/

//create the complex signal from in phase and in quadrature samples 
int complex_signal(int num, vector<double> &i, vector<double> &q, vector< complex<double> > &complex_signal)
{
	for (int sample=0; sample<num; sample++)
	{
	   complex<double>  cs (i[sample],q[sample]);
	   complex_signal.push_back(cs*0.5);
         }
//cout << " verifica = " << i.size();
return 0;
}

//standard deviation (assume mean = 0)
int standard_deviation( vector< complex<double> >  &v, complex<double> &sigma)
{
double real_sos = 0;
double imag_sos = 0;
	for (int sample=0; sample< v.size(); sample++)
	{
	 
	 real_sos+= pow(real(v[sample]),2);
	 imag_sos+= pow(imag(v[sample]),2);
	}	
double real_sigma = sqrt(real_sos/(v.size()));
double imag_sigma = sqrt(imag_sos/(v.size()));
sigma = real_sigma + (i*imag_sigma);

return 0;
} 


//Determinant 3nt Determinant( MatrixXf A, double &Det )
int Determinant( MatrixXf A, double &Det )
{
double detA11= A(1,1)*A(2,2)-A(1,2)*A(2,1);
double detA12= A(1,0)*A(2,2)-A(1,2)*A(2,0);
double detA13= A(1,0)*A(2,1)-A(1,1)*A(2,0);
Det = A(0,0)*detA11 - A(0,1)*detA12 + A(0,2)*detA13;
cout << "det = " << Det <<"\n";
return 0;
}


//parabolic interpolation
int parabolic_fitting(vector<double> &cc, vector<double> &t, double &max_value, double &max_time)
{
int n=t.size();
MatrixXf A =  MatrixXf::Zero(3,3);
VectorXf B =  VectorXf::Zero(3);
A(0,0)=n;
        for (int j=0; j<n; j++)
        {
        A(0,1) = A(0,1) + t[j];
        A(0,2) = A(0,2) + pow(t[j],2);
        A(1,2) = A(1,2) + pow(t[j],3);
        A(2,2) = A(2,2) + pow(t[j],4);
        B(0) = B(0) + cc[j];
        B(1) = B(1)+ cc[j]*t[j];
        B(2) = B(2) + cc[j]*pow(t[j],2);
        }
A(1,0) = A(0,1);
A(1,1) = A(0,2);
A(2,0) = A(0,2);
A(2,1) = A(1,2);
MatrixXf A1(3,3);
MatrixXf A2(3,3);
MatrixXf A3(3,3);
A1 = A;
A2 = A;
A3 = A;
        for (int j=0; j<3; j++)
        {
        A1(j,0)= B(j);
        A2(j,1)= B(j);
        A3(j,2)= B(j);
        }
double dA, dA1, dA2, dA3;
Determinant(A, dA);
Determinant(A1, dA1);
Determinant(A2, dA2);
Determinant(A3, dA3);
double c = dA1/dA;
double b = dA2/dA;
double a = dA3/dA;
max_time = -b/(2*a);
max_value = a*pow((-b/(2*a)),2) + b*(-b/(2*a)) + c;
return 0;
}

/* Filto polifase (interpolazione)
int polyphase_filter( vector< complex<double> > &s_ing, double &delay, int &start, complex<double> &s_out)
{
	int intsamp = floor(delay*fc);
	double frac_delay = (delay*fc) - intsamp;
	if ( abs(frac_delay) >=  numeric_limits<double>::epsilon() )
	{
		int Row = round(frac_delay*128);
		if ( Row == 128)
		{
			s_out = s_ing[start+intsamp+1];
		}
		else
		{
			s_out = 0; 

		}	for (int sample=0; sample<64; sample++)
			{
				s_out += s_ing[start+intsamp-31+sample]*Fvec[Row*64+63-sample];
			}
		
		}
		else
		{	
		s_out = s_ing[start+intsamp];
		}
	return 0;
}
*/

// Filto polifase (interpolazione)
int polyphase_filter(double tau_clock, vector< complex<double> > &s_ing, vector<double> &delay, vector< complex<double> > &s_out)
{
	for (int ind=0; ind < fc; ind++)
	{
	double tau = delay[ind] + tau_clock;
	int intsamp = floor(tau*fc);
	double frac_delay = (tau*fc) - intsamp;
		if ( abs(frac_delay) >=  numeric_limits<double>::epsilon() )
		{	
		int Row = round(frac_delay*128);
		if ( Row == 128)
		{
			s_out.push_back(s_ing[ind+intsamp+1]);
		}
		else
		{
			complex<double> s_out_summ = 0; 

			for (int sample=0; sample<64; sample++)
			{
				s_out_summ += s_ing[ind+intsamp-31+sample]*Fvec[Row*64+63-sample];
			}
		s_out.push_back(s_out_summ);
		}
		}
		else
		{	
		s_out.push_back(s_ing[ind+intsamp]);
		}
	
	}
	return 0;
}



//fringe rotation
int fringe_rotation(double tau_clock, vector< complex<double> > &s, vector<double> &tspan, vector<double> &delay, vector< complex <double> > &s_rot)
{
int second;
double tau;
double phi0_1, phi0_2, fL0_1, fL0_2;
double phi_1, phi_2, delta_phi;
	for (int sample=0; sample < s.size(); sample++)
	{ 
	tau = delay[sample] + tau_clock;
	second = floor(tspan[sample] + tau);
	phi0_1 = PHI0_1[second];
	phi0_2 = PHI0_2[second];
	fL0_1 = FL0_1[second];
	fL0_2 = FL0_2[second];

        phi_2 = phi0_2 + (2*pi*fL0_2*( tspan[sample] + tau ));
	phi_1 = phi0_1 + (2*pi*fL0_1*tspan[sample]);
 	delta_phi = (phi_2 - phi_1);

        s_rot.push_back(s[sample]*exp(i*delta_phi)) ;
	}

return 0;
}


/* fringe rotation
int fringe_rotation(complex<double> &s, double &t, double &phi0_1, double &phi0_2, double &fLO_1, double &fLO_2, double &tau, complex<double> &s_rot)
{
double phi_2 = phi0_2 + (2*pi*fLO_2*(t+tau));
double phi_1 = phi0_1 + (2*pi*fLO_1*t);
double delta_phi = phi_2 - phi_1;
s_rot = s*exp(i*delta_phi);
return 0;
}
*/


//combination
int combination(vector< complex<double> > &s1, vector< complex<double> > &s2, double &w1, double &w2, vector< complex<double> > &combined_signal)
{	
	for (int sample=0; sample<s1.size(); sample++)
	{
	combined_signal.push_back((w1*s1[sample]) + (w2*s1[sample]));
	}
return 0;
}  

//cross correlation
int cross_correlation(int &ampcorr, vector< complex<double> > &s1, vector< complex<double> > &s2, complex<double> &sigma1, complex<double> &sigma2,  vector< complex<double> > &CC, vector<double> &nc)
{
vector<double> CCmodule;
double L = s2.size() - (2*ampcorr);

	for (int j=0; j <= 2*ampcorr; j++)
	{	
	complex<double> c = 0;
		for (int k=0; k<L; k++)
		{	
	 	c = c + (s1[ampcorr+k]*conj(s2[k+j]));
		}
	CC.push_back(c/(L*sigma1*conj(sigma2)));
        CCmodule.push_back(norm(CC[j]));
	nc.push_back(-ampcorr+j);
	}
return 0;
}		  


//autocorrelation function
int auto_correlation(vector< complex<double> > &s, double &ac)
{
ac = 0;
	for (int k=0; k< s.size(); k++)
	{
	ac+=  real(s[k]*conj(s[k]))/s.size() ;
	} 
return 0;
}

int main()
{
	
int sample;
int num=40000000; // numero tot di campioni (fc*secondi)
double w1=0.5;    
double w2=0.5;
int plus = 2000000; //buffer aggiuntuvo
int w_rate = 1; //weight update (in genere metto 60 sec) 

double ac1, ac2, ac_comb;
double N01, N1, N2, Ncomb;
double SNR1, SNR2, SNR3, SNR_comb;
double P1, P2, A1, A2, aux;

vector<double> I1, I2, Q1, Q2;
ifstream station_data_1 ("./data/station1_new40.txt");
ifstream station_data_2 ("./data/station2_new40.txt");
ifstream LOfrequency_1 ("./data/LOfrequency1_20.txt");
ifstream LOfrequency_2 ("./data/LOfrequency2_20.txt");
ifstream PF_data ("./data/Polyphase_Filter.txt");

// read data
read_polyphase_filter_matrix(PF_data);
std::cout << "Polyphase matrix read" << std::endl;
read_signal(station_data_1 ,num ,I1 ,Q1);
read_signal(station_data_2, num, I2, Q2);
read_frequency(LOfrequency_1,PHI0_1,FL0_1);
read_frequency(LOfrequency_2,PHI0_2,FL0_2);
int sec_tot=PHI0_1.size();

//complex signal 
vector< complex<double> > complex_signal_1;
vector< complex<double> > complex_signal_2;
complex_signal(num,I1,Q1,complex_signal_1);
complex_signal(num,I2,Q2,complex_signal_2);

// clock offset inizialize
double tau_clock = 0;

//tspan
vector<double> tspan;
for (sample=0; sample < num; sample++)
{
	tspan.push_back(sample/fc);
}


// iterazioni sui secondi 

	for (int iter=0; iter < sec_tot-1; iter++)
	{
	cout<<"\n iter =" <<iter <<endl;

	int start = iter*fc;
	int end = start + fc + plus; //buffer totale
		if (end > num - 7000 )
		{
		end = num - 7000 ;
		}		
	cout<<" start = " <<start <<" end = " <<end <<endl;

	// single second of signal num1 
	vector< complex<double> > s1_new;
		for (int sample=start; sample < start+fc; sample++)
		{
		s1_new.push_back(complex_signal_1[sample]);
		}
        cout<<" segnale 1 new creato " <<endl;

	// vecors + buffer for filtering 
	vector<double> delay;
	vector< complex <double> > s2;
		for (int sample=start; sample<end; sample++)
		{	
		s2.push_back(complex_signal_2[sample]);
		delay.push_back(0.003335640951982);
        	}
	cout<< "buffer segnal 2 creato di lunghezza " << s2.size()  <<endl;
	cout<<"vettore delay creato di lunghezza "  << delay.size() <<endl;
	
int t0 = clock();

	//filtro polifase
	vector< complex<double> > s2_out;
	polyphase_filter(0, s2, delay, s2_out);
	cout << "segnale filtrato" <<endl;

int t1=clock() ;
cout<<"\n Tempo filtro polifase = " <<(t1-t0)/double(CLOCKS_PER_SEC)*1000 <<"ms \n"; 

	//fringe rotation
	vector< complex<double> > s2_new;
	fringe_rotation(0, s2_out, tspan, delay, s2_new);
	cout << "fringe rotation fatta" <<endl;


int t2=clock();
cout<<"\n Tempo per fringe rotation = " <<(t2-t1)/double(CLOCKS_PER_SEC)*1000 <<"ms \n"; 
	
	/*	
	// filtro + fringe rotation	
	vector< complex<double> > s2_new;
		for (int sample=0; sample<fc; sample++)
		{
		double t=tspan[sample];
		double tau = delay[sample] + tau_clock[iter];
		complex<double> s_out;
		complex<double> s_rot;
		polyphase_filter(s2, tau, sample, s_out);
		fringe_rotation(s_out, t, phi0_1, phi0_2, fLO_1, fLO_2, tau, s_rot);
  		s2_new.push_back(s_rot);
		}
	*/

	//complex variance
	complex<double> sigma_1, sigma_2;
	standard_deviation(s1_new,sigma_1);
	standard_deviation(s2_new,sigma_2); 
	cout << " sigma1 = " <<sigma_1 <<", sigma 2 = " << sigma_2 <<"\n";

	// cross correalzion
	int ampcorr = 6;
	vector< complex<double> > CC;
	vector<double> CCnorm;
	vector<double> nc;
	cross_correlation(ampcorr, s1_new, s2_new, sigma_1, sigma_2, CC, nc);
	cout << " \n Correlation coefficient \n ";
		for (sample=0; sample < CC.size(); sample++)
		{ cout<< CC[sample] <<"\n"; } 
		for (sample=0; sample < nc.size(); sample++)
		{ CCnorm.push_back(sqrt(norm(CC[sample])));}
	cout << " \n correlation coefficient modulo \n";
		for (sample=0; sample < nc.size(); sample ++)
		{ cout<< CCnorm[sample] <<"\n"; }

	//parabilic fitting del coefficiente di correlazione
	double CC_max=  *max_element(CCnorm.begin(), CCnorm.end());
	int ind_max = max_element(CCnorm.begin(), CCnorm.end()) - CCnorm.begin();
	cout<< " massimo valore e indice " << CC_max <<"," <<ind_max <<"\n";
	vector<double> cc_points;
	vector<double> time_points;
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
	double max_value;
	double max_time; 
	parabolic_fitting(cc_points, time_points, max_value, max_time);
	double conv = pow((1/fc),pow(10,9)); //ns
	cout << " max cc = " <<max_value << " max time = " << max_time*250 <<"ns" <<"\n"; 

	// clock offset update
	tau_clock += max_time;
	cout<<" clock offset = " <<tau_clock <<" sec " <<endl;

int t3 = clock();
cout<<"Tempo per correlazione = " <<(t3-t2)/double(CLOCKS_PER_SEC)*1000 <<" ms \n";

	//combination
	vector< complex<double> > combined_signal;
	combination(s1_new, s2_new, w1, w2, combined_signal);

int t4 = clock();
cout<<"tempo per combinare il segnale = " <<(t4-t3)/double(CLOCKS_PER_SEC)*1000 <<" ms \n";

	//weight update 
	if (iter % w_rate == 0)
	{
		//auto correlation coefficients
		auto_correlation(s1_new, ac1);
		auto_correlation(s2_new, ac2);
		auto_correlation(combined_signal, ac_comb);
		cout<<"\n ac1 = " <<ac1 <<" ac2 = " <<ac2  <<" ac_comb = " <<ac_comb <<endl;
		//calcolo dei pesi
		N01= pow(10, -30.11298/10);
		N1=N01*fc;
		cout<<"N1 = " <<N1 <<endl;
		P1 = ac1- N1;
		A1=sqrt(P1);
		cout<<"A1 = " <<A1 <<endl;
		SNR1=P1/N1;
		cout<<"SNR1 = " <<SNR1 <<endl;
		aux=SNR1/(1+SNR1);
		SNR2 = (pow(max_value,2))/(aux-(pow(max_value,2)));
		cout<<"SNR2 = " <<SNR2 <<endl;
		N2=ac2/(1+SNR2);
		P2=SNR2*N2;
		A2=sqrt(P2);
		cout<<"A2 = " <<A2 <<endl;
		Ncomb = (pow(w1,2))*N1 + (pow(w2,2))*N2;
		//weigths
		w1=A1/norm(sigma_1);
		w2=A2/norm(sigma_2);
        	cout <<"w1 = " <<w1 <<" w2 = " <<w2 <<endl; 

	int t5 = clock();
	cout<<"\n tempo per calcolo dei pesi = " <<(t5-t4)/double(CLOCKS_PER_SEC)*1000 <<"ms" <<endl;
	}

	}

station_data_1.close();
station_data_2.close();
LOfrequency_1.close();
LOfrequency_2.close();
PF_data.close();

return 0;

}
