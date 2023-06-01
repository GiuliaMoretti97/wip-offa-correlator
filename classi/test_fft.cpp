#include<algorithm> 
#include "read_utils.h"
#include "correlator_utils.h"
#include "TransferClasses.h"

int ampcorr = 0;

int main()
{	
		
	FILE * out_1;	
	FILE * out_2;
	FILE * out_3;
	FILE * out_4;
	
	out_1 = fopen("./fft_1.txt", "w");
	out_2 = fopen("./fft_2.txt", "w");
	out_3 = fopen("./ifft_1.txt", "w");
	out_4 = fopen("./ifft_2.txt", "w");
	
	string path_s1 = "/home/giulia/TESTCORRWEIGHT/station_1";
	string path_s2 = "/home/giulia/TESTCORRWEIGHT/station_2";
		
	ifstream s1_file (path_s1);
       	ifstream s2_file (path_s2);

	int Fs = 8000000;
	int nsamples = Fs;
	int N;
	closestPow2(nsamples, N);
	
	// read s1 and s2
	vector<double> i1;
	vector<double> q1;
	read_signal(s1_file, nsamples, i1, q1);
	vector<double> i2;
	vector<double> q2;
	read_signal(s2_file, nsamples, i2, q2);
	
	// create
	vector< complex<float> > s1;
	vector< complex<float> > s2;
	s1.resize(N);
	s2.resize(N);

	for (int samp=0; samp<nsamples; samp++)
	{
		s1[samp] = complex<float> (float(i1[samp])/2.0, float(q1[samp])/2.0);
		s2[samp] = complex<float> (float(i2[samp])/2.0, float(q2[samp])/2.0);

	}
		
	
	vector< complex<float> > fft_1;	
	vector< complex<float> > fft_2;	
	
	// -------------------- FFT of v --------------------
	fft(1, s1, N, fft_1);		//direct fft
	fft(1, s2, N, fft_2);		//direct fft
	
	cout << fft_1.size() <<","  << fft_2.size() <<endl;

	for (int ind=0; ind<N; ind++)
	{
		
		fprintf(out_1, "%-3.4f\t%3.4f \n", real(fft_1[ind]), imag(fft_1[ind]));
		fprintf(out_2, "%-3.4f\t%3.4f \n", real(fft_2[ind]), imag(fft_2[ind]));

		fft_1[ind] = fft_1[ind]/( complex<float> ( sqrt(float(N)),0) ); 		//CHECK NORMALIZATION
		fft_2[ind] = fft_2[ind]/( complex<float> ( sqrt(float(N)),0) ); 		//CHECK NORMALIZATION
	}
	

	vector< complex<float> > s1_back;
	vector< complex<float> > s2_back;
	fft(-1, fft_1, N, s1_back);
	fft(-1, fft_2, N, s2_back);
	for (int ind=0; ind<N; ind++)
	{

		s1_back[ind] = s1_back[ind]/( complex<float> ( sqrt(float(N)),0) );
		s2_back[ind] = s2_back[ind]/( complex<float> ( sqrt(float(N)),0) );
		fprintf(out_3, "%-3.4f\t%3.4f \n", real(s1_back[ind]), imag(s1_back[ind]));
		fprintf(out_4, "%-3.4f\t%3.4f \n", real(s2_back[ind]), imag(s2_back[ind]));

	}

	return 0;
}

