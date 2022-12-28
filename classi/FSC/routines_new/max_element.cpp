#include "module_FSC.h"
int max_element(vector<float> &v, float &max, int &max_ind)
{
        max = v[0];
        //printf("******%d", (int)v.size());
        for (int i=1; i<v.size(); i++)
        {
                if ( v[i] > max)
                {
                        max = v[i];
                        max_ind = i;
                }
        }
        return 0;
}

