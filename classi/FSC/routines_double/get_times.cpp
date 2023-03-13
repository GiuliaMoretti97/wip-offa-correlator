#include <cmath>

int get_times(double time, int &seconds, double &pico)
{
	if (time == 0.0)
	{
		seconds = 0;
		pico = 0.0;
	}
	else if (time > 0.0)
	{
		seconds = (int) floor(time);
		pico = (time-seconds)*1e12;
	}
	else
	{
		seconds = (int) ceil(time);
		pico = (seconds-time)*1e12;
		if (seconds == 0)
			pico = -pico;

	}
	return 0;

}
