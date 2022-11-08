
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
using namespace std;

// read_2byte_vect
// INPUT: input_file(bynary file to be read 2byte) 
// OUTPUT: v(vector of float) 
int read_char_vect(ifstream& input_file, vector<char> &v)
{
	
	if (input_file.is_open())
	{
		printf("Input file aperto \n");

		short a;
		
		while (input_file.read(reinterpret_cast<char*>(&a), sizeof(a)))
		{
			v.push_back(a);

		}
	}	
	
		else
		{
			printf("Input file non aperto \n");
		}
	return 0;
}



int main()
{

        ifstream Q1_file ("../TESTREAL_INPUT/TESTREALDATA_60SEC/stationQ_1",ios::binary);
	vector<char> v;
	read_char_vect(Q1_file, v);
	
	vector<float> sig;

	printf (" size of vector with char = %ld", sizeof(v[0])*v.size());
	for (int i=0; i<v.size(); i++)
	{
		float vf = float(v[i]);
		sig.push_back(vf);
		//printf("sig = %f \n", sig[i]);
	}
	printf(" size of vector with float = %ld", sizeof(sig[0])*sig.size());
	

}
