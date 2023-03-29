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
#include "../ReadFilesFunc/read_utils.h"


int main()
{
	//------------------------------------------------ reading input files --------------------------------------------------------------
	
	
	
			
	int num;
	int nsamples;
	int nbits;

	/*	
	// TESTUNPACKER2bit		
	num = 8000000;	
	nsamples = num;
	nbits = 2;
	ifstream sbin ("../../TESTUNPACKER/TESTUNPACKER2bit/stat1bin");
	ifstream sascii ("../../TESTUNPACKER/TESTUNPACKER2bit/stat1ascii");
	*/

	/*	
	// TESTUNPACKER4bit
	num = 50000;	
	nsamples = num;
	nbits = 4;
	ifstream sbin ("../../TESTUNPACKER/TESTUNPACKER4bit/stat1bin");
	ifstream sascii ("../../TESTUNPACKER/TESTUNPACKER4bit/stat1ascii");
	*/	
	
	
	// TESTUNPACKER8bit
	num = 50000;	
	nsamples = num;
	nbits = 8;
	ifstream sbin ("../../TESTUNPACKER/TESTUNPACKER8bit/stat1bin");
	ifstream sascii ("../../TESTUNPACKER/TESTUNPACKER8bit/stat1ascii");
	

	vector<unsigned int> samples;
	read_32bit_packed(sbin, samples);
	
	vector<double> i;
	vector<double> q;
	read_signal(sascii, num, i, q);

	vector<double> iq;
	vector<double> comp2_iq;
	// reasset 
	for (int ind=0; ind<num; ind++)
	{
		i[ind] = (i[ind] - 1)/2;
		q[ind] = (q[ind] - 1)/2;
		iq.push_back(i[ind]);
		iq.push_back(q[ind]);

	}
	
	for (int ind=0; ind<2*num; ind++)
	{
		if ( iq[ind] >=0)
		{
			comp2_iq.push_back( iq[ind] );
		}
		else
		{
			comp2_iq.push_back( iq[ind] + pow(2,nbits) );
		}	
	}
	
	printf("CHECK: \n");
	for (int ind = 0; ind<10; ind++)
	{
		printf(" iq =  %f  , comp2 = %f \n", iq[ind], comp2_iq[ind]);
	}


	int tot = i.size() + q.size();
	int tot_bits = nbits*tot;
	int tot_words = ceil(tot_bits/32);
	int sym_per_word = 32/nbits;
	
	printf(" quant. bits = %d \n", nbits);	
	printf(" TOT num campioni I+Q = %d \n", tot);
	printf(" TOT num bits necessari = %d \n", tot_bits);
	printf(" TOT num parole necessarie = %d \n", tot_words);
	printf(" sym_per_word = %d \n ", sym_per_word);
		
	vector<unsigned int> packed_samples;
	packed_samples.resize(tot_words);

	// pack
	// ----------------------------------------------------------------------------------
		
	omp_set_num_threads(16);
	
	//bitset<32> word;
	//bitset<16> sym;
	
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
				sample = i[ind/2];
			}
			else
			{
				sample = q[(ind-1)/2];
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



	/*	
	for (int ind=0; ind<2*nsamples; ind++)
	{
		
		// word 
		int wi = ind/sym_per_word;
		
		// bit into sym
		int si = ind%sym_per_word;
		
		int sample;
		// sample to be converted into bitset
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
	*/


	#pragma omp parallel for
	for (int ind=0; ind<packed_samples.size(); ind++)
	{
		if ( packed_samples[ind] != samples[ind])
		{
			printf(" SBAGLIATOOO ! \n");
		}
		else
		{
			if (ind == packed_samples.size() -1)
			{
				printf(" ***** IMAPACCHETTAMENTO RIUSCITO ! ***** \n");
			}
		}
	}
		
	return 0;

}
