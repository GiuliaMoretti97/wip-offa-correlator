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
	
        TimeTag tm_1(2023,1,0,0.0);
        TimeTag tm_2(2020,1,0,0.0);
        
	// diff time tag
	int delta_seconds;
        double delta_picoseconds;
        diff_TimeTag(tm_2, tm_1, delta_seconds, delta_picoseconds);
		
	printSeconds(delta_seconds, delta_picoseconds);
	printf("year zero -> %d, %d \n",tm_1.year_zero, tm_2.year_zero);

	return 0;
}
