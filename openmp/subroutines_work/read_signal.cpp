#include "giulia_module.h"
//read station signals
using namespace std;
int read_signal(ifstream& station_data, int num, vector<float> &i, vector<float> &q)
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
				i.push_back(value);
			}
			else
			{
				q.push_back(value);
			}	
			index++;
		}
	}		
	return 0;
}
