#include "correlator_utils.h"

// packer of RDEF data  
// it takes a vector of complex samples of the signal
// it paks into 32bit words as I&Q...
// it retruns the packed data vector 
//
// INPUT: 
// 	int nbits
// 	vector< complex<int> > &sig
// OUTPUT:
// 	vector<int> &packed_data

int pack_function(int nbits, vector<unsigned int> &packed_data, vector<int> &sig)
{	


	int sym_per_word = 32/nbits;
	int tot_words = ceil(sig.size()/sym_per_word);
	packed_data.resize(tot_words);

	omp_set_num_threads(nthreads);


	#pragma omp parallel for
        // PARALLEL
        for (int wind=0; wind<tot_words; wind++)
        {
                bitset<32> word;

                // fill the word
                int s0 = wind*sym_per_word;
                int sL = s0 + sym_per_word;
                int sample;
                for (int ind = s0; ind<sL; ind++)
                {
                        int si = ind%sym_per_word;

                        int sample;
			sample = sig[ind];

                        if (sample < 0)
                        {
				// to check this
                                sample = sample + pow(2,nbits) - 1.0;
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
                                word[ 31 - si*nbits - l] = sym[nbits-1-l];
                        }


                }

                packed_data[wind] = static_cast<unsigned int>(word.to_ulong());

        }


	
	return 0;

}
