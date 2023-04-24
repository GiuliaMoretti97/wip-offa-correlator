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
	
        TimeTag tm_1(2022,16,5,0.0);
        TimeTag tm_2(2021,16,0,0.0);
        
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
