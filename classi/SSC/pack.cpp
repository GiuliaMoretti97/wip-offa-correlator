#include <bitset> 
#include "correlator_utils.h"
#include "../../ReadFilesFunc/read_utils.h"

int sym_rate = 8000000; //[sps]
int secpc = 5;		//records per chunk

int main()
{
	//------------------------------------------------ reading input files --------------------------------------------------------------
	
	PATHS paths;
        ifstream input_path_file ("./input_path.txt");		//input temporanei
        read_input_path(input_path_file, paths);

        ifstream s1_file (paths.path_to_s1_file);
        ifstream s2_file (paths.path_to_s2_file);
        ifstream dyn_file (paths.path_to_dyn_file);

	ofstream out_pack ("./output_txt/out_pack.txt");
	
	//read_symbol_stream
	vector<int> s1;
	read_2byte_vect(s1_file, s1);

	// s1 and s2 are vectors of int of unpacked samples
	
	// to be packed into 32bits word
	int nsamples = s1.size();
	int nbits = 3;
	int sym_per_word = 32/nbits;
	bitset<32> word;
	vector<int> s2comp;
	vector<int> comp2uns;
	s2comp.resize(nsamples);
	comp2uns.resize(nsamples);

	for (int ind=0; ind<nsamples; ind++)
	{
		s2comp[ind] = (s1[ind]-1)/2;

		if (s2comp[ind] < pow(2,nbits-1))
		{
			comp2uns[ind] = s2comp[ind];
		}
		else
		{
			comp2uns[ind] = s2comp[ind] + pow(2,nbits);
		}

	}
	
	for (int ind=0; ind<50; ind++)
	{
		out_pack << s1[ind] <<"		" << s2comp[ind] <<"		" <<comp2uns[ind] <<endl;
	}
					
	

	return 0;

}
