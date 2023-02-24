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

// --------------------------------------------------------------------------------------------
class TimeTag
{
        public:
        int year_zero = 2022;		//reference year (zero)
	int year;			//year
        int doy;			//day of the year starting from 1st January
        int sod;			//entire second of the day starting from 0
        double pico;			//fractional part of the seconds in picoseconds

	//method
	
	// calculate new TimTag after a given number of seconds
        int sum_seconds(double seconds, int y0 = 0); 
};

// ---------- is leap year ---------------------------------------------------------------------------------------------

bool is_leap_year(int year, int length)
{       
	bool auxiliary;
	auxiliary = false;
	length = 365;
	if ( year % 4 == 0 && year % 100 !=0 )
	{
		auxiliary = true;
		length = 366;
	}
        if ( year % 400 == 0)
        {
                auxiliary = true;
		length = 366;
        }

	return auxiliary;
};

// ----------- sume seconds -----------------------------------------------------------------------------------------------

const double sec_per_day = 24.0*3600.00;

int TimeTag::sum_seconds(double seconds, int y0)
{
	
	// if y0 is given in input, set it as reference value
	// if y0 is not give, y0=2022;
	if ( y0 != 0)
	{
		year_zero = y0;
	}

	//seconds passed from year zero to current TimeTag.year
	int loy;
	double sec_zero;
	for (int y=year_zero; y<year; y++)
	{
		is_leap_year(y, loy);
		sec_zero += double(loy)*sec_per_day;
	}	

	//second passed from 1st January of the current TimeTag.year to current TimeTag 
	double relative_seconds = double(doy)*sec_per_day + double(sod) + (pico*(pow(10,-12)));
	printf("relative seconds = %f \n", relative_seconds);
	
	//second passed from reference year to current TimeTag
	double absolute_seconds = sec_zero + relative_seconds;
	printf("absolute seconds = %f \n", absolute_seconds);

	//second passed from reference year to currentTimeTag + seconds
	double absolute_seconds_plus = absolute_seconds + seconds;
	 printf("absolute seconds + seconds = %f \n", absolute_seconds_plus);

	//days passed from reference year to currentTimeTag + seconds
	int absolute_days_plus = floor(absolute_seconds_plus/sec_per_day);
	printf("absolute days plus  = %d \n", absolute_days_plus);

	//residulas seconds once entire days are romoved
	double residual_seconds = absolute_seconds_plus - double(absolute_days_plus)*sec_per_day;
	printf("residual seconds = %f \n", residual_seconds);
	 
	is_leap_year(year_zero, loy);
	year = year_zero;
	while (absolute_days_plus > loy)
	{	
		// add an year
		year = year + 1;

		printf("loy = %d \n", loy);

		absolute_days_plus = absolute_days_plus - loy;
			
		is_leap_year(year, loy);
		
	}
	
	//update day of the year
	doy = absolute_days_plus;

	//update second of the day
        sod =  floor(residual_seconds);

	//update picoseconds
        pico = (residual_seconds - double(sod))*pow(10,12);


        return 0;
}

//------------ MAIN ------------------------------------------------------------------------------------------------------

int main()
{
	TimeTag time0;
	TimeTag time;
	
	time0.year = 2020;
	time0.doy = 200;
	time0.sod = 120;	
	time0.pico = 434;
	
	time = time0;

	double seconds = 42387476.8676;
	
	time.sum_seconds(seconds, 2019);

	printf("Time zero : \n");
	printf("year = %d \n", time0.year);
	printf("doy = %d \n",  time0.doy);
	printf("sod = %d \n", time0.sod);
	printf("pico = %f \n", time0.pico);

	printf("\n Time0 + seconds: \n");
	printf("year = %d \n", time.year);
        printf("doy = %d \n",  time.doy);
        printf("sod = %d \n", time.sod);
        printf("pico = %f \n", time.pico);



	return 0;
}

