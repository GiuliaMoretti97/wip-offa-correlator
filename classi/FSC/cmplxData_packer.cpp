#include "utils.h" 
#include "module_FSC.h"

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

int cmplxData_packer(int nbits, vector< complex<int> > &sig, vector<int> &packed_data)
{

	int sym_per_word = 32/nbits;
	bitset<32> word;
	bitset<16> sym;
	int tot_bits = nbits*2*sig.size();
	int tot_words = ceil(tot_bits/32);
	packed_data.resize(tot_words);

	int wi;
	int si;

	// pack
	// ----------------------------------------------------------------------------------
	
	// record cycle
	for (int ind=0; ind<2*sig.size(); ind++)
	{
		
		// word
                wi = ind/sym_per_word;

                // bit into sym
                si = ind%sym_per_word;
		
		int sample;
		// real
		if ( ind % 2 == 0)
		{
			sample = real(sig[ind/2]);
		}
		// imag
		else
		{
			sample = imag(sig[(ind-1)/2];
		}
		
		// 2complement
                if ( sample < 0)
                {
                        sample +=  pow(2,nbits));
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
                        word[ si*nbits + l] = sym[l];
                }

		packed_data[wi] = static_cast<int>(word.to_ulong());
	}
		
	return 0;

}
