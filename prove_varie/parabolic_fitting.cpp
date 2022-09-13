#include <iostream>
#include <Eigen/Dense>
#include <cmath>
#include <vector>
#include <string>

using Eigen::MatrixXf;
using Eigen::VectorXf;
using namespace std;

// inputs: vectros (x and y) --> time (units) and correlation coefficients
// output: a,b,c for parabolic fitting equations 

//calcolo del determinante di una matrice 3*3
int Determinant( MatrixXf A, double &Det )
//calcolo del determinante
{
double detA11= A(1,1)*A(2,2)-A(1,2)*A(2,1);
double detA12= A(1,0)*A(2,2)-A(1,2)*A(2,0);
double detA13= A(1,0)*A(2,1)-A(1,1)*A(2,0);
Det = A(0,0)*detA11 - A(0,1)*detA12 + A(0,2)*detA13;
cout << "det = " << Det <<"\n";
return 0;
}

// y = ax^2 + bx + c
// t = time
// cc = correlation coefficient 
//fitting parabilico di dati 
int parabolic_fitting(vector<double> cc, vector<double> t, double max_value, double max_time)
{
int n=t.size();
MatrixXf A =  MatrixXf::Zero(3,3);
VectorXf B =  VectorXf::Zero(3);
A(0,0)=n;
	for (int j=0; j<n; j++)
	{
	A(0,1) = A(0,1) + t[j];
	A(0,2) = A(0,2) + pow(t[j],2);
	A(1,2) = A(1,2) + pow(t[j],3);
	A(2,2) = A(2,2) + pow(t[j],4);
	B(0) = B(0) + cc[j];
	B(1) = B(1)+ cc[j]*t[j];
	B(2) = B(2) + cc[j]*pow(t[j],2);
	}
A(1,0) = A(0,1);
A(1,1) = A(0,2);
A(2,0) = A(0,2);
A(2,1) = A(1,2);
MatrixXf A1(3,3);
MatrixXf A2(3,3);
MatrixXf A3(3,3);
A1 = A;
A2 = A;
A3 = A;

	for (int j=0; j<3; j++)
	{
	A1(j,0)= B(j);
	A2(j,1)= B(j);
	A3(j,2)= B(j);
	}

double dA, dA1, dA2, dA3;
Determinant(A, dA); 
Determinant(A1, dA1);
Determinant(A2, dA2);
Determinant(A3, dA3);

double c = dA1/dA;
double b = dA2/dA;
double a = dA3/dA;

max_time = -b/(2*a);
max_value = a*pow(max_time,2) + b*max_time + c;


return 0;
}
