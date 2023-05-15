#include "aux_utils.h"

double linear_fit(vector<double> X, vector<double> Y, double xp)
{
        double yp;
	
	int ind = 0;
	
	while (max(xp, X[ind]) == xp)
	{
		ind++;
	}

	yp = (xp - X[ind-1])*(Y[ind]-Y[ind-1])/(X[ind]-X[ind-1]);	
	
	return yp;
}
