#include "TimeTag_module.h" //TimeTag class

const double sec_per_day = 24.0*3600.00;

//Method of TimeTag class
//
//INPUT:
//int seconds		amout of seconds to add to TimeTag
//double picoseconds	picoseconds < 10e+12
//int y0 		optional innput, default 0 --> year0 = 2022, else year0 = y0
//
//It sums an input number of seconds 'seconds' to the given TimeTag reference and converts to the TimeTag convention
//TimeTag_new = seconds + TimeTag_old
//TimeTag = { year, day_of_the_year, second_of_the_day, fractional_picoseconds }

int TimeTag::sum(int seconds, double picoseconds, int y0)
{
	
	// picoseconds should be unsigned 
	// I use signed picoseconds only if seconds=0
	
	double signed_picoseconds = picoseconds;
	picoseconds = abs(picoseconds);
	
	// if y0 is given in input, set it as reference value
	// if y0 is not givein, y0=2022
	
	if ( y0 != 0)
	{
		year_zero = y0;
		printf(" fdgjdfsjhsdfhj %d \n", year_zero);
	}
	
	/*
	//ERROR
	if (year_zero > year)
	{
		printf("\n ERROR! Reference year must be before current year \n");
		exit(0);
	}
	*/

	//seconds passed from year zero to current TimeTag.year
	int loy;
	double sec_zero = 0;
	for (int y=year_zero; y<year; y++)
	{
		is_leap_year(y, loy);
			
		sec_zero += double(loy)*sec_per_day;
	}	
	
	// fractional part
	double fractional_sum;
	if ( seconds != 0)
	{
		fractional_sum = double(pico) + int(seconds/abs(seconds))*double(picoseconds);
	}
	else
	{
		fractional_sum = double(pico) + double(signed_picoseconds);
	}

	double seconds_from_pico = floor(fractional_sum*pow(10,-12));
	double residual_pico = fractional_sum - (double(seconds_from_pico)*pow(10,12));	
		
	//second passed from 1st January of the current TimeTag.year to current TimeTag 
	double relative_seconds = double(doy)*sec_per_day + double(sod);
		
	//second passed from reference year to current TimeTag
	double absolute_seconds = double(sec_zero) + double(relative_seconds);
	
	//second passed from reference year to currentTimeTag + seconds
	//double absolute_seconds_plus = absolute_seconds + seconds;
	double absolute_seconds_plus = double(absolute_seconds) + double(seconds) + double(seconds_from_pico);
	
	/*
	if (absolute_seconds_plus<0)
	{
		printf("\n ERROR! Can not go before reference year %d \n", year_zero);
		printf("Set a previus date as reference\n");
		exit(0);
	}
	*/

	//days passed from reference year to currentTimeTag + seconds
	int absolute_days_plus = floor( double(absolute_seconds_plus/sec_per_day) );
	
	//residulas seconds once entire days are romoved
	double residual_seconds = double(absolute_seconds_plus) - double(absolute_days_plus)*sec_per_day;
	
		
	printf("\n year zero  = %d \n", year_zero);
        printf("sec_zero = %f \n", sec_zero);
	printf("Entire seconds from 1st Jan of %d = %.13f s\n", year,  relative_seconds);
	printf("Entire seconds from 1st Jan of %d = %.13f s\n", year_zero, absolute_seconds);
	printf("New entire seconds from 1st Jan of %d = %.13f s\n", year_zero, absolute_seconds_plus);	
	printf("New entire days from 1st Jan of %d = %d days \n", year_zero, absolute_days_plus);
	printf("Residul_seconds = %.13f s \n", residual_seconds);
	printf("residual picoseconds = %.13f ps \n", residual_pico);
	

	//year = year_zero;
	int y = year_zero;
	int adp;
	//printf(" \n ***** year_zero = %d \n", y);
	is_leap_year(y, loy);
	while ( abs(absolute_days_plus) > loy)
	{	
		
		// add an year
		y ++;
		//printf("year updated = %d \n", y);

		absolute_days_plus = absolute_days_plus - loy;
		//adp = absolute_days_plus - loy;

		//absolute_days_plus = adp;

		// update length of the year 
		is_leap_year(y, loy);	
	}
	
	year = y;
	//update day of the year
	doy = absolute_days_plus;

	//update second of the day
        sod =  floor(residual_seconds);

	//update picoseconds
        //pico = (double)(double(residual_seconds) - double(sod))*double(pow(10,12));
        pico = residual_pico;

        return 0;
}


