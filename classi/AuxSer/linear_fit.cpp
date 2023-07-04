#include "aux_utils.h"

double linear_fit(vector<double> X, vector<double> Y, double xp)
{
        double yp;
	
	int ind = 0;
	
	while (max(xp, X[ind]) == xp)
	{
		ind++;
	}
	
	//printf("X[ind] = %f , Y[ind] = %f \n", X[ind], Y[ind]);
	//printf("X[ind-1] = %f , Y[ind-1] \n", X[ind-1], Y[ind-1]);

	double m = (Y[ind]-Y[ind-1])/(X[ind]-X[ind-1]);
	double q = Y[ind] - m*X[ind];
	yp = m*xp + q;
	
	//yp = (xp - X[ind-1])*(Y[ind]-Y[ind-1])/(X[ind]-X[ind-1]);	
	
	return yp;
}
