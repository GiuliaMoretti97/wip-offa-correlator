#include "module_FSC.h"

//read matrix filtro polifase
int read_polyphase_filter_matrix(ifstream& PF_data, vector<float> &Fvec)
{
        if (PF_data.is_open())
        {
                cout <<"Matrice filtro polifase aperta \n";
                string line;
                double value;
                stringstream ss_line;
                for (int row=0;row<128;row++)
                {
                        getline(PF_data,line);
                        ss_line << line;
                        for (int col=0;col<64;col++)
                        {
                                ss_line >> value;
                                //Fvec[row*64+col]=float(value);
                                Fvec.push_back(float(value));
                        }
                        ss_line.clear();
                }
        }

	PF_data.close();

return 0;
}

