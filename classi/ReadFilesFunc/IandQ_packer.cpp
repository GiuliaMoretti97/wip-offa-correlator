#include "read_utils.h"

int IandQ_packer(int nbits, vector<int> &i, vector<int> &q, vector<unsigned int> &packed_samples)
{
		
	vector<int> iq;
	for (int ind=0; ind<i.size(); ind++)
	{
		iq.push_back(i[ind]);
		iq.push_back(q[ind]);
	}

	int tot_sample = iq.size();
	int sym_per_word = 32/nbits;
	int tot_words = ceil(tot_sample/sym_per_word);

	packed_samples.resize(tot_words);
	bitset<32> word;
	bitset<16> sym;
	
	for (int ind=0; ind<tot_sample; ind++)
	{
		
		int wi = ind/sym_per_word;
		
		int si = ind%sym_per_word;
		
		int sample;
		if ( iq[ind] >= 0)
		{
			sample = int(iq[ind]);
		}
		else
		{
			sample = int(iq[ind] + pow(2,nbits));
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

		packed_samples[wi] = static_cast<int>(word.to_ulong());
	}

	return 0;
}


