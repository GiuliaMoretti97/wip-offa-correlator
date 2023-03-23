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
	ifstream sbin ("../TESTUNPACKER/TESTUNPACKER2bit/stat1bin");
	ifstream sascii ("../TESTUNPACKER/TESTUNPACKER2bit/stat1ascii");
	*/		

	/*
	// TESTUNPACKER4bit
	num = 50000;	
	nsamples = num;
	nbits = 4;
	ifstream sbin ("../TESTUNPACKER/TESTUNPACKER4bit/stat1bin");
	ifstream sascii ("../TESTUNPACKER/TESTUNPACKER4bit/stat1ascii");
	*/	
	
	// TESTUNPACKER8bit
	num = 50000;	
	nsamples = num;
	nbits = 8;
	ifstream sbin ("../TESTUNPACKER/TESTUNPACKER8bit/stat1bin");
	ifstream sascii ("../TESTUNPACKER/TESTUNPACKER8bit/stat1ascii");

	vector<unsigned int> samples;
	read_32bit_packed(sbin, samples);
	vector<double> i;
	vector<double> q;
	read_signal(sascii, num, i, q);
	
	printf(" PRIMI CAMPIONI ASCII :\n");
	for (int ind=0; ind<8; ind++)
	{
		printf(" (%f, %f) \n", i[ind], q[ind]);
	}	
	
	printf("check bin size = %d \n", samples.size());
	printf("first element of samples  = %d \n", samples[0]);
	cout<< "first element of samples as bitset = " << bitset<32>(samples[0]) <<endl;

	// to be packed into 32bits word
	
	int sym_per_word = 32/nbits;
	bitset<32> word;
	bitset<16> sym;
	int wi;
	int si;
	double val;
	double sample;
	vector<double> isample;	
	vector<double> qsample;

	// unpack
	// ----------------------------------------------------------------------------------
	for (int ind=0; ind<2*nsamples; ind++)
	{
		sym.reset();
		
		// word 
		wi = ind/sym_per_word;
		
		// bit into sym
		si = ind%sym_per_word;
		
		word = bitset<32> (samples[wi]);
		
		for (int l=0; l<nbits; l++)
		{
			//sym[nbits-1-l] = word[31-si*nbits-l];
			sym[l] = word[si*nbits + l];
		}
		val = static_cast<double> (sym.to_ulong());
		if (val < pow(2.0,nbits-1)) 
		{
			sample = val;
		}
		else
		{
			//sample = (val + 1.0 - pow(2.0,nbits));
			sample = (val - pow(2.0,nbits));
		}
		
		if (ind<16)
		{
			cout << "sym = " << sym[0] <<sym[1] <<"		value = " << sym.to_ulong() <<"		RDEF sample = " << 2*sample+1 <<endl;
		}

		// i&q samples
		if (ind%2 == 0)
		{
			isample.push_back( 2*sample + 1);
		}
		else
		{
			qsample.push_back( 2*sample + 1);
		}
		
	}
	
	for (int ind=0; ind<nsamples; ind++)
	{
		if (isample[ind] - i[ind] != 0 || qsample[ind] - q[ind] != 0)
		{
			printf(" SBAGLIATOOOO ! \n");
			exit(0);
		}
		else
		{
			if (ind == nsamples-1)
			{
				printf(" ***** RIUSCITO! ***** \n");
			}
		}
	}

	
	// output
	ofstream myfile ("./myfile");
	for (int ind=0; ind<nsamples; ind++)
	{
		myfile << isample[ind] <<"	" <<qsample[ind] <<endl;
	}
		
	

	return 0;

}
