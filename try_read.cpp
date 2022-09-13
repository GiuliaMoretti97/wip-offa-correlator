
#include <iostream>
#include <cmath>
#include <fstream>
#include <string>
#include <cstring>
#include <sstream>
#include <vector>
#include <complex>
#include <algorithm>
#include <omp.h>
#include <chrono>
using namespace std;

// read_2byte_vect
// INPUT: input_file(bynary file to be read 2byte) 
// OUTPUT: v(vector of float) 
int try_read(ifstream& input_file, int from, int to,  vector<float> &v)
{
	
	if (input_file.is_open())
	{
		printf("Input file aperto \n");

		short a;
		float value;
		input_file.seekg(start);
		char *s = new char[to - start + 1];
		while (input_file.read(reinterpret_cast<char*>(&a), sizeof(a)))
		{
			value = float(a);
			v.push_back(value);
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
	ifstream file ("./TESTREALDATA/stationI_1");
	int from = 0;
	int to  = 10;
	vector<float> v;
	try_read(file, from, to, v);
	
	for (int i=0; i<v.size(); i++)
	{
		printf(" %f \n", v[i]);
	}


	return 0;
}

