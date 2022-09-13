#include "giulia_module.h"

// read phi0 and fLO
int read_frequency(ifstream& frequency_data, vector<double> &PHI0, vector<double> &FLO)
{
	if (frequency_data.is_open())
	{ 
		cout << "\n File frequenza aperto \n";
		string line;
		double value;
		stringstream ss_line;
		while (std::getline(frequency_data,line))
		{
			ss_line << line;
			int k=0;
			while (ss_line >> value)
			{
				if (k % 2 ==0)
				{ 	
					PHI0.push_back(value);	
				}
				else
				{ 
					FLO.push_back(value);	
				}
			k++;
		        }
			ss_line.clear();
		}
	}		
return 0;
}
