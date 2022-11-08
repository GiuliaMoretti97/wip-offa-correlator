#include "module.h"
using namespace std;

//contenuto:
// read_2byte_vect
// read_real_dynamics
// read_real_phase

int read_char_vect(ifstream& input_file, vector<char> &v)
{

        if (input_file.is_open())
        {
                printf("Input file aperto \n");

                short a;

                while (input_file.read(reinterpret_cast<char*>(&a), sizeof(a)))
                {
                        v.push_back(a);

                }
        }

                else
                {
                        printf("Input file non aperto \n");
                }
        return 0;
}
// read_2byte_buffer
// INPUT: input_file(bynary file to be read 2byte) 
// OUTPUT: v(vector of float) 
int read_2byte_buffer(ifstream& input_file, int &start, int &end,  vector<float> &v)
{
	
	if (input_file.is_open())
	{
		//printf("Input file aperto \n");

		short a;
		float value;
		int count;
		int length = end-start +1;
		int pos;
		pos = start;
		for (count=0; count<length; count++)
			{
				input_file.seekg(pos, ios::beg);
				input_file.read(reinterpret_cast<char*>(&a), sizeof(a));
				value = float(a);
				v.push_back(value);
				pos = input_file.tellg();
			}
		
		/*
		while (input_file.read(reinterpret_cast<char*>(&a), sizeof(a)))
		{
			if (count >= start && count<=end)
			{
				value = float(a);
				v.push_back(value);
			}

			count++;
		}
		*/
	}	
	
		else
		{
			printf("Input file non aperto \n");
		}

		input_file.close();
	return 0;
}
//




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

		
		int count = 0;
		while (input_file.read(reinterpret_cast<char*>(&a), sizeof(a)))
		{
			value = float(a);
			v.push_back(value);

			count++;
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
int read_real_dynamics(ifstream& dynamics_file, vector<double> &dt0, vector<double> &d0, vector<double> &d1, vector<double> &d2)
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
			ss_line.clear();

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
int read_real_phase(ifstream& phase_file, vector<double> &ft0, vector<double> &f0, vector<double> &ff,  vector<double> &f1, vector<double> &f2, vector<double> &f3)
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
				{ ff.push_back(value);}
				if (k==3)
				{ f1.push_back(value);}
				if (k==4)
				{ f2.push_back(value);}
				if (k==5)
				{ f3.push_back(value);}
				k++;
			}
			ss_line.clear();
		}
	}
	else
	{
		printf("phase file NON aperto \n");
	}

	return 0;
}

