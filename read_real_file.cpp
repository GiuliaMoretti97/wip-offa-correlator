#include <iostream>
#include <cmath>
#include <fstream>
#include <string>
#include <cstring>
#include <sstream>
#include <vector>
#include <complex>
#include <algorithm>
#include <omp.h>
#include <chrono>
using namespace std;

// read_2byte_vect
// INPUT: input_file(bynary file to be read 2byte) 
// OUTPUT: v(vector of float) 
int read_2byte_vect(ifstream& input_file, vector<float> &v)
{
	
	if (input_file.is_open())
	{
		printf("Input file aperto \n");

		short a;
		float value;
		while (input_file.read(reinterpret_cast<char*>(&a), sizeof(a)))
		{
			value = float(a);
			v.push_back(value);
		}
	}
		else
		{
			printf("Input file non aperto \n");
		}
	return 0;
}

// read_dynamics
// INPUT: dynamics_file
// OUTPUT: dt0(initial time), d0, d1, d2(dynamics coefficients)
int read_dynamics(ifstream& dynamics_file, vector<double> &dt0, vector<double> &d0, vector<double> &d1, vector<double> &d2)
{
	if (dynamics_file.is_open())
	{
		printf("dynamics file aperto \n");
	
		string line;
		double value;
		stringstream ss_line;
		int row = 0;
		while (getline(dynamics_file,line))
		{
			ss_line << line;
			int k=0;
			while (ss_line >> value)
			{
				if ( k == 0 )
				{ dt0.push_back(value);}
				if ( k == 1 )
				{ d0.push_back(value); }
				if ( k == 2 )
				{ d1.push_back(value); }
				if ( k == 3 )
				{ d2.push_back(value); }
				k++;
			}

		row++;

		}
	}
	else
	{
		printf("dynamics file NON aperto \n");
	}
	return 0;
}

//read_phase
//INPUT: phase_file
//OUTPUT: t0(initial time), f0, f1, f2, f3 (coefficients of phase)
int read_phase(ifstream& phase_file, vector<double> &ft0, vector<double> &f0, vector<double> &f1, vector<double> &f2, vector<double> &f3)
{
	if (phase_file.is_open())
	{
		printf("phase file aperto \n");
		string line;
		stringstream ss_line;
		double value;
		while (getline(phase_file, line))
		{
			ss_line << line;
			int k=0;
			while (ss_line >> value)
			{
				if (k==0)
				{ ft0.push_back(value);}
				if (k==1)
				{ f0.push_back(value);}
				if (k==2)
				{ f1.push_back(value);}
				if (k==3)
				{ f2.push_back(value);}
				if (k==4)
				{ f3.push_back(value);}
				k++;
			}
		}
	}
	else
	{
		printf("phase file NON aperto \n");
	}

	return 0;
}

int main()
{
	//read signals files
	vector<float> q1;
	vector<float> i1;
	vector<float> q2;
	vector<float> i2;
	ifstream Q1_file ("./TESTREALDATA/stationQ_1",ios::binary);
	ifstream I1_file ("./TESTREALDATA/stationI_1",ios::binary);	
	ifstream Q2_file ("./TESTREALDATA/stationQ_2",ios::binary);
	ifstream I2_file ("./TESTREALDATA/stationI_2",ios::binary);
	read_2byte_vect(Q1_file, q1);
	read_2byte_vect(I1_file, i1);
	read_2byte_vect(Q2_file, q2);
	read_2byte_vect(I2_file, i2);

	//read dynamics file
	ifstream dyn_file("./TESTREALDATA/dynamics");
	vector<double> dt0;
	vector<double> d0;
	vector<double> d1;
	vector<double> d2;	
	read_dynamics(dyn_file, dt0, d0, d1, d2);

	//read phase file
	ifstream phase1_file ("./TESTREALDATA/phase_coeff1");
	ifstream phase2_file ("./TESTREALDATA/phase_coeff2");
	vector<double> ft0_1;
	vector<double> ft0_2;
	vector<double> f0_1;
	vector<double> f0_2;
	vector<double> f1_1;
	vector<double> f1_2;
	vector<double> f2_1;
	vector<double> f2_2;
	vector<double> f3_1;
	vector<double> f3_2;
	read_phase(phase1_file, ft0_1, f0_1, f1_1, f2_1, f3_1);
	read_phase(phase2_file, ft0_2, f0_2, f1_2, f2_2, f3_2);

	for (int i=0; i<dt0.size(); i++)
	{
		printf("controllo tempo d  = %f \n", dt0[i]);
		printf("controllo tempo f = %f, %f \n", ft0_1[i], ft0_2[i]);
		printf("controllo dynamics = %e, %e, %e \n", d0[i], d1[i], d2[i] );
		printf("controllo phase 1 = %e, %e, %e, %e \n", f0_1[i], f1_1[i], f2_1[i], f3_1[i] );
		printf("controllo phase 2 = %e, %e, %e, %e \n", f0_2[i], f1_2[i], f2_2[i], f3_2[i] );

	}
}
