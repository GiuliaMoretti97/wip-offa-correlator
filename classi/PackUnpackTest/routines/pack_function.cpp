#include "utils.h"
#include "../../ReadFilesFunc/read_utils.h"

int pack_function(int nbits, vector<unsigned int> &packed_samples, vector< complex<int> >  &unpacked_samples)
{
	int sym_per_word = 32/nbits;
	int nsamples = unpacked_samples.size();
	int tot_words = ceil(2*nsamples/sym_per_word);
	packed_samples.resize(tot_words);
	
	// pack
	// ----------------------------------------------------------------------------------
		
	omp_set_num_threads(16);
	#pragma omp parallel for	
	// PARALLEL 
	for (int wind=0; wind<tot_words; wind++)
	{
		bitset<32> word;
		
		// fill the word
		int s0 = wind*sym_per_word;
		int sL = s0 + sym_per_word;
		
		for (int ind = s0; ind<sL; ind++)
		{
			int sample;
			int si = ind%sym_per_word;

			if (ind % 2 == 0)
			{
				sample = real(unpacked_samples[ind/2]);
			}
			else
			{
				sample = imag(unpacked_samples[(ind-1)/2]);
			}
			
			if (sample < 0)
			{
				sample = sample + pow(2,nbits);
			}
			
			bitset<16> sym;
			// decimale to bin
			sym.reset();
			int op = 0;
			while (op < nbits)
			{
				int res = sample % 2;
		     		sample = sample/2;
				sym[op] = res;
				op++;
			}	
		
			
			for (int l=0; l<nbits; l++)
			{	
				word[ si*nbits + l] = sym[l];
			}
		

		}

		packed_samples[wind] = static_cast<unsigned int>(word.to_ulong());
	
	}

	
	return 0;

}
