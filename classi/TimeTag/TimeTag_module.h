#pragma once
#include <cmath>
#include <iostream>
#include <cmath>
#include <fstream>
#include <string>
#include <cstring>
#include <sstream>
#include <stdlib.h>
#include "utils.h"
using namespace std;

const double sec_per_day = 24.0*3600.0;
const int monthL[12] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};

// ---------- TimeTag Class ----------

class TimeTag
{
        public:
        int year_zero = 2022;		//reference year (zero)
	int year;			//year
        int doy;			//day of the year starting from 1st January
        int sod;			//entire second of the day starting from 0
        double pico;			//fractional part of the seconds in picoseconds <10E+12

	//method

	// print date
	string printDate();

	// calculate new TimTag after a given number of seconds
        int sum(int seconds, double picoseconds,  int y0 = 0); 
	
	//class constructor
	TimeTag() {};
	TimeTag(int y, int d, int s, double p) : year(y), doy(d), sod(s), pico(p)  {};

	// operators
	friend bool operator > (const TimeTag &t1, const TimeTag &t2);
	friend bool operator >= (const TimeTag &t1, const TimeTag &t2);
	friend bool operator < (const TimeTag &t1, const TimeTag &t2);
	friend bool operator <= (const TimeTag &t1, const TimeTag &t2);
	friend bool operator == (const TimeTag &t1, const TimeTag &t2);

};

// ---------- functions declarations

int sign_tt(float x);

int get_record(int ind, vector<int> record_size);

bool is_leap_year(int year, int &length);

int diff_TimeTag(TimeTag A, TimeTag B, int &delta_seconds, double &delta_picoseconds, int y0 = 0);

int printSeconds(int seconds, double picoseconds);

int get_times(double time, int &seconds, double &pico);

int sum_seconds(int seconds, double pico, double dt, int &out_seconds, double &out_pico);
