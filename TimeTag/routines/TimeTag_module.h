#include <cmath>
#include <iostream>
#include <cmath>
#include <fstream>
#include <string>
#include <cstring>
#include <sstream>
#include <stdlib.h>
using namespace std;

// ---------- TimeTag Class ----------

class TimeTag
{
        public:
        int year_zero = 2022;		//reference year (zero)
	int year;			//year
        int doy;			//day of the year starting from 1st January
        int sod;			//entire second of the day starting from 0
        int pico;			//fractional part of the seconds in picoseconds <10E+12

	//method
	
	// calculate new TimTag after a given number of seconds
        int sum(int seconds, unsigned int picoseconds,  int y0 = 0); 
	
	//class constructor
	TimeTag(int y, int d, int s, int p) : year(y), doy(d), sod(s), pico(p)  {};
};

// ---------- functions declarations

bool is_leap_year(int year, int &length);

int diff_TimeTag(TimeTag &A, TimeTag &B, int &delta_seconds, unsigned int &delta_picoseconds, int y0 = 0);

int printSeconds(int seconds, unsigned int picoseconds);

