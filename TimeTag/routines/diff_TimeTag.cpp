#include "TimeTag_module.h"

//INPUT:
//	TimeTag &A
//	TimeTag &B
//	int y0				optional, if no reference year is given default is 2022
//OUTPUT:
//int &delta_seconds			entire seconds of delta=B-A, it defines the sign
//double &delta_picoseconds		fractional part of delta_seconds <10E+12

// It makes delta = B-A
// It Retruns delta t as delta_seconds and delta_picoseconds 

int diff_TimeTag(TimeTag A, TimeTag B, int &delta_seconds, double &delta_picoseconds, int y0)
{
	
	bool A_before_B;

	int loy; //length of the year variable

	if (y0 !=0)
	{
		//update reference 
		B.year_zero = y0;
		A.year_zero = y0;
	}
	else
	{
		
		// min year0 between A and B
		int min_y0_AB = min( A.year_zero, B.year_zero);
		// min year between A and B
		int min_y_AB = min( A.year, B.year);
		
		if (min_y0_AB > min_y_AB)
		{
			A.year_zero = min_y_AB;	
		}	
		
		// uniform reference anyway 
		B.year_zero = A.year_zero;
	}
	
	printf("*** A.year_zero = %d, B.year_zero = %d \n ", A.year_zero, B.year_zero);

	//seconds passed from year zero to current TimeTag.year
	double sec_zero_A = 0;
	for (int y=A.year_zero; y<A.year; y++)
	{
		is_leap_year(y, loy);
			
		sec_zero_A += double(loy)*sec_per_day;
	}
	double abs_sec_A = sec_zero_A + double(A.doy)*sec_per_day + double(A.sod);
	

	double sec_zero_B = 0;
	for (int y=B.year_zero; y<B.year; y++)
	{
		is_leap_year(y, loy);
			
		sec_zero_B += double(loy)*sec_per_day;
	}
	double abs_sec_B = sec_zero_B + double(B.doy)*sec_per_day + double(B.sod);
	
	// check the order
	if (abs_sec_B>abs_sec_A)
	{
		A_before_B = true;		//positive delta
	}
	if (abs_sec_B<abs_sec_A)
	{
		A_before_B = false;		//negative delta
	}
	if(abs_sec_B == abs_sec_A)
	{
		if (B.pico>A.pico)
		{
			A_before_B = true;	//positive delta 
		}
		else
		{
			A_before_B = false;	//negative delta
		}
	}
	
	// if A is not before B, reverse order
	if (A_before_B == false)
	{
		TimeTag appo1 = A;
		TimeTag appo2 = B;
		double appo3 = abs_sec_A;
		double appo4 = abs_sec_B;

		A = appo2;
		B = appo1;
		abs_sec_A = appo4;
		abs_sec_B = appo3;

	}
	
		
	double diff_sec = abs_sec_B - abs_sec_A; 

	double diff_pico = B.pico - A.pico;
	
	if (diff_pico<0)
	{
		double sec_into_diff_pico = floor(double(diff_pico)*pow(10,-12));

		diff_sec = diff_sec + sec_into_diff_pico;
	       	
		diff_pico = double(pow(10,12)) - abs(diff_pico);
	}
	
	delta_seconds = floor(diff_sec);
	delta_picoseconds = abs(diff_pico);

	if (A_before_B == false)
	{
		//negative delta
		delta_seconds = - delta_seconds;
	
		if (delta_seconds == 0 && delta_picoseconds != 0)
		{
			delta_picoseconds = - delta_picoseconds;
		}
	}
	
	return 0;

}

