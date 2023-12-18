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
const double pi = 3.141592653589793; //pi greco 
const double fc = 40000000; //4MHz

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
int standard_deviation( vector<double> &v, double &sigma)
{
	double sos=0;
	for (int sample=0; sample< v.size(); sample++)
	{
	 sos+= pow((v[sample]),2);
	}	
	sigma = sqrt(sos/(v.size()))/2;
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

// Filto polifase (interpolazione)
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

//fringe rotation
int fringe_rotation(vector< complex<double> > &s, vector<double> &tspan, double &phi0_1, double &phi0_2, double &fLO_1, double &fLO_2, vector<double> &delay, vector< complex <double> > &complex_signal_rotated)
{ 
const complex<double> i (0,1);
vector<double> delta_phi;
	for (int sample=0; sample < s.size(); sample++)
	{ 
        double phi_2 = phi0_2 + (2*pi*fLO_2*(tspan[sample]+delay[sample]));
	double phi_1 = phi0_1 + (2*pi*fLO_1*tspan[sample]);
 	delta_phi.push_back( phi_2 - phi_1);
	complex_signal_rotated.push_back( s[sample]*exp(i*delta_phi[sample]));
	}
return 0;
}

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
int num=40000000; //fc
int iter=0; //secondo
vector<double> I1, I2, Q1, Q2;
vector<double> PHI0_1,PHI0_2;
vector<double> FLO_1,FLO_2;
ifstream station_data_1 ("station1_new40.txt");
ifstream station_data_2 ("station2_new40.txt");
ifstream LOfrequency_1 ("LOfrequency1.txt");
ifstream LOfrequency_2 ("LOfrequency2.txt");
ifstream PF_data ("Polyphase_Filter.txt");

// read data
read_polyphase_filter_matrix(PF_data);
std::cout << "Polyphase matrix read" << std::endl;
read_signal(station_data_1 ,num ,I1 ,Q1);
read_signal(station_data_2, num, I2, Q2);
read_frequency(LOfrequency_1,PHI0_1,FLO_1);
read_frequency(LOfrequency_2,PHI0_2,FLO_2);
int sec=PHI0_1.size();

double phi0_1=PHI0_1[iter];
double phi0_2=PHI0_2[iter];
double fLO_1=FLO_1[iter]; //8.4 GHz
double fLO_2=FLO_2[iter];
vector<double> dynamics;
dynamics.push_back(0.0);
dynamics.push_back(0.0);
dynamics.push_back(0.003335640951982); 
vector<double> tspan;
vector<double> delay;
vector<double> intsamp;

/*/print data 
std::cout <<"In phase station 1: \n";
	for (sample=0; sample<10; sample++)
	{ std::cout<< I1[sample] <<",";}
std::cout <<" \n In Quadrature station 1 \n";
	for (sample=0; sample<10; sample++)
	{ std::cout << Q1[sample]  <<",";}
std::cout <<" \n In Phase station 2: \n";
	for (sample=0; sample<10; sample++)
	{ std::cout  <<I2[sample] <<",";}
std::cout <<" \n In Quadrature station 2: \n";	
	for (sample=0; sample<10; sample++)
	{ std::cout <<Q2[sample] <<",";}
*/

//complex signal 
vector< complex<double> > complex_signal_1;
vector< complex<double> > complex_signal_2;
complex_signal(num,I1,Q1,complex_signal_1);
complex_signal(num,I2,Q2,complex_signal_2);

cout<<"\n vettore del Segnale complesso creato \n" <<endl; 
/*
cout<< "\n Complex signal 1 \n";
	for (sample=0; sample<10; sample++)
	{ cout << complex_signal_1[sample] <<"\n"; }
cout <<"\n Complex signal 2 \n";
	for (sample=0; sample<10; sample++)
	{ cout << complex_signal_2[sample] <<"\n";}
cout << "Lunghezza vettore = " << complex_signal_2.size() <<"\n";
*/


int t0=clock(); //tempo zero

//complex variance
double sigma1_i, sigma2_i, sigma1_q, sigma2_q;
standard_deviation(I1,sigma1_i);
standard_deviation(I2,sigma2_i);
standard_deviation(Q1,sigma1_q);
standard_deviation(Q2,sigma2_q);
complex<double> sigma_1 (sigma1_i,sigma1_q);
complex<double> sigma_2 (sigma2_i,sigma2_q); 
cout << " sigma1 = " <<sigma_1 <<", sigma 2 = " << sigma_2 <<"\n";
//time and delay 

 	 for (sample=0; sample<num; sample++)
	{ 
	  tspan.push_back(sample/fc);
          delay.push_back(dynamics[0]*pow(tspan[sample],2) + dynamics[1]*tspan[sample] + dynamics[2]); //delay parabolicoi
	  intsamp.push_back(floor(delay[sample]*fc));	
	}

cout <<"\n time and delay vector calcolati \n"; 

//FILTRO POLIFASE
int end= fc- (*max_element(intsamp.begin(),intsamp.end())) -32 ;
//int end=1993297;
cout<<"end = " <<end;
vector< complex<double> > s2_int;
vector< complex<double> > s1_new;
	for (int start=0; start<end; start++)
	{
	s1_new.push_back(complex_signal_1[start]);
	//s2_int.push_back(complex_signal_2[start]);
        }
	
	for (int start=0; start<end; start++)
	{
	double tau = delay[start];
	complex<double> s_out;
	polyphase_filter(complex_signal_2, tau, start, s_out);
  	s2_int.push_back(s_out);
	}


int t1=clock() ;
cout<<"\n Tempo filtro polifase = " <<(t1-t0)/double(CLOCKS_PER_SEC)*1000 <<"ms \n"; 
/*
cout<<"\n alcuni componenti del segnale interpolato con FP \n";
	for (sample=0; sample<10; sample++)
	{ cout << s2_int[sample] <<"\n";}
*/
vector< complex<double> > s2_new;
fringe_rotation(s2_int,tspan,phi0_1, phi0_2, fLO_1, fLO_2, delay, s2_new);

int t2=clock();
cout<<"\n Tempo per fringe rotation = " <<(t2-t1)/double(CLOCKS_PER_SEC)*1000 <<"ms \n"; 

/*
cout << " \n Complex Signal Rotated = \n ";
	for (sample=0; sample<10; sample++)
	{
	cout << s2_new[sample] <<"\n";
	}
*/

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

int t3 = clock();
cout<<"Tempo per correlazione = " <<(t3-t2)/double(CLOCKS_PER_SEC)*1000 <<" ms \n";


//combination
double w1=0.5;
double w2=0.5;
vector< complex<double> > combined_signal;
combination(s1_new, s2_new, w1, w2, combined_signal);

/*
cout << " \n Combined signal = \n ";
	for (sample=0; sample<10; sample++)
	{
	cout << combined_signal[sample] <<"\n";
	}
*/
cout<<"\n Segnale combinato \n";
int t4 = clock();
cout<<"tempo per combinare il segnale = " <<(t4-t3)/double(CLOCKS_PER_SEC)*1000 <<" ms \n";

//auto correlation coefficients
double ac1, ac2, ac_comb;
auto_correlation(s1_new, ac1);
auto_correlation(s2_new, ac2);
auto_correlation(combined_signal, ac_comb);
cout<<"\n ac1 = " <<ac1 <<" ac2 = " <<ac2  <<" ac_comb = " <<ac_comb <<endl;
	//calcolo dei pesi
	double N01= pow(10, -30.11298/10);
	double N1=N01*fc;
	cout<<"N1 = " <<N1 <<endl;
	double SNR1,SNR2,SNR_comb;
	double P1 = ac1- N1;
	double A1=sqrt(P1);
	cout<<"A1 = " <<A1 <<endl;
	SNR1=P1/N1;
	cout<<"SNR1 = " <<SNR1 <<endl;
	double aux=SNR1/(1+SNR1);
	SNR2 = (pow(max_value,2))/(aux-(pow(max_value,2)));
	cout<<"SNR2 = " <<SNR2 <<endl;
	double N2=ac2/(1+SNR2);
	double P2=SNR2*N2;
	double A2=sqrt(P2);
	cout<<"A2 = " <<A2 <<endl;
	double Ncomb = (pow(w1,2))*N1 + (pow(w2,2))*N2;
	//weigths
	w1=A1/norm(sigma_1);
	w2=A2/norm(sigma_2);

cout <<"w1 = " <<w1 <<" w2 = " <<w2 <<endl; 

int t5 = clock();
cout<<"\n tempo per calcolo dei pesi = " <<(t5-t4)/double(CLOCKS_PER_SEC)*1000 <<"ms" <<endl;

station_data_1.close();
station_data_2.close();
LOfrequency_1.close();
LOfrequency_2.close();
PF_data.close();

return 0;

}
