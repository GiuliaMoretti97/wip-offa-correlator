#include "correlator_utils.h"
#include "aux_utils.h"

//Parabolic fitting 
//y = ax^2 + bx +c
//
//INPUT:
// 	vector<float> &cc	reference to the vector of value to be fitted (y)
// 	vector<int> &t		reference to a vector of int time indeces (x)
//OUTPUT:
// 	float &max_value	value of the y coordinate of the vertex of the parabola
// 	float &max_time		value of the x coordinate of the vertex of the parabola



int parabolic_fitting(vector<double> &cc, vector<int> &t, double &max_value, double &max_time)
{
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
                B[0] += cc[j];
                B[1] += cc[j]*(double)t[j];
                B[2] += cc[j]*(double)t[j]*t[j];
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

        double c = dA1/dA;
        double b = dA2/dA;
        double a = dA3/dA;

	//parabola vertex
        max_time = -b/(2*a);
        max_value = a*max_time*max_time + b*max_time + c;

	return 0;

}
