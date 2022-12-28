#include "module_FSC.h"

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
        Det3x3(A, dA);       
	Det3x3(A1, dA1);
        Det3x3(A2, dA2);
        Det3x3(A3, dA3);

        float c = dA1/dA;
        float b = dA2/dA;
        float a = dA3/dA;

        max_time = -b/(2*a);
        max_value = a*max_time*max_time + b*max_time + c;

	return 0;

}
