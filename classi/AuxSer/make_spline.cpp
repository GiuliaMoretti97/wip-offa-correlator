#include "FDD_classes.h"
#include "spline.h"

int FDD_File::make_spline()
{	

	SPLINE.set_points(data.timetag, data.SC_1W_R, tk::spline::cspline);
	
	//printf("spline done!\n");

	return 0;
}

