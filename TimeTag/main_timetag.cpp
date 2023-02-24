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
	TimeTag time0 = TimeTag(2020, 200, 120, 434);
	TimeTag time = time0;
		
	int seconds = -47690;
	unsigned int picoseconds = 123;
	time.sum(seconds, picoseconds, 2015);

	printf("Time zero : \n");
	printf("year = %d \n", time0.year);
	printf("doy = %d \n",  time0.doy);
	printf("sod = %d \n", time0.sod);
	printf("pico = %d \n", time0.pico);
	
	printf("\n Summing %d secons and %u pico \n", seconds, picoseconds);

	printf("\n Time0 + seconds: \n");
	printf("year = %d \n", time.year);
        printf("doy = %d \n",  time.doy);
        printf("sod = %d \n", time.sod);
        printf("pico = %d \n", time.pico);
	
	int delta_seconds;
	unsigned int delta_picoseconds;
	diff_TimeTag(time0, time, delta_seconds, delta_picoseconds, 2015); 
	
	printf("DELTA = %d s, %u pico \n", delta_seconds, delta_picoseconds);
	
	printSeconds(seconds, picoseconds);

	return 0;
}

