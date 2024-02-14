#include "correlator_utils.h"

#ifndef closestPow2_H
#define closestPow2_H
int closestPow2(int N_in, long int &N_out)
{	
	double n = round(log10(double(N_in))/log10(2.0));
	
	N_out = (long int)(pow(2.0,n));

	if (N_out < N_in)
	{
		n++;
		N_out = (long int)(pow(2.0,n));
	}
	
	return 0;
}
#endif //closestPow2_H