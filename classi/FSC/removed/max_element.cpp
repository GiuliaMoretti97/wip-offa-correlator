#include "module_FSC.h"

int max_element(vector<float> &v, double &max, int &max_ind)
{
        max = double(v[0]);
        
	for (int i=1; i<v.size(); i++)
        {
                if ( double(v[i]) > max )
                {
                        max = double(v[i]);
                        max_ind = i;
                }
        }
        
	return 0;
}

