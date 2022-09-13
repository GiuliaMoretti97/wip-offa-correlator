#ifndef UTILS_H
#define UTILS_H


#include <iostream>
#include <cmath>
#include <fstream>
#include <string>
#include <cstring>
#include <sstream>
#include <vector>
#include <complex>
#include <algorithm>
#include <Eigen/Dense>
using Eigen::MatrixXf;
using Eigen::VectorXf;
using namespace std;


// read signal
int read_signal(ifstream& station_data, int num, vector<double> &i, vector<double> &q);

// read phi0 and fLO
int read_frequency(ifstream& frequency_data, vector<double> &PHI0, vector<double> &FLO);

//read matrix filtro polifase 



#endif 
