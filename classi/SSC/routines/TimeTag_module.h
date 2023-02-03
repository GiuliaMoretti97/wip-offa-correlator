
// ---------- TimeTag Class ----------

class TimeTag
{
        public:
        int year;	//year
        int doy;	//day of the year starting from 1st January
        int sod;	//entire second of the day starting from 0
        double pico;	//fractional part of the seconds in picoseconds

	//method
	
	// calculate new TimTag after a given number of seconds
        int sum_seconds(double seconds); 
};





