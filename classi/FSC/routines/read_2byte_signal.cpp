#include "module_FSC.h"
// read_2byte_vect
// INPUT: input_file(bynary file to be read 2byte)
// OUTPUT: v(vector of float)
int read_2byte_vect(ifstream& input_file, vector<char> &v)
{

        if (input_file.is_open())
        {
                printf("Input file aperto \n");

                short a;
                while (input_file.read(reinterpret_cast<char*>(&a), sizeof(a)))
                {
                        v.push_back(a);
                }
        }
                else
                {
                        printf("Input file non aperto \n");
                }
        return 0;
}

