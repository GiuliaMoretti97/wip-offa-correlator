#include "giulia_module.h"
//read station signals
using namespace std;
int read_signal(ifstream& station_data, int num, vector<float> &i, vector<float> &q)
{
	if (station_data.is_open())
	{ 
          std::cout<<"File aperto \n";
	  string line, element;
	  double value;
	  stringstream ss_line;
	  int counter=0;
	  	while (counter<num)
	  	{		
		std::getline(station_data,line);
                ss_line << line;
		int k=0;
		          while (ss_line >> value)
			  {	  
		          if (k % 2 ==0)
			  { i.push_back(float(value));}
		          else 
			  {q.push_back(float(value));}
			  k++;
			  }	
		
		ss_line.clear();
		counter++;                
	        }
	}		
	return 0;
}
