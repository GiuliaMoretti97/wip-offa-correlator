#include "TimeTag_module.h" //TimeTag class
#include <cmath>
const double sec_per_day = 24.0*3600.00;

//Method of TimeTag class
//
//INPUT:
//double seconds	amout of seconds to add to TimeTag
//
//It sums an input number of seconds 'seconds' to the given TimeTag reference and converts to the TimeTag convention
//TimeTag_new = seconds + TimeTag_old
//TimeTag = { year, day_of_the_year, second_of_the_day, fractional_picoseconds }

int TimeTag::sum_seconds(double seconds)
{
	
	// convert to int seconds + fractiona picoseconds to floating point ( num_seconds.fractiona_part)
        double present_seconds = double(sod) + (pico*(pow(10,-12)));

	// sum the present seconds to the amout in input
        double total_seconds = present_seconds + seconds; 

	// how many days corresponds to the new amount of seconds 
	// to add later 
        int additional_days = floor(double(total_seconds)/sec_per_day); 
	
	// new total days from 1st January of the reference year 
        int total_days = doy + floor(double(total_seconds)/sec_per_day); 

        // amount of seconds from total_second once entire days are removed
	double new_seconds = double(total_seconds) - floor(double(additional_days)*sec_per_day);

 	//check if leap year
        bool is_leap_year;
        is_leap_year = false;
        if ( year % 4 == 0 && year % 100 !=0 )
        {
                is_leap_year = true;
        }
        if ( year % 400 == 0)
        {
                is_leap_year = true;
        }

 	//set length of the year
	int loy; 
        if (is_leap_year)
        {
                loy = 366;
        }
        else
        {
                loy = 365;
        }

        //update TimeTag
	if (total_days > loy)
        {
		//you are in the next year

                year++; //add one
                doy = total_days - loy;
	}
	else
        {
                //you are in the same year
                doy = total_days;
        }

        sod =  floor(new_seconds);
        pico = (new_seconds-double(sod))*pow(10,12);


        return 0;
}

