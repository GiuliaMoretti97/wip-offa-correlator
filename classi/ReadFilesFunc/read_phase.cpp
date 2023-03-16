#include "read_utils.h"

int read_phase(ifstream& phase_file, vector<double> &LOt0, vector< vector<double> > &PLO)
{
	
	if (phase_file.is_open())
	{
		printf("phase file open \n");

		string line;
		stringstream ss_line;
		double value;
		int row =0;
		while (getline(phase_file, line))
		{
			ss_line << line;
			int col=0;
			while (ss_line >> value)
			{
				if (col==0)
				{ 	LOt0.push_back(value);
			       	}
				else
				{
					PLO[row].push_back(value);

				}
				col++;
			}
			ss_line.clear();
			row++;

	
		}
	}

		else
			printf("phase file not open \n");
	
	
	phase_file.close();	
		
	return 0;
}
