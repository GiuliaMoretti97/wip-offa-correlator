//Compile: make test_rdef
// It reads first header of the two RDEF files given in input
// It calls rdef_reaf() function in AuxServ 

#include "RDEFFiles_module.h"

int main()
{
	
	// path to files
	//string path_1 = "../../RDEFFILES/SIMFn001tSsES01r00c01-17276000020.prd";
	//string path_2 = "../../RDEFFILES/SIMFn001tSsES02r00c01-17276000020.prd";
	string path_1 = "/home/off-a/OFF-A-input-files/rdef/EXMO/18157/EXMOn001tSsMG11rOPc01-18157073903.prd";
	string path_2 = "/home/off-a/OFF-A-input-files/rdef/EXMO/18157/EXMOn001tSsCB11rOPc01-18157073905.prd";

	// outputs 
	double B;
	int s2skip[2];
	int time_span;
	TimeTag time_tag0;
	
	// ----- FUNCTION CALL ------------------------------------------
	// INPUT
	// 	string path_1	path to RDEF_1
	// 	string path_2	path to RDEF_2
	// OUTPUT
	// 	double B	frequency
	// 	int s2skip[2]   seconds to skip for 1 and 2
	// 	int time_span   max time span readable
	
	rdef_align(path_1, path_2, B, s2skip, time_tag0, time_span);
	
	// --------------------------------------------------------------

	string s = time_tag0.printDate();
	printf("\n CHECK: \n");
	printf("B1 = %f \n", B);
	printf("s2skip_1 = %d s2skip_2 = %d \n", s2skip[0], s2skip[1]);
	printf("TimeTag0 = %s \n", s.c_str());
	printf("time span = %d \n", time_span);

	return 0;
}
