#include "routines.h"
//standard deviation
int standard_deviation(int span, float * v, float &sigma)
{	
	//assume mean=0

	float sum = 0;
	for (int i=0; i<span; i++)
	{
		sum += v[i]*v[i];
	}
	sigma = sqrt(sum/span);
	
	return 0;
}

