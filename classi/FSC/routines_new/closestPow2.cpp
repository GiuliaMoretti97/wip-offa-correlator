#include "correlator_utils.h"

int closestPow2(int N_in, int &N_out)
{	
	double n = round(log10(double(N_in))/log10(2.0));
	
	N_out = int(pow(2.0,n));

	if (N_out < N_in)
	{
		n++;
		N_out = int(pow(2.0,n));
	}
	
	return 0;
}
