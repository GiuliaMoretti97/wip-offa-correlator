// 
#include "aux_utils.h"
//#include "correlator_utils.h"

int unpack_data(int nbits, vector<unsigned int> &packed_samples, vector<int8_t> &unpacked_samples)
{
	// ---------------------------------------------------------------------------------------------------------------------------------------
	
	int tot_words = packed_samples.size();
	int sym_per_word = 32/nbits;
	int tot_sym = tot_words*sym_per_word;
	unpacked_samples.resize(tot_sym);
	
	//int nthreads = 16;	
	//omp_set_num_threads(nthreads);
	//#pragma omp parallel for	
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
                                sym[l] = word[ si*nbits + l];
                        }
			sample = static_cast<double>(sym.to_ulong());

			if (sample >= pow(2,nbits-1))
			{
				sample = sample - pow(2,nbits);
			}
			
			unpacked_samples[ind] = int8_t(sample);
	
		}
	}

	return 0;

}
