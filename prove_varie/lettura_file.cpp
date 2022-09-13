
#include <iostream>
#include <cmath>
#include <fstream>
#include <string>
#include <cstring>
#include <sstream>
#include <vector>
using namespace std;
int num = 40000000;

/*
//using vetors 
int read_file( ifstream& data, vector<double> &v)
{
	if (data.is_open())
	{
		cout<< "file aperto" <<endl;
		double e;
		string line;
		stringstream ss_line;
        	int i = 0;
        	while (getline(data, line)) 
		{
			ss_line << line;
			while ( ss_line >> e )
			{
           	        	v.push_back(e);
			}
		ss_line.clear();
		 i++;
        	}
		cout << "i = " <<i <<endl;
    	}	
    return 0;

}
*/


int read_file( ifstream& data, float *i, float *q)
{
	if (data.is_open())
	{
		cout<< "file aperto" <<endl;
		float e;
		string line;
		stringstream ss_line;
        	int ind = 0;
        	while (getline(data, line)) 
		{
			ss_line << line;
			int k=0;
			while ( ss_line >> e )
			{
				if (k % 2 == 0)
				i[ind] = e;
				else
				q[ind] = e;

				k++;
           	        	
			}
		ss_line.clear();
		 ind++;
        	}
    	}	
    return 0;

}




int main()
{
	//vector<double> v;
	//double v[];
        float*	i = (float*) malloc(num*sizeof(float));
	float*  q = (float*) malloc(num*sizeof(float));	
    	ifstream data ("./data/station1_new40.txt");
	read_file( data, i, q);

	cout<< "check vector = \n";
	//for (int i=0; i<num; i++)
	//{
		cout<< i[11] <<" , " <<q[11]  <<"\n";
	//}

	return 0;
}

