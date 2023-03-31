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

	int nbits = 2;
	string path_to_i = "../../TESTREAL_INPUT/TESTREALDATA_60SEC/stationI_2";
	string path_to_q = "../../TESTREAL_INPUT/TESTREALDATA_60SEC/stationQ_2";
	string path_to_sig = "../../TESTREAL_INPUT/TESTREALDATA_60SEC/s2.bin";
	
	// ---------------------------------------------------------------------------------------------------
	
	ifstream i_file (path_to_i);
	ifstream q_file (path_to_q);
	
	// read signal
	vector<int> i;
	vector<int> q;
	read_2byte_vect(i_file, i);
	read_2byte_vect(q_file, q);
	
	printf(" Signal samples check: \n");
	for (int ind=0; ind<10; ind++)
	{
		printf(" (%d, %d) \n ", i[ind], q[ind]);
	}
	
	for (int ind=0; ind<i.size(); ind++)
	{
		i[ind] = (i[ind]-1)/2;
		q[ind] = (q[ind]-1)/2;
	}

	// pack signal
	vector<unsigned int> s_packed;
	IandQ_packer(nbits, i, q, s_packed);

	printf("s packed size = %d \n", s_packed.size());

	// write binary file
	fstream s_bin (path_to_sig, ios::out | ios::binary);
	s_bin.write((char*)&s_packed[0], s_packed.size()*sizeof(uint32_t) );

	ifstream s_input (path_to_sig, ios::out | ios::binary);	
	
	// read again
	vector<unsigned int> packed_check;
	read_32bit_packed(s_input, packed_check);
	printf("s packed check size = %d \n", packed_check.size());	
	
	for (int ind=0; ind<s_packed.size(); ind++)
	{
		if ( s_packed[ind] != packed_check[ind])
		{
			printf(" HAI SBAGLIATO !");
			exit(0);
		}
	}
	

	return 0;	
	
}
