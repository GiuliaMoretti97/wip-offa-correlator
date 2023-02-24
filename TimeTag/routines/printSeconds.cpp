#include "TimeTag_module.h"
#include <cstdio>
#include <cmath> 

//INPUT:
//int seconds		entire number of seconds
//int picoseconds	fractional part in picoseconds < 10E+12

int printSeconds(int seconds, int picoseconds)
{	
	
	if ( seconds*picoseconds < 0)
	{
		printf("ERROR! entire and fractional part must be sign coherent");
		exit(0);
	}
	int s = abs(seconds);
	int p = abs(picoseconds);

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
	
	printf("\n %d seconds + %d picoseconds: \n", seconds, picoseconds);
	printf(" %s.%s \n", ss.c_str(),  sp.c_str() );	

	return 0;
}
