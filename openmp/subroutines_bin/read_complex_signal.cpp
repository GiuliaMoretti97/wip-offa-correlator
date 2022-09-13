#include "giulia_module.h"
//read station signals
using namespace std;
int read_complex_signal(ifstream& station_data, vector<float> &i, vector<float> &q)
{
	if (station_data.is_open())
	{ 
          std::cout<<"File aperto \n";
	  string line, element;
	  double value;
	  stringstream ss_line;
	  int counter=0;
	  	while (std::getline(station_data,line))
		{
                	ss_line << line;
			int k=0;
		        while (ss_line >> value)
			{	  
		        if (k % 2 == 0)
			{ i.push_back(float(value)/2);}
		        else 
			{q.push_back(float(value)/2);}
			k++;
			}	
		
		ss_line.clear();
		counter++;                
	        }
	}		
	return 0;
}
