#include "module_FSC.h"
//Determinant 3nt Determinant( vector 3x3 = 9, Det )
int Det3x3(vector<float> &M, float &Det)
{
        float detM11= M[4]*M[8]-M[5]*M[7];
        float detM12= M[3]*M[8]-M[5]*M[6];
        float detM13= M[3]*M[7]-M[4]*M[6];

        Det = M[0]*detM11 - M[1]*detM12 + M[2]*detM13;

        //cout << "det = " << Det <<"\n";

        return 0;
}
