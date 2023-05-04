#include "aux_utils.h"       

int FD_read(ifstream &file, string &FirstDate, vector<double> &time_stream, vector<double> &rho_stream, vector<double> &El_stream)
{

	// READING RHO and EL
        
	int l;
        int c;
        double value;
        string line;
        stringstream ss_line;
        vector<string> mystrings;
        l = 0;
        if (file.is_open())
	{
		printf("FD file open\n");
		
		while (getline(file,line))
        	{
                	l++;
                	if (l>14)
                	{

                        	// save time
                        	time_stream.push_back( double(l-15)*0.1 );

                        	// save the string
                        	mystrings.push_back(line);
                        	if (l == 15)
                        	{
                                	// save only first date
                                	for (int i=0; i<24; i++)
                                	{
                                        	FirstDate.push_back(mystrings[0].at(i));
                                	}
                        	}
                        	mystrings[l-15].erase(0,23);
                        	ss_line << mystrings[l-15];
                        	c = 0;
                        	while (ss_line >> value)
                        	{
					// c0 rho
                                	if ( c == 0 )
                                	{
                                        	rho_stream.push_back(value);
                                	}
					// c3 Elevation
                                	if ( c == 3 )
                                	{
                                        	El_stream.push_back(value);
                                	}
                                	c++;

                        	}	
                        	ss_line.clear();

                	}

		}
	}
	else
	{
		printf("ERROR opening FD file\n");
	}


	return 0;
}

