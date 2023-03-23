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
	
	
	int sym_per_word = 32/nbits;
	bitset<32> word;
	bitset<16> sym;
	int wi;
	int si;
	double val;
	double sample;

	// pack
	// ----------------------------------------------------------------------------------
	for (int ind=0; ind<nsamples; ind++)
	{
			
	}
	
	return 0;

}
