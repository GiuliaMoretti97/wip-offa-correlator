
#include "utils.h"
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



//read station signals
int read_signal(ifstream& station_data, int num, vector<double> &i, vector<double> &q)
{
	if (station_data.is_open())
	{ 
          std::cout<<"File aperto \n";
	  string line, element;
	  double value;
	  stringstream ss_line;
	  int counter=0;
	  	while (counter<num)
	  	{		
		std::getline(station_data,line);
                ss_line << line;
		int k=0;
		          while (ss_line >> value)
			  {	  
		          if (k % 2 ==0)
			  { i.push_back(value);}
		          else 
			  {q.push_back(value);}
			  k++;
			  }	
		
		ss_line.clear();
		counter++;                
	        }
	}		
	return 0;
}


// read phi0 and fLO
int read_frequency(ifstream& frequency_data, vector<double> &PHI0, vector<double> &FLO)
{
	if (frequency_data.is_open())
	{ 
	cout << "\n File frequenza aperto \n";
	string line;
	double value;
	stringstream ss_line;
		while (std::getline(frequency_data,line))
		{
		ss_line << line;
		int k=0;
			while (ss_line >> value)
			{
			if (k % 2 ==0)
			{ PHI0.push_back(value);}
			else
			{ FLO.push_back(value);}
			k++;
		        }
		ss_line.clear();
		}
	}		
return 0;
}
 
//read matrix filtro polifase 
int read_polyphase_filter_matrix(ifstream& PF_data, MatrixXf &PF) 
{  
	if (PF_data.is_open())
	{
	cout <<"Matrice filtro polifase aperta \n";
	string line;
	double value;
	stringstream ss_line;
	int row=0;
		while (row<128) 
		{
		getline(PF_data,line);
		ss_line << line;
		int col=0;
			while (col<64)
			{
                        ss_line >> value;
			PF(row,col)=value;
			col++;
			}
		ss_line.clear();
		row++;		
		}
	}
return 0;
}

