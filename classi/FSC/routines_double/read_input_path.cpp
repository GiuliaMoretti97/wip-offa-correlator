//#include "module_FSC.h"
#include "correlator_utils.h"

int read_input_path (ifstream& input_paths, PATHS &paths)
{
	if (input_paths.is_open())
        {
                printf("input path file aperto \n");

                string line;
		vector<string> tot_lines;
                int row = 0;
                while (getline(input_paths, line))
                {
			tot_lines.push_back(line);
			row++;
		}	

		for (int i=0; i<7; i++)
		{
			cout << tot_lines[i] <<endl;
		}
			
			paths.path_to_i1_file = tot_lines[0];
			paths.path_to_q1_file = tot_lines[1];
			paths.path_to_i2_file = tot_lines[2];
			paths.path_to_q2_file = tot_lines[3];
			paths.path_to_dyn_file = tot_lines[4];
			paths.path_to_phi1_file = tot_lines[5];
			paths.path_to_phi2_file = tot_lines[6];
			paths.path_to_pf_file = tot_lines[7];


		
	}

	input_paths.close();

	return 0;


}
