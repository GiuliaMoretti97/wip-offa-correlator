#include "TimeTag_module.h"
#include <cstdio>
#include <cmath> 

//INPUT:
//int seconds			entire number of seconds, it defines also the sign
//double picoseconds		fractional part in picoseconds < 10E+12

int printSeconds(int seconds, double picoseconds)
{	
	
	// CHECK
	if (picoseconds > double(10E+12) )
	{
		printf("ERROR! Input variable 'double picoseconds' must be a fraction of  1 second \n");
		printf("picosends must be less than 10E+12 \n");
		exit(0);
	}
	bool negative = false;
	if (seconds<0)
	{
		negative = true;
	}
	if (seconds == 0)
	{
		if (picoseconds<0)
		{
			negative = true;
		}
	}
	
	int s = abs(seconds);
	string string_sec = to_string(s);

	
	long int int_pico = floor(abs(picoseconds));
	
	int digits = 0;
        //int number = int_pico;
        long int number = int_pico;
	if (number == 0)
	{
		digits = 1;
	}
	else
	{
        	while(number != 0)
        	{

			number = number / 10;
                	digits++;
        	}
	}
	
	//printf(" **** digits = %d = ", digits);

	string string_pico = to_string(abs(picoseconds));
	string_pico.erase(digits, 1);	

	int num_zeros = 12 - digits;
	for (int i=0; i<num_zeros; i++)
	{
		string_pico = "0" + string_pico;
	}


	printf("\n %d seconds and  %f picoseconds: \n", seconds, picoseconds);
	
	//Print 
	if (negative)
	{
		//negative with minus
		printf(" - %s.%s \n", string_sec.c_str(),  string_pico.c_str() );
	}	
	else
	{
		//positive
		printf(" %s.%s \n", string_sec.c_str(),  string_pico.c_str() );
	}

	return 0;
}
