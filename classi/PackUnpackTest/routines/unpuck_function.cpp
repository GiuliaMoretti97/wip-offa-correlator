#include "utils.h"
#include "../../ReadFilesFunc/read_utils.h"

int unpack_function(int nbits, vector<unsigned int> &packed_samples, vector< complex<int> > &unpacked_samples)
{
	// ---------------------------------------------------------------------------------------------------------------------------------------
	
	int tot_words = packed_samples.size();
	int sym_per_word = 32/nbits;
	int tot_sym = tot_words*sym_per_word;
	
	vector<int> isample;	
	vector<int> qsample;
	isample.resize(tot_sym/2);
	qsample.resize(tot_sym/2);	
	unpacked_samples.resize(tot_sym/2);	
	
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
                                sym[l] = word[ si*nbits + l];
                        }
			sample = static_cast<double>(sym.to_ulong());

			if (sample >= pow(2,nbits-1))
			{
				sample = sample - pow(2,nbits);
			}

			// i&q samples
			if (ind%2 == 0)
			{
				//isample[ind/2] = int( 2*sample + 1);
				isample[ind/2] = int(sample);
			}
			else
			{
				//qsample[(ind-1)/2] = int( 2*sample + 1);
				qsample[(ind-1)/2] = int(sample);
			}

		}
	}

	#pragma omp parallel for
	for (int ind=0; ind<unpacked_samples.size(); ind++)
	{
		unpacked_samples[ind] = complex<int> (isample[ind], qsample[ind]);
	}

	return 0;

}
