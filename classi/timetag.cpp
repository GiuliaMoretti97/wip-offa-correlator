#include <iostream>
#include <cmath>
#include <fstream>
#include <string>
#include <cstring>
#include <sstream>
#include <vector>
#include <complex>
#include <algorithm>
#include <ctime>
#include <omp.h>
#include <chrono>
#include <stdlib.h>
using namespace std;
#include <bitset> 
#include "TimeTag_module.h"

int main ()
{
	// time tag test
	
        TimeTag tm_1(2023,200,28804,327650000000);
        TimeTag tm_2(2020,1,0,0.0);
        
	// diff time tag
	int delta_seconds;
        double delta_picoseconds;
        diff_TimeTag(tm_2, tm_1, delta_seconds, delta_picoseconds);
		
	printSeconds(delta_seconds, delta_picoseconds);
	printf("year zero -> %d, %d \n",tm_1.year_zero, tm_2.year_zero);

	string s1 = tm_1.printDate();
	string s2 = tm_2.printDate();
	printf("tm_1 = %s\n", s1.c_str());
	printf("tm_2 = %s\n", s2.c_str());
	printf("DELTA : tm1-tm2\n");
	printf("delta_seconds : %d \n", delta_seconds);
	printf("delta_picoseconds : %.8f \n", delta_picoseconds);

	
	if (tm_1 >= tm_2)
	{
		printf("maggiore o UGUALI\n");
	}
	else
	{
		printf("DIVERSI\n");
	}
	if (tm_1 < tm_2)
	{
		printf("tm1 MINORE tm2! \n");
	}
	else
	{
		printf("tm1 MAGGIORE O UGUALE tm2! \n");
	}

	return 0;
}
