#include "correlator_utils.h"
#ifndef FFT_H
#define FFT_H
// fft Function
// recursive algorithm 
// INPUT
// 	vector< complex<float> > v : vector of complex 
// 	int N : number of samples 
// OUTPUT 
// 	vector< complex<float> > &v_out : FFT of v

// --------------------------------------------------------------------------------------

int fft(int I, vector< complex<float> > v, long int N, vector< complex<float> > &v_out)
{
	
	fft_rec(I, v, N);
	
	v_out.resize(v.size());
	for (int ind=0; ind<v.size(); ind++)
	{	

		v_out[ind] = v[ind];
	}

	return 0;
}


// fft recursive algorithm
// It transforms v into its FFT with  N number of sample
//-------------------------------------------------------------------------------------
int fft_rec(int I, vector< complex<float> > &v, long int N)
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

		fft_rec(I, v_even, N/2);
		fft_rec(I, v_odd, N/2);

		for (int k=0; k<N/2; k++)
		{
			complex<float> W = (exp (complex<float> (-double(I)*2.0*pi*img*double(k)/double(N))))*v_odd[k] ;
			
			v[k] = v_even[k] + W;
		       	v[k + N/2] = v_even[k] - W;
		}

		return 0;
	}

}

#endif //FFT_H