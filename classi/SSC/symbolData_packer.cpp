// TO CHECK

#include "utils.h" 
#include "module_SSC.h"

// packer of SSEF data  
// it takes a vector of samples of the signal
// it paks into 32bit words
// it retruns the packed data vector 
//
// INPUT: 
// 	int nbits
// 	vector<int> &sig
// OUTPUT:
// 	vector<int> &packed_data

int symbolData_packer(int nbits, vector<int> &sig, vector<int> &packed_data)
{

	int sym_per_word = 32/nbits;
	bitset<32> word;
	bitset<16> sym;
	int tot_bits = nbits*sig.size();
	int tot_words = ceil(tot_bits/32);
	packed_data.resize(tot_words);

	int wi;
	int si;

	// pack
	// ----------------------------------------------------------------------------------
	
	// record cycle
	for (int ind=0; ind<sig.size(); ind++)
	{
		
		// word
                wi = ind/sym_per_word;

                // bit into sym
                si = ind%sym_per_word;
		
		int sample;
		sample = sig[ind];
		
		// 2complement
                if ( sample < 0)
                {
                        sample +=  pow(2,nbits);
                }
		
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
                        // to check
			//word[ si*nbits + l] = sym[l];
			word[31-si*nbit-l] = sym[nbit-1-l];
                }

		packed_data[wi] = static_cast<int>(word.to_ulong());
	}
		
	return 0;

}
