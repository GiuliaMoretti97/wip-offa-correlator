/*
#pragma once
#include <iostream>
#include <fstream>
#include <string>
#include <cstring>
#include <sstream>
#include <algorithm>
#include <ctime>
#include <omp.h>
#include <chrono>
#include <stdlib.h>
#include <bitset>
#include <complex>
*/
#include <cmath>
#include <vector>

using namespace std;

 
inline int Det3x3(vector<double> &M, double &Det){
    //Determinant 3nt Determinant( vector 3x3 = 9, Det )
    //INPUT
    // vector<float> &M	reference to M matrix (3x3) written as a 9 element vector [00,01,02,10,11,12,20,21,22]
    //OUTPUT
    // float &Det`		determinant 

    double detM11= M[4]*M[8]-M[5]*M[7];
    double detM12= M[3]*M[8]-M[5]*M[6];
    double detM13= M[3]*M[7]-M[4]*M[6];

    Det = M[0]*detM11 - M[1]*detM12 + M[2]*detM13;


    return 0;
}


