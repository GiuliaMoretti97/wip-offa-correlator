#include <iostream>
#include <cmath>
#include <fstream>
#include <string>
#include <cstring>
#include <sstream>
#include <vector>
#include <algorithm>
#include <omp.h>
#include <stdlib.h>
#include <bitset>
using namespace std;

// ---------- Read Functions 
int read_2byte_vect(ifstream& input_file, vector<int> &v);
int read_dynamics(ifstream& dynamics_file, vector<double> &dt0, vector<double> &d0, vector<double> &d1, vector<double> &d2);
int read_phase(ifstream& phase_file, vector<double> &LOt0, vector< vector<double> > &PLO);
//int read_polyphase_filter_matrix(ifstream& PF_data, vector<float> &Fvec);
int read_signal(ifstream& station_data, int num, vector<double> &i, vector<double> &q);
int read_32bit_packed(ifstream& input_file, vector<unsigned int> &v);
int read_vector( ifstream& data, vector<int> &v);
// ---------- Pack and Unpack utils
int IandQ_packer(int nbits, vector<int> &i, vector<int> &q, vector<unsigned int> &packed_samples); //32bit packer

