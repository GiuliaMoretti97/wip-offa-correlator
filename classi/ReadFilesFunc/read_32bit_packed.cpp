#include "read_utils.h"

int read_32bit_packed(ifstream& input_file, vector<unsigned int> &v)
{

        if (input_file.is_open())
        {

                uint32_t a;
		unsigned int int_a;
                while (input_file.read(reinterpret_cast<char*>(&a), sizeof(a)))
                {	
			int_a = static_cast<int>(a);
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
