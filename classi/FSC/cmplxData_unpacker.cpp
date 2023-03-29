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


int cmplxData_unpacker(int nbits, vector<int> &packed_sig, vector< complex<float> > &sig )
{
	int sym_per_word = 32/nbits;
	int nsyms = packed_sig.size()*sym_per_word;

	int tot_words = ceil(packed_sig.size());

	sig.resize(nsyms/2);


	omp_set_num_threads(16);
        	
	vector<float> isig;
	vector<float> qsig;
	isig.resize(nsyms/2);
	qsig.resize(nsyms/2);
		
	#pragma omp parallel for
	for (int wind=0; wind<tot_words; wind++)
        {
               	bitset<32> word;
               	word = bitset<32> (packed_signal[wind]);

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
                               	isig[ind/2] = (sample);
                        }
			else
                        {
                                qsig[(ind-1)/2] = (sample);
                        }
		}
        }
		
	for (int ind=0; ind<sig.size(); ind++)
	{			
		sig[ind] = complex<float> (isig[ind], qsig[ind]);
	}
			
	/*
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
	*/
		
	return 0;

}
