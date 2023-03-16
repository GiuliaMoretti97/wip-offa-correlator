#include "utils.h"

int sign_tt(float x)
{
	int r;

	if (x>0)
	{
		r = 1;
	}
	if (x<0)
	{
		r = -1;
	}
	if (x==0)
	{
		r = 0;
	}

	return r;
}
