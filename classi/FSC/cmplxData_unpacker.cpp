#include "utils.h" 
#include "module_FSC.h"

// unpacker of RDEF data  
// it takes data from DataFlow
// it returns a vector of complex samples quantized 
// it makes +0.5 for symmetry  

//INPUT:
//	DataFlow &input_data_flow
//OUTPUT:
//	vector< complex<float> > &sig


int cmplxData_unpacker(DataFlow &input_data_flow, vector< complex<float> > &sig )
{
	int records = input_data_flow.chunk_header.nrecords;
	int nbits = input_data_flow.chunk_header.sample_size;

	int sym_per_word = 32/nbits;
	bitset<32> word;
	bitset<16> sym;
	
	int wi;
	int si;
	float val;
	float sample;
	vector<float> tot_samples;
	int tot;

	// unpack
	// ----------------------------------------------------------------------------------
	
	tot = 0;
	// record cycle
	for (int rec_ind=0; rec_ind<records; rec_ind++)
	{
		for (int ind=0; ind< 2*input_data_flow.records[rec_ind].header.nsamples; ind++)
		{
			sym.reset();

	                // word
                	wi = ind/sym_per_word;
			// bit into sym
                	si = ind%sym_per_word;

			word = bitset<32> (input_data_flow.records[rec_ind].data.samplesF[wi]);


			for (int l=0; l<nbits; l++)
			{
				//sym[nbits-1-l] = word[31-si*nbits-l];
				sym[l] = word[si*nbits + l];
			}

			val = static_cast<float> (sym.to_ulong());
			if (val < pow(2.0,nbits-1)) 
			{
				sample = val;
			}
			else
			{
				sample = (val - pow(2.0,nbits));
			}
				
			// i&q samples
			tot_samples.push_back(sample + 0.5);
			//tot_samples.push_back(2*sample + 1);
		
		}

		tot += 2*input_data_flow.records[rec_ind].header.nsamples;

	}
	
	sig.resize(tot/2);	
	for (int ind=0; ind<tot ; ind+=2)
	{
		sig[ind] = complex<float> ( tot_samples[ind], tot_samples[ind+1]);
	}
		
	return 0;

}
