#include "TimeTag_module.h"

int sum_seconds(int seconds, double pico, double dt, int &out_seconds, double &out_pico)
{
	
	int sig1;	//segno input
	int sig2;	//segno dt

	if (seconds == 0)
	{
		sig1 = sign_tt( float(pico) );	//comandano i pico
	}
	else
	{
		sig1 = sign_tt( float(seconds) );	//comandano i secondi
	}
	
	sig2 = sign_tt( float(dt) ); //segno di dt

	//get times
	int dt_s;
	double dt_pico;
	get_times(dt, dt_s, dt_pico);

	bool concorde = true;
	if ( sig1*sig2 < 0)
	{
		concorde = false;
	}
	
	// ++ / - -
	if (concorde)
	{
		
		// fai la somma
		
		out_seconds = abs(seconds) + abs(dt_s);

		out_pico = abs(pico) + abs(dt_pico);

		int sec_into_pico = floor(out_pico*pow(10,-12));

		//out_pico = out_pico - floor(out_pico*pow(10,-12))*pow(10,12);
		out_pico = out_pico - double(sec_into_pico)*pow(10,12);

		out_seconds = out_seconds + sec_into_pico;
		
		// se - - cambia segno
		if(sig1<0)
		{
			if (out_seconds == 0)
			{
				out_pico = - out_pico;
			}
			else
			{
				out_seconds = - out_seconds;
			}
		}
	}
	// +- / + -
	else
	{
		// fai la sottrazione + -
		
		out_seconds = abs(seconds) -  abs(dt_s);

		out_pico = abs(pico) -  abs(dt_pico);
		
		if (out_seconds>0 && out_pico<0)
		{
			out_seconds -= 1;
			out_pico = pow(10,12) - abs(out_pico);
		}
		if (out_seconds<0 && out_pico>0)
		{
			out_seconds += 1;
			out_pico = pow(10,12) - abs(out_pico);
		}
		else
		{
			if (out_seconds == 0)
			{
				out_pico = - abs(out_pico);
			}
			else
			{
				out_pico = abs(out_pico);
			}
		}
		
		// se - + cambia segni
		if (sig2> sig1)
		{
			if (out_seconds == 0)
			{
				out_pico = - abs(out_pico);
			}
			else
			{
				out_seconds = - out_seconds;
			}
		}



	}

	return 0;
}
