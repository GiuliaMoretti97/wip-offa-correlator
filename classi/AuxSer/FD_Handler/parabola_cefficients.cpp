#include "utils.h"
#include "correlator_utils.h"

//Parabolic fitting 
//y = a(x-x0)^2 + b(x-x0) +c
//
//INPUT:
// vector<float> &y	reference to the vector of value to be fitted (y)
// vector<int> &x	reference to a vector of int time indeces (x)
//OUTPUT:
// double &a		quadratic coeff
// double &b		linear coeff
// double &c 		const coeff

int parabola_coefficients(vector<double> &y, vector<double> &x, double &a, double &b, double &c)
{
        
	vector<double> t;
	t.resize(x.size());
	for (int i=0; i<x.size(); i++)
	{
		t[i] = x[i] - x[0];
	}
	
	vector<double> A;
        vector<double> B;
        A.reserve(9);
        B.reserve(3);

        for (int i=0; i<9; i++)
        {
                A.push_back(0);
        }
        for (int i=0; i<3; i++)
        {
                B.push_back(0);
        }
	
	int n=t.size();

        A[0]=double(n);
        for (int j=0; j<n; j++)
        {
                A[1] += (double)t[j];
                A[2] += (double)t[j]*t[j];
                A[5] += (double)t[j]*t[j]*t[j];
                A[8] += (double)t[j]*t[j]*t[j]*t[j];
                B[0] += y[j];
                B[1] += y[j]*(double)t[j];
                B[2] += y[j]*(double)t[j]*t[j];
        }
        A[3] = A[1];
        A[4] = A[2];
        A[6] = A[2];
        A[7] = A[5];
	
	vector<double> A1, A2, A3;
        A1.resize(9);
        A2.resize(9);
        A3.resize(9);
        for (int j=0; j<9; j++)
        {
                A1[j]=A[j];
                A2[j]=A[j];
                A3[j]=A[j];
        }

        for (int j=0; j<3; j++)
        {
                A1[j*3+0]= B[j];
                A2[j*3+1]= B[j];
                A3[j*3+2]= B[j];
        }

        double dA, dA1, dA2, dA3;
        Det3x3(A, dA);       
	Det3x3(A1, dA1);
        Det3x3(A2, dA2);
        Det3x3(A3, dA3);

        c = dA1/dA;	//constant
        b = dA2/dA;	//linear
        a = dA3/dA;	//quadratic

	return 0;

}
