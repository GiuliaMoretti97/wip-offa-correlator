#include "TimeTag_module.h"
#include <cstdio>
#include <cmath> 

//INPUT:
//int seconds			entire number of seconds, it defines also the sign
//unsigned int picoseconds	fractional part in picoseconds < 10E+12

int printSeconds(int seconds, unsigned int picoseconds)
{	
	
	int s = abs(seconds);
	unsigned int p = (picoseconds);

	int digits = 0;
	int number = p;

   	while(number != 0) 
	{
      		number = number / 10;
      		digits++;
   	}
	
	int num_zeros = 12 - digits;
	
	string sp;
	string ss;
        sp = to_string(p);
	ss = to_string(s);

	for (int i=0; i<num_zeros; i++)
	{
		sp = "0" + sp;
	}
	
	printf("\n %d seconds and  %d picoseconds: \n", seconds, picoseconds);
	
	//Print 
	if (seconds<0)
	{
		//negative with minus
		printf(" - %s.%s \n", ss.c_str(),  sp.c_str() );
	}	
	else
	{
		//positive
		printf("%s.%s \n", ss.c_str(),  sp.c_str() );
	}

	return 0;
}
