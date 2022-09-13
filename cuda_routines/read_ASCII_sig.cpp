#include "routines.h"
//read station signals
int read_ASCII_sig( ifstream& data, float *i, float *q)
{
	if (data.is_open())
	{
		cout<< "file aperto" <<endl;
		float e;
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
				i[ind] = e/2;
				else
				q[ind] = e/2;

				k++;
           	        	
			}
		ss_line.clear();
		 ind++;
        	}
		data.close();
    	}	
    return 0;

}
