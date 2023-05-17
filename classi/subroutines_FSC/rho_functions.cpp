#include "correlator_utils.h"
// for weights_2bit.cpp and weights_8bit.cpp use
//
// Functions to compute 
// rho_11 = rho_ii(pn1, x1)
// rho_22 = rho_ii(pn2, x2);
// rho_12 = rho_ij(pn2, x1, x2)
// rho_21 = rho_ij(pn1, x2, x1)


double rho_ii(double pn, double x)
{
	double g = exp(-x)*( (1+2.0*x)*( cyl_bessel_i(0,x) ) + 2.0*x*cyl_bessel_i(1,x) );
	double f = 2.0*sqrt(pn/pi)*g;
	
	return f;
}

double rho_ij(double pnj, double xi, double xj)
{
	double g = exp(-xi)*( cyl_bessel_i(0,xi) + cyl_bessel_i(1,xi) );
	double f = 2.0*sqrt(pnj/pi)*sqrt(4*xi*xj)*g;
	
	return f;
}


double Ratio(double x1, double x2)
{
	double gx1 = exp(-x1)*( cyl_bessel_i(0,x1) + cyl_bessel_i(1,x1) );
	double fx2 = exp(-x2)*( (1+2.0*x2)*( cyl_bessel_i(0,x2) ) + 2.0*x2*cyl_bessel_i(1,x2) );
	double r = 2.0*sqrt(x1*x2)*gx1/fx2;

	return r;
}

