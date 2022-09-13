#include "giulia_module.h"
//read dynamics file
int read_dynamics(ifstream& dynamics_data, double *dyn_a, double *dyn_b, double *dyn_c)
{
	if (dynamics_data.is_open())
	{
	cout<<"\n dynamics file aperto \n ";
	string line;
	double value;
	stringstream ss_line;
	int row = 0;
		while (getline(dynamics_data,line))
		{
			ss_line << line;
			int k=0;
			while (ss_line >> value)
			{
				if ( k == 0 )
				{ dyn_a[row]= value; }
				if ( k == 1 )
				{ dyn_b[row]= value; }
				if ( k == 2 )
				{ dyn_c[row]= value; }
				k++;
			}
			ss_line.clear();

		row++;
		}	

	}
return 0;
}
