#include "routines.h"
//read frequency file
int read_frequency( ifstream& data, double *phi0, double *fLO)
{
	if (data.is_open())
	{
		cout<< "file fasi e frequenze aperto" <<endl;
		double e;
		string line;
		stringstream ss_line;
        	int ind = 0;
        	while (getline(data, line)) 
		{
			ss_line << line;
			int k=0;
			while ( ss_line >> e )
			{
				if (k % 2 == 0)
				phi0[ind] = e;
				else
				fLO[ind] = e;

				k++;
           	        	
			}
		ss_line.clear();
		 ind++;
        	}
		data.close();
    	}	
    return 0;

}
