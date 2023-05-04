#include "FDD_classes.h"
#include "spline.h"

int FDD_File::make_spline()
{	
	/*
	printf("To SPLINE: \n");
	for (int i=0; i<data.timetag.size(); i++)
	{
		printf("t = %.10f \t rho = %.6e \n", data.timetag[i], data.SC_1W_R[i]);
	}
	*/

	SPLINE.set_points(data.timetag, data.SC_1W_R, tk::spline::cspline);
	printf("spline done!\n");

	return 0;
}

