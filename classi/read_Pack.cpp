#include <iostream>
#include <cmath>
#include <fstream>
#include <string>
#include <cstring>
#include <sstream>
#include <vector>
#include <complex>
#include <algorithm>
#include <ctime>
#include <omp.h>
#include <chrono>
#include <stdlib.h>
using namespace std;
#include <bitset> 
#include "./ReadFilesFunc/read_utils.h"

int pack(int nbits, vector<int> &i, vector<int> &q, vector<unsigned int> &packed_samples)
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

int main()
{
	int nbits = 3;
	ifstream i1_file ("./../TESTREAL_INPUT/TESTREALDATA_60SEC/stationI_1");
	ifstream q1_file ("./../TESTREAL_INPUT/TESTREALDATA_60SEC/stationQ_1");
	
	// read signal
	vector<int> i1;
	vector<int> q1;
	read_2byte_vect(i1_file, i1);
	read_2byte_vect(q1_file, q1);
	
	printf(" Signal 1 samples: \n");
	for (int ind=0; ind<10; ind++)
	{
		printf(" (%d, %d) \n ", i1[ind], q1[ind]);
	}
	
	// pack signal
	vector<unsigned int> s1_packed;
	pack(nbits, i1, q1, s1_packed);

	printf("s1 packed size = %d \n", s1_packed.size());

	// write binary file
	fstream s1_bin ("./../TESTREAL_INPUT/TESTREALDATA_60SEC/s1.bin", ios::out | ios::binary);
	s1_bin.write((char*)&s1_packed[0], s1_packed.size()*sizeof(uint32_t) );

	ifstream s1_input ("./../TESTREAL_INPUT/TESTREALDATA_60SEC/s1.bin", ios::out | ios::binary);	
	
	// read again
	vector<unsigned int> packed_check;
	read_32bit_packed(s1_input, packed_check);
	printf("s1 packed check size = %d \n", packed_check.size());	
	
	for (int ind=0; ind<s1_packed.size(); ind++)
	{
		if ( s1_packed[ind] != packed_check[ind])
		{
			printf(" HAI SBAGLIATO !");
			exit(0);
		}
	}
	
	return 0;	
	
}
