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
#include <bitset>

using namespace std;


int unpack_data(int nbits, vector<unsigned int> &packed_samples, vector<int8_t> &unpacked_samples);

int Det3x3(vector<double> &M, double &Det);

int parabola_coefficients(vector<double> &y, vector<double> &x, double &a, double &b, double &c);

int FD_read(ifstream &file, string &FirstDate, vector<double> &time_stream, vector<double> &rho_stream, vector<double> &El_stream);
