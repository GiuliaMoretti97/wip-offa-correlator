//#include "module_SSC.h"
#include "correlator_utils.h"

int read_dynamics(ifstream& dynamics_file, vector<double> &dt0, vector<double> &d0, vector<double> &d1, vector<double> &d2)
{
        if (dynamics_file.is_open())
        {
                printf("dynamics file aperto \n");

                string line;
                double value;
                stringstream ss_line;
                int row = 0;
                while (getline(dynamics_file,line))
                {
                        ss_line << line;
                        int k=0;
                        while (ss_line >> value)
                        {
                                if ( k == 0 )
                                { dt0.push_back(value);}
                                if ( k == 1 )
                                { d0.push_back(value); }
                                if ( k == 2 )
                                { d1.push_back(value); }
                                if ( k == 3 )
                                { d2.push_back(value); }
                        	k++;

                        }

                row++;
		ss_line.clear();
                }
        }
        else
        {
                printf("dynamics file NON aperto \n");
        }

	dynamics_file.close();
	
	return 0;
}
