#include "TimeTag_module.h"
#include <cstdio>
#include <cmath>
#include <iostream>
#include <cmath>
#include <fstream>
#include <string>
#include <cstring>
#include <sstream>
#include <stdlib.h>
using namespace std;

//------------ MAIN ------------------------------------------------------------------------------------------------------

int main()
{	
	TimeTag time0 = TimeTag(2018, 1, 27545, 999997325700);
	TimeTag time = time0;
		
	double dt = 0; 
	int dt_s;
	double dt_pico;
	get_times(dt, dt_s, dt_pico);

	printf("GET TIMES: dt_s = %d, dt_pico = %12.f \n", dt_s, dt_pico);

	int seconds = 17;
	double picoseconds = 8977665000;
	
	int out_sec;
	double out_pico;
	sum_seconds(seconds, picoseconds, dt, out_sec, out_pico);
	
	printSeconds(seconds, picoseconds);
	printf("SOMMO dt = %e \n", dt);	
	printf("out_s = %d, out_pico = %12.f \n", out_sec, out_pico);


	time.sum(seconds, picoseconds, 2015);

	printf("Time zero : \n");
	printf("year = %d \n", time0.year);
	printf("doy = %d \n",  time0.doy);
	printf("sod = %d \n", time0.sod);
	printf("pico = %f \n", time0.pico);
	
	printf("\n Summing %d secons and %.16f pico \n", seconds, picoseconds);

	printf("\n Time0 + seconds: \n");
	printf("year = %d \n", time.year);
        printf("doy = %d \n",  time.doy);
        printf("sod = %d \n", time.sod);
        printf("pico = %.13f \n", time.pico);
	
	printf("PRINT DATE: %s \n", time.printDate().c_str());
	
	int delta_seconds;
	double delta_picoseconds;
	diff_TimeTag(time0, time, delta_seconds, delta_picoseconds, 2015); 
	
	printf("DELTA = %d s, %f pico \n", delta_seconds, delta_picoseconds);
	
	printSeconds(seconds, picoseconds);

	return 0;
}

