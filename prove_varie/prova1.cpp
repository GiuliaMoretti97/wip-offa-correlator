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

#include "utils.h"

using Eigen::MatrixXf;
using Eigen::VectorXf;
using namespace std;

//create the complex signal from in phase and in quadrature samples 
int complex_signal(int num, vector<double> &i, vector<double> &q, vector< complex<double> > &complex_signal)
{
	for (int sample=0; sample<num; sample++)
	{
	   complex<double>  cs (i[sample],q[sample]);
	   complex_signal.push_back(cs*0.5);
         }
return 0;
}

//standard deviation (assume mean = 0)
int standard_deviation( vector<double> v, double &sigma)
{
double sos=0;
	for (int sample=0; sample< v.size(); sample++)
	{
	 sos= sos + pow((v[sample]),2);
	}	
sigma = sqrt(sos/v.size())/2;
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
int parabolic_fitting(vector<double> cc, vector<double> t, double * max_value, double * max_time)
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
*max_time = -b/(2*a);
*max_value = a*pow((-b/(2*a)),2) + b*(-b/(2*a)) + c;
return 0;
}

// Filto polifase (interpolazione)
int polyphase_filter( vector< complex<double> > s_ing, MatrixXf F, double delay, int start, complex<double> * s_out)
{
const double fc = 2000000;
int intsamp = floor(delay*fc);
double frac_delay = (delay*fc) - intsamp;
	if ( abs(frac_delay) <= numeric_limits<double>::epsilon() )
	{
	*s_out = s_ing[start+intsamp];
	}
		else
		{
		int Row = round(frac_delay*128);
		cout <<"row = " <<Row;
			if ( Row == 128)
			{
			*s_out = s_ing[start+intsamp+1];
			}
				else
				{
				vector<double> fp_vect;
				for (int Col=0; Col<64; Col++)
				{
				fp_vect.push_back(F(Row,Col));
				}
				complex<double> summ = 0;

					for (int sample=0; sample<64; sample++)
					{
					*s_out = summ + s_ing[start+intsamp-31+sample]*fp_vect[63-sample];
					summ = *s_out;
					}
				}	
		}
return 0;
}

//fringe rotation
int fringe_rotation(vector< complex<double> > complex_signal, vector<double> tspan, double phi0_1, double phi0_2, double fLO_1, double fLO_2, vector<double> delay, vector< complex <double> > &complex_signal_rotated)
{
const double pi = 3.141592653589793; //pi greco 
const complex<double> i (0,1);
vector<double> delta_phi;
	for (int sample=0; sample < tspan.size(); sample++)
	{ 
        double phi_2 = phi0_2 + (2*pi*fLO_2*(tspan[sample]+delay[sample]));
	double phi_1 = phi0_1 + (2*pi*fLO_1*tspan[sample]);
 	delta_phi.push_back( phi_2 - phi_1);
	complex_signal_rotated.push_back(complex_signal[sample]*exp(i*delta_phi[sample]));
	}
return 0;

}

//combination
int combination(int num, vector< complex<double> > s1, vector< complex<double> > s2, double w1, double w2, vector< complex<double> > &combined_signal)
{	
	for (int sample=0; sample<num; sample++)
	{
	complex<double> sum1=w1*s1[sample];
	complex<double> sum2=w2*s2[sample];
	combined_signal.push_back(sum1+sum2);
	}
return 0;
}  

//cross correlation
int cross_correlation(int ampcorr, vector< complex<double> > s1, vector< complex<double> > s2, complex<double> sigma1, complex<double> sigma2,  vector< complex<double> > &CC, vector<double> &nc)
{
vector<double> CCmodule;
double L = s1.size() - (2*ampcorr) +1;
	for (int j=0; j <= 2*ampcorr; j++)
	{	
	complex<double> c=0;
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


int main()
{
int sample;
int num=2000000;
vector<double> I1, I2, Q1, Q2;
vector<double> PHI0_1,PHI0_2;
vector<double> FLO_1,FLO_2;
MatrixXf F(128,64);
ifstream station_data_1 ("station1.txt");
ifstream station_data_2 ("station2.txt");
ifstream LOfrequency_1 ("LOfrequency1.txt");
ifstream LOfrequency_2 ("LOfrequency2.txt");
ifstream PF_data ("Polyphase_Filter.txt");

// read data
read_polyphase_filter_matrix(PF_data, F);
read_signal(station_data_1 ,num ,I1 ,Q1);
read_signal(station_data_2, num, I2, Q2);
read_frequency(LOfrequency_1,PHI0_1,FLO_1);
read_frequency(LOfrequency_2,PHI0_2,FLO_2);
int sec=PHI0_1.size();

//complex signal 
vector< complex<double> > complex_signal_1;
vector< complex<double> > complex_signal_2;
complex_signal(num,I1,Q1,complex_signal_1);
complex_signal(num,I2,Q2,complex_signal_2);

cout<< "\n Complex signal 1 \n";
	for (sample=0; sample<10; sample++)
	{ cout << complex_signal_1[sample] <<"\n"; }
cout <<"\n Complex signal 2 \n";
	for (sample=0; sample<10; sample++)
	{ cout << complex_signal_2[sample] <<"\n";}
cout << "Lunghezza vettore = " << complex_signal_2.size() <<"\n";

//complex variance
double sigma1_i, sigma2_i, sigma1_q, sigma2_q;
standard_deviation(I1,sigma1_i);
standard_deviation(I2,sigma2_i);
standard_deviation(Q1,sigma1_q);
standard_deviation(Q2,sigma2_q);
complex<double> sigma_1 (sigma1_i,sigma1_q);
complex<double> sigma_2 (sigma2_i,sigma2_q); 
cout << " sigma1 = " <<sigma_1 <<", sigma 2 = " << sigma_2 <<"\n";



const double fc = 2*pow(10,6); // 2 MHz sampling frequency
int iter=0; //corrisponde al secondo (da aggiustare)

double phi0_1=PHI0_1[iter];
double phi0_2=PHI0_2[iter];
double fLO_1=FLO_1[iter]; //8.4 GHz
double fLO_2=FLO_2[iter]; 
vector<double> tspan;
vector<double> delay;
vector< complex<double> > s1_new;

//selezione buffer di dati
int end=100; 
	for (sample=0; sample<end; sample++)
	{
	tspan.push_back(sample/fc);
	delay.push_back(0.0033);
	s1_new.push_back(complex_signal_1[sample]);
	}
//interpoazione con filtro polifase
vector< complex<double> > s2_int;
	for (int start=0; start<end; start++)
	{
	double tau = delay[start];
	complex<double> s_out;
	polyphase_filter(complex_signal_2, F, tau, start, &s_out);
  	s2_int.push_back(s_out);
	}
cout<<"\n alcuni componenti del segnale interpolato con FP \n";
	for (sample=0; sample<end; sample++)
	{ cout << s2_int[sample] <<"\n";}
//fringe rotation
vector< complex<double> > s2_rot;
fringe_rotation(s2_int,tspan,phi0_1, phi0_2, fLO_1, fLO_2, delay, s2_rot);

cout << " \n Complex Signal Rotated = \n ";
	for (sample=0; sample<10; sample++)
	{
	cout << s2_rot[sample] <<"\n";
	}

// cross correalzion
int ampcorr = 6;
vector< complex<double> > CC;
vector<double> CCnorm;
vector<double> nc;
cross_correlation(ampcorr, s1_new, s2_rot, sigma_1, sigma_2, CC, nc);
cout << " \n Correlation coefficient \n ";
	for (sample=0; sample < CC.size(); sample++)
	{ cout<< CC[sample] <<"\n"; } 
	for (sample=0; sample < nc.size(); sample++)
	{ CCnorm.push_back(sqrt(norm(CC[sample])));}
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
// parabolic fitting
double max_value;
double max_time;
double dt = 500; //sampling time in ns 
parabolic_fitting(cc_points, time_points, &max_value, &max_time);
cout << " max cc = " <<max_value << " max time = " << max_time*dt <<"ns" <<"\n"; 

//combination
double w1=0.5;
double w2=0.5;
vector< complex<double> > combined_signal;
combination(num,s1_new, s2_rot, w1, w2, combined_signal);

cout << " \n Combined signal = \n ";
	for (sample=0; sample<10; sample++)
	{
	cout << combined_signal[sample] <<"\n";
	}

station_data_1.close();
station_data_2.close();
return 0;

}
