#include "giulia_module.h"

int buffer_limits(int num, int sec, int iter, int plus, int down, int up)
{	
	int fc = num/sec; //number of samples each second
	
	down = iter*fc;

	
	if (iter == sec)
	{
   		up = num;
	}
	else
	{
    		up = iter*fc + plus -1;
	}

	return 0;
}

