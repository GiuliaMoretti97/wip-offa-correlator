#include "TimeTag_module.h" //TimeTag class
#include <cmath>
#include <cstdio>
const double sec_per_day = 24.0*3600.00;

//Method of TimeTag class
//
//INPUT:
//double seconds	amout of seconds to add to TimeTag
//int y0 		optional innput, default 0 --> year0 = 2022, else year0 = y0
//
//It sums an input number of seconds 'seconds' to the given TimeTag reference and converts to the TimeTag convention
//TimeTag_new = seconds + TimeTag_old
//TimeTag = { year, day_of_the_year, second_of_the_day, fractional_picoseconds }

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
	
	printf("\n year zero  = %d \n", year_zero);
	printf("sec_zero = %f \n", sec_zero);

	// fractional part of seconds in picosecond 
	double additional_pico = (seconds - floor(seconds))*pow(10,12);
	printf("additional_pico = %f \n", additional_pico);

	// sum of fractional parts in picosecond
	double pico_plus = pico + additional_pico;
	printf("pico_plus = %f \n", pico_plus);

	// entire seconds from fractional part sum
	int seconds_from_pico = floor(double(pico_plus*pow(10,-12)));
	printf("seconds_from_pico = %d \n", seconds_from_pico);
	
	// residual pico
	double residual_pico = pico_plus - pow(10,12)*double(seconds_from_pico);

	//second passed from 1st January of the current TimeTag.year to current TimeTag 
	double relative_seconds = double(doy)*sec_per_day + double(sod);
	printf("relative_seconds = %f \n", relative_seconds);
		
	//second passed from reference year to current TimeTag
	double absolute_seconds = sec_zero + relative_seconds;
	printf("absolute_seconds = %f \n", absolute_seconds);

	//second passed from reference year to currentTimeTag + seconds
	//double absolute_seconds_plus = absolute_seconds + seconds;
	double absolute_seconds_plus = absolute_seconds + floor(seconds);
	printf("absolute_seconds_plus = %f \n", absolute_seconds_plus);


	//days passed from reference year to currentTimeTag + seconds
	int absolute_days_plus = floor(absolute_seconds_plus/sec_per_day);
	printf("absolute_days_plus = %d \n", absolute_days_plus);

	//residulas seconds once entire days are romoved
	double residual_seconds = absolute_seconds_plus - double(absolute_days_plus)*sec_per_day;
	printf("residul_seconds = %f \n", residual_seconds);

	year = year_zero;
	is_leap_year(year, loy);
	while (absolute_days_plus > loy)
	{	
		// add an year
		year = year + 1;

		absolute_days_plus = absolute_days_plus - loy;
	
		// update length of the year 
		is_leap_year(year, loy);	
	}
	
	//update day of the year
	doy = absolute_days_plus;

	//update second of the day
        sod =  floor(residual_seconds);

	//update picoseconds
        //pico = (double)(double(residual_seconds) - double(sod))*double(pow(10,12));
        pico = residual_pico;


        return 0;
}


