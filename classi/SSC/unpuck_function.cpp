// TO CHECK
#include "utils.h"
#include "../../ReadFilesFunc/read_utils.h"

int unpack_function(int nbits, vector<unsigned int> &packed_samples, vector<int> &unpacked_samples)
{
	// ---------------------------------------------------------------------------------------------------------------------------------------
	
	int tot_words = packed_samples.size();
	int sym_per_word = 32/nbits;
	int tot_sym = tot_words*sym_per_word;
	
	unpacked_samples.resize(tot_sym);	
	
	omp_set_num_threads(16);
	#pragma omp parallel for	
	for (int wind=0; wind<tot_words; wind++)
	{
		bitset<32> word;
		word = bitset<32> (packed_samples[wind]);

		// fill the word
                int s0 = wind*sym_per_word;
                int sL = s0 + sym_per_word;

		for (int ind = s0; ind<sL; ind++)
		{
			int si = ind%sym_per_word;
			double sample;
			bitset<16> sym;
                        
			for (int l=0; l<nbits; l++)
                        {
                                // inverse
				sym[nbit-1-l]=word[31-si*nbit-l];
				//sym[l] = word[ si*nbits + l];
                        }
			sample = static_cast<double>(sym.to_ulong());

			if (sample >= pow(2,nbits-1))
			{
				//sample = sample - pow(2,nbits);
				sample = sample + 1.0  - pow(2,nbits);
			}

			unpacked_samples[ind] = int(sample);
		}
	}

	return 0;

}
