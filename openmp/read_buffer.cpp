#include <iostream>
#include <cmath>
#include <fstream>
#include <string>
#include <cstring>
#include <sstream>
#include <vector>
#include <algorithm>
#include <ctime>
#include <omp.h>
using namespace std;

//contenuto:
// read_2byte_vect

// read_2byte_vect
// INPUT: input_file(bynary file to be read 2byte) start=initial index, end=final index 
// OUTPUT: v(vector of float) 
// it reads samples from start to end for a total of (end-start+1) samples
int read_2byte_vect(ifstream& input_file, int start, int end, vector<float> &v)
{
	
	if (input_file.is_open())
	{
		printf("Input file aperto \n");

		short a;
		float value;
		int count = 0;
		while (input_file.read(reinterpret_cast<char*>(&a), sizeof(a)))
		{
			if (count >= start && count <= end)
			{	
				value = float(a);
				v.push_back(value);
			}

			count++;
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
	ifstream input_file ("../TESTREAL_INPUT/TESTREALDATA_60SEC/stationI_1");
	int start=15;
	int end=20;
	vector<float> v;
	read_2byte_vect(input_file, start, end, v);
	
	
	printf("v = \n");
	for (int i=0; i< v.size(); i++)
	{
		printf(" %f \n", v[i]);
	}
}
