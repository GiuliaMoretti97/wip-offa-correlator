#include <iostream>
#include <cmath>
#include <fstream>
#include <string>
#include <cstring>
#include <sstream>
#include <vector>
#include <complex>

using namespace std;

int read_signal(ifstream& station_data, int num, vector<double> &i, vector<double> &q)
{
	if (station_data.is_open())
	{ 
          std::cout<<"File aperto \n";
	  string line, element;
	  double value;
	  stringstream ss_line;
	  int counter=0;
		while (std::getline(station_data,line))
		{          
                       ss_line << line;
		       int k=0;
		       while (ss_line >> value)
			{	
		          //cout << value;  
		          if (k % 2 ==0)
			  { i.push_back(value);}
		          else 
			  {q.push_back(value);}
			  k++;
			}
                //cout << i[counter] <<"\n";
		//cout << q[counter] <<"\n";	
		counter++;
		ss_line.clear();
	         }
               /* cout << "in phase \n";
                for (counter=0;counter<num; counter++)
	            cout  << i[counter] <<"\n";
	        cout << "in quadrature \n";
                for (counter=0;counter<num; counter++)
	            cout << q[counter] <<"\n";*/
	  }	
	return 0;
}

//create the complex signal from in phase and in quadrature samples 
int complex_signal(int num, vector<double> &i, vector<double> &q, vector< complex<double> > &complex_signal)
{
	for (int sample=0; sample<num; sample++)
	{
	   complex<double>  cs (i[sample],q[sample]);
	   complex_signal.push_back(cs);
         }
return 0;
}

//fringe rotation
int fringe_rotation(vector< complex<double> > complex_signal, vector<double> tspan, double phi0_1, double phi0_2, double fLO_1, double fLO_2, vector<double> delay, vector< complex <double> > &complex_signal_rotated)
{
const double pi = 3.141592653589793; //pi greco 
const complex<double> i (0,1);
vector<double> delta_phi;
//cout << " \n Prova tspan \n";
//for (int sample=0; sample<tspan.size(); sample++)
//{ cout << tspan[sample] <<","; }
	for (int sample=0; sample < tspan.size(); sample++)
	{ 
        double phi_2 = phi0_2 + (2*pi*fLO_2*(tspan[sample]+delay[sample]));
	double phi_1 = phi0_1 + (2*pi*fLO_1*tspan[sample]);
 	delta_phi.push_back( phi_2 - phi_1);
	complex_signal_rotated.push_back(complex_signal[sample]*exp(i*delta_phi[sample]));
	}
//cout << " \n Delta Phi \n = ";
//for (int sample=0; sample<tspan.size(); sample ++)
//{  cout << delta_phi[sample] << " , " ; }
return 0;
}

//combination
int combination(int num, vector< complex<double> > complex_signal_1, vector< complex<double> > complex_signal_2_rotated, double w1, double w2, vector< complex<double> > &combined_signal)
{	
	for (int sample=0; sample<num; sample++)
	{
	complex<double> s1=w1*complex_signal_1[sample];
	complex<double> s2=w2*complex_signal_2_rotated[sample];
	combined_signal.push_back(s1+s2);
	}
return 0;
}  

int main()
{
int num=20; 
vector<double> I1;
vector<double> I2;
vector<double> Q1;
vector<double> Q2;
// read data
ifstream station_data_1 ("station1.txt");
ifstream station_data_2 ("station2.txt");
read_signal(station_data_1 ,num ,I1 ,Q1);
read_signal(station_data_2, num, I2, Q2);
int sample;
std::cout <<"In phase station 1: \n";
	for (sample=0; sample<num; sample++)
	{ std::cout<< I1[sample] <<",";}
std::cout <<" \n In Quadrature station 1 \n";
	for (sample=0; sample<num; sample++)
	{ std::cout << Q1[sample]  <<",";}
std::cout <<" \n In Phase station 2: \n";
	for (sample=0; sample<num; sample++)
	{ std::cout  <<I2[sample] <<",";}
std::cout <<" \n In Quadrature station 2: \n";	
	for (sample=0; sample<num; sample++)
	{ std::cout <<Q2[sample] <<",";}

//complex signal 
vector< complex<double> > complex_signal_1;
vector< complex<double> > complex_signal_2;
complex_signal(num,I1,Q1,complex_signal_1);
complex_signal(num,I2,Q2,complex_signal_2);
cout<< "\n Complex signal 1 \n";
	for (sample=0; sample<num; sample++)
	{ cout << complex_signal_1[sample] <<"\n"; }
cout <<"\n Complex signal 2 \n";
	for (sample=0; sample<num; sample++)
	{ cout << complex_signal_2[sample] <<"\n";}
cout << "Lunghezza vettore = " << complex_signal_2.size() <<"\n";

//fringe rotation
const double fc = 2*pow(10,6); // 2 MHz sampling frequency
double phi0_1=0;
double phi0_2=0;
double fLO_1=8.4*pow(10,9); //8.4 GHz
double fLO_2=8.4*pow(10,9);
vector<double> tspan;
vector<double> delay;
vector< complex<double> > complex_signal_rotated;
 	 for (sample=0; sample<num; sample++)
	{ 
	  tspan.push_back(sample/fc);
          delay.push_back(0.033);
	}
	cout <<" vettore tempi = \n ";
	for (sample=0; sample<num; sample++)
	cout << tspan[sample] <<",";

fringe_rotation(complex_signal_2,tspan,phi0_1,phi0_2,fLO_1,fLO_2,delay,complex_signal_rotated);
cout << " \n Complex Signal Rotated = \n ";
	for (sample=0; sample<num; sample++)
	{
	cout << complex_signal_rotated[sample] <<"\n";
	} 

//combination
double w1=0.5;
double w2=0.5;
vector< complex<double> > combined_signal;
combination(num, complex_signal_1, complex_signal_rotated, w1, w2, combined_signal);
cout << " \n Combined signal = \n ";
	for (sample=0; sample<num; sample++)
	{
	cout << combined_signal[sample] <<"\n";
	}
station_data_1.close();
station_data_2.close();
return 0;

}
