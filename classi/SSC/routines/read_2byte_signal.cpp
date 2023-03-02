//#include "module_SSC.h"
#include "correlator_utils.h"

// read_2byte_vect
// INPUT
// ifstream& input_file		input_file(bynary file to be read 2byte)
// OUTPUT
// vector<int> &v		vector of 2byte values 

int read_2byte_vect(ifstream& input_file, vector<int> &v)
{

        if (input_file.is_open())
        {
                printf("Input file aperto \n");

                short a;
		int int_a;
                while (input_file.read(reinterpret_cast<char*>(&a), sizeof(a)))
                {	
			int_a = int(a);
                        v.push_back(int_a);
                }
        }
                else
                {
                        printf("Input file non aperto \n");
                }

	input_file.close();

        return 0;
}

