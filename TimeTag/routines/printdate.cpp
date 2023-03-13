#include "TimeTag_module.h"

string TimeTag::printDate()
{
	char date[40];
	sprintf(date,"%4d-%3.3d %5d.%012.0f",year,doy,sod,round(pico));
	string datestr = date;
	return datestr;
}
