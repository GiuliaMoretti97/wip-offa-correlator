#include <vector>
#include <cmath>
#include <iostream>
#include <complex>
#include <fstream>
using namespace std;

const complex<double> img (0,1);
const double pi = 3.141592653589793;

// fft(vector<float> &v, int start, int end,  int N, vector<float> &v_out)
//INPUT:
//	vector<float> v
//	int start (intial index of v to transform)
//	int end (final index of v to transform + 1)
//	N = 2^n = end + start
//
//OUTPUT:
//	vector<float> &v_out (FFT of v, length = end-start=N)
//


int fft_rec(vector< complex<float> > &v, int N)
{
	if (N<=1)
	{
		return 0;
	}
	else
	{
		

		vector< complex<float> > v_even;
		vector< complex<float> > v_odd;
		v_even.resize(N/2);
		v_odd.resize(N/2);

		for (int k=0; k<N/2; k++)
		{
			v_even[k] = v[2*k];
		       	v_odd[k] = v[2*k +1];	
		}

		fft_rec(v_even, N/2);
		fft_rec(v_odd, N/2);

		for (int k=0; k<N/2; k++)
		{
			complex<float> W = (exp (complex<float> (-2.0*pi*img*double(k)/double(N))))*v_odd[k] ;
			//cout << "W =  " <<W <<" , " <<"v_odd = " << v_odd[k] <<",  ";
			//cout <<"exp = " << (exp (complex<float> (-2.0*pi*img*double(k)/double(N)))) <<endl;
			v[k] = v_even[k] + W;
		       	v[k + N/2] = v_even[k] - W;  	
		}

		return 0;
	}

	//return 0;
}

int fft(vector< complex<float> > v, int start, int end,  int N, vector< complex<float> > &v_out)
{
	
	/*
	vector< complex<float> > v_appo;
	v_appo.resize(N);
	for (int ind=0; ind<N; ind++)
	{
		v_appo[ind] = v[ind];
		//cout <<"v normale ind = " << v[ind] <<endl;
		//cout <<"v_appo ind = " <<v_appo[ind] <<endl;
	}
	*/

	//fft_rec(v_appo, N);
	fft_rec(v, N);
	v_out = v;

	return 0;
}

int closestPow2(int N_in, int &N_out)
{	
	double n = round(log10(double(N_in))/log10(2.0));
	
	cout<<"... n " << n <<endl;
	N_out = int(pow(2.0,n));
	cout<< "... N_out " <<N_out <<endl;

	if (N_out < N_in)
	{
 		n++ ; 	//cosi lo prendo maggiore 
			//nel nostro caso forse seve minore?
		N_out = int(pow(2.0,n));
	}
	return 0;
}
//main prova
//
int main()
{
	
	//read signals files
	vector< complex<float> > v;
	int length = 10;
	int start = 0;
	// ho un vettore di 10 elementi 
	for (int ind = 0; ind<length; ind++)
	{
		v.push_back( complex<float> ( float(ind), float(5*ind)));
	}
	int N;
	closestPow2(length, N);
	cout<<"... N prima FFT ..." << N <<endl;
	
	// estendo il vettore in modo che abbia N elementi 
	v.resize(N);
	
	for (int ind=0; ind<N; ind++)
	{
		//cout << v[ind] <<endl;
	}	

	printf("FFT iniziata \n");
	vector< complex<float> > V; //FFT of V
	
	fft(v, 0, N, N, V);
		
	printf("N dopo fft = %d ", N);	
	printf("FFT finita, V.size() = %ld \n", V.size());
	
	ofstream out_fft ("./out_fft.txt");
	out_fft.precision(6);
	for (int ind=0; ind<V.size(); ind++)
	{
		out_fft <<v[ind] <<"          " <<V[ind] <<"\n";
	}
	
	return 0;
}
