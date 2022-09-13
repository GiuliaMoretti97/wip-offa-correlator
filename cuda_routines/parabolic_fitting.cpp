#include "routines.h"

//Determinant 3nt Determinant( MatrixXf A, double &Det )
int Determinant( vector<float> &M, float &Det )
{
	float detM11= M[4]*M[8]-M[5]*M[7];
	float detM12= M[3]*M[8]-M[5]*M[6];
	float detM13= M[3]*M[7]-M[4]*M[6];

	Det = M[0]*detM11 - M[1]*detM12 + M[2]*detM13;
	
	cout << "det = " << Det <<"\n";

	return 0;
}

//parabolic interpolation
int parabolic_fitting(vector<float> &cc, vector<int> &t, float &max_value, float &max_time)
{	
	vector<float> A;
       	vector<float> B;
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

	A[0]=float(n);
        for (int j=0; j<n; j++)
        {
        	A[1] += (float)t[j];
        	A[2] += (float)t[j]*t[j];
        	A[5] += (float)t[j]*t[j]*t[j];
        	A[8] += (float)t[j]*t[j]*t[j]*t[j];
        	B[0] += cc[j];
        	B[1] += cc[j]*(float)t[j];
        	B[2] += cc[j]*(float)t[j]*t[j];
        }
	A[3] = A[1];
	A[4] = A[2];
	A[6] = A[2];
	A[7] = A[5];
	
	vector<float> A1, A2, A3;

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

	float dA, dA1, dA2, dA3;
	Determinant(A, dA);
	Determinant(A1, dA1);
	Determinant(A2, dA2);
	Determinant(A3, dA3);

	float c = dA1/dA;
	float b = dA2/dA;
	float a = dA3/dA;

	max_time = -b/(2*a);
	max_value = a*max_time*max_time + b*max_time + c;

	return 0;
}
