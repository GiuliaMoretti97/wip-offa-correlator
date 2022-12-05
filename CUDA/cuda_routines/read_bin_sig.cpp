#include "routines.h"
//read station signals from binary files 
using namespace std;
int read_bin_sig(ifstream& station_data, float * i, float * q)
{
	if (station_data.is_open())
	{ 
        	std::cout<<"File stazione aperto \n";
		
		char char_value;
		int int_value;
		float value;
		int index=0;
		string s_lìvalue;
		while (station_data >> char_value)
		{
			int_value = int(char_value);
			value = float(int_value);
			
			if (index % 2 == 0)
			{
				i[index/2]= value;
			}
			else
			{
				q[(index-1)/2]=value;
			}	
			index++;
		}
	}		
	return 0;
}

