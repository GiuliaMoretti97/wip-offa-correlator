#include "read_utils.h"

int read_vector( ifstream& data, vector<int> &v)
{
	if (data.is_open())
	{
		cout<< "file aperto" <<endl;
		double e;
		string line;
		stringstream ss_line;
        	int i = 0;
        	while (getline(data, line)) 
		{
			ss_line << line;
			while ( ss_line >> e )
			{
           	        	v.push_back( int(e) );
			}
			ss_line.clear();
		 	i++;
        	}
    	}	
    	return 0;

}
