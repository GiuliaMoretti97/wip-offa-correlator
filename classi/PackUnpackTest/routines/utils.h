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

int unpack_function(int nbits, vector<unsigned int> &packed_samples, vector< complex<int> > &unpacked_samples);

int pack_function(int nbits, vector<unsigned int> &packed_samples, vector< complex<int> >  &unpacked_samples);
