#include "module_FSC.h"

struct TimeTag {
	vector<int> year;	//year
	vector<int> doy;	//day of the year
	vector<int> sod;	//second of the year
	vector<double> pico;	//fractional picoseconds
}

enum Covertion_type {
	to_sec, from_sec;
}

int TimeTag_converter(Convertion_type type, TimeTag &time_tag, vector<double> &seconds)
{

	if ( type == to_sec )
	{
		for (int ind=0; ind<seconds.size(); ind++)
		{
			//convert
		}
	}
	if (type == from_sec )
	{
		for (int ind = 0; ind<time_tag.year.size(); ind++)
		{
			//convert
		}
	}
	else
	{
		printf("Convertion_type not valid: write to_sec / from_sec");
	}

	return 0;

}
