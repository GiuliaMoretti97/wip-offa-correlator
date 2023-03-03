#include "TimeTag_module.h"

//check if year is leap year
        
bool is_leap_year(int year, int &length)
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
}
