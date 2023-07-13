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

int cmplxData_packer(int nbits, vector< complex<int> > &sig, vector<unsigned int> &packed_data)
{	


	int sym_per_word = 32/nbits;
	int tot_words = ceil(2*sig.size()/sym_per_word);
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
                        if (ind % 2 == 0)
                        {
                                sample = real(sig[ind/2]);
                        }
                        else
                        {
                                sample = imag(sig[(ind-1)/2]);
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

                packed_data[wind] = static_cast<unsigned int>(word.to_ulong());

        }


	
	/*
	int sym_per_word = 32/nbits;
	bitset<32> word;
	bitset<16> sym;
	int tot_words = ceil(2*sig.size()/sym_per_word);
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
			sample = imag(sig[(ind-1)/2]);
		}
		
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
                        word[ si*nbits + l] = sym[l];
                }

		packed_data[wi] = static_cast<int>(word.to_ulong());
	}
	*/

	return 0;

}
