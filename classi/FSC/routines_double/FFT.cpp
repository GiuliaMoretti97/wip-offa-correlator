#include "correlator_utils.h"

//const complex<double> img (0,1);
//const double pi = 3.141592653589793;

// fft Function
// recursive algorithm 
// INPUT
// 	vector< complex<float> > v : vector of complex 
// 	int N : number of samples 
// OUTPUT 
// 	vector< complex<float> > &v_out : FFT of v

// --------------------------------------------------------------------------------------

int fft(vector< complex<float> > v, int N, vector< complex<float> > &v_out)
{
	
	fft_rec(v, N);
	
	v_out.resize(v.size());
	for (int ind=0; ind<v.size(); ind++)
	{	

		v_out[ind] = v[ind];
	}

	return 0;
}


// fft recursive algorithm
// It transforms v into its FFT with  N number of samples

//-------------------------------------------------------------------------------------
int fft_rec(vector< complex<float> > &v, int N)
{
	if (N<=1)
	{
		//done
		return 0;
	}
	else
	{
		
		//split again
		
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
			
			v[k] = v_even[k] + W;
		       	v[k + N/2] = v_even[k] - W;
		}

		return 0;
	}

}
