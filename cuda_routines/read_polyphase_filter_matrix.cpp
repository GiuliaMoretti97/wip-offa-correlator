#include "routines.h"

//read polyphase filter matrix
int read_polyphase_matrix(ifstream& PF_data, float * F)
{
	if (PF_data.is_open())
	{
		cout<<"Matrice del filtro polifase aperta \n";
	}
	string line;
	double value;
	stringstream ss_line;
	for (int row=0; row<128; row++)
	{
		getline(PF_data, line);
		ss_line << line;
		for (int col=0; col<64; col++)
		{
			ss_line >> value;
			F[row*64 + col ] = float(value);
		}
		ss_line.clear();
	}
	return 0;
}
