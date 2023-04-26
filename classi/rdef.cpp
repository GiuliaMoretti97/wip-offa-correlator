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
	
	// FUNCTION CALL 
	rdef_align(path_1, path_2, B, s2skip, time_tag0, time_span);
	

	string s = time_tag0.printDate();
	printf("\n CHECK: \n");
	printf("B1 = %f \n", B);
	printf("s2skip_1 = %d s2skip_2 = %d \n", s2skip[0], s2skip[1]);
	printf("TimeTag0 = %s \n", s.c_str());
	printf("time span = %d \n", time_span);

	/*	
	printf("RDEF_Header 1 >> \n");
		
	cout <<"rec length:	" <<rdef_1.header.irec_length <<endl;
	cout <<"uSC_id : 	" <<rdef_1.header.uSC_id <<endl;
	cout <<"uagency_flag : 	" <<rdef_1.header.uagency_flag <<endl;
	cout <<"ustation_id 	" <<rdef_1.header.usample_size<<endl;
	cout <<"isample_rate 	" <<rdef_1.header.isample_rate <<endl;
	cout <<"uvalidity_flag 	" <<rdef_1.header.uvalidity_flag <<endl;
	cout <<"uttag_year 	" <<rdef_1.header.uttag_year <<endl;
	cout <<"uttag_doy 	" <<rdef_1.header.uttag_doy <<endl;
	cout <<"uDATAversione 	" <<rdef_1.header.uDATAversion <<endl;
	cout <<"vif2ch_lo 	" <<rdef_1.header.vif2ch_lo <<endl;
	cout <<"vrf2if_lo 	" <<rdef_1.header.vir2if_lo <<endl;
	cout <<"ittag_sod 	" <<rdef_1.header.ittag_sod <<endl;
	cout <<"vttag_pico 	" <<rdef_1.header.vttag_pico <<endl;
	cout <<"phase acc 	" <<rdef_1.header.subchann_phase_accumul <<endl;
	cout <<"phase coeff0 	" <<rdef_1.header.subchann_phase_pol_coeff0 <<endl;
	cout <<"phase coeff1 	" <<rdef_1.header.subchann_phase_pol_coeff1 <<endl;
	cout <<"phase coeff2 	" <<rdef_1.header.subchann_phase_pol_coeff2 <<endl;
	cout <<"phase coeff3 	" <<rdef_1.header.subchann_phase_pol_coeff3 <<endl;
	cout <<"iend_label: 	" <<rdef_1.header.iend_label <<endl;
	*/

	return 0;
}
