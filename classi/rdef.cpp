#include "RDEFFiles_module.h"

int main()
{
	
	// path to files
	string path_1 = "../../RDEFFILES/SIMFn001tSsES01r00c01-17276000020.prd";
	string path_2 = "../../RDEFFILES/SIMFn001tSsES02r00c01-17276000020.prd";
	// open files
	fstream file_1 (path_1, std::ios::in | std::ios::binary);
	fstream file_2 (path_2, std::ios::in | std::ios::binary);
	// create RDEF_Record 
	RDEF_Record rdef_1;
	RDEF_Record rdef_2;
	// read RFEF_Header (from the beginning)
	file_1.read((char*)&rdef_1.header, sizeof(RDEF_Header));
	file_2.read((char*)&rdef_2.header, sizeof(RDEF_Header));

	// seconds from midnight 
	double t1, t2;
	t1 = double(rdef_1.header.ittag_sod) + double(rdef_1.header.vttag_pico)*pow(10,-12);
	t2 = double(rdef_2.header.ittag_sod) + double(rdef_2.header.vttag_pico)*pow(10,-12);
	
	// sampling rate
	int B1, B2;
	B1 = rdef_1.header.isample_rate;
	B2 = rdef_2.header.isample_rate;

	



	printf("Lettura fatta \n");
	cout <<"size -> " <<sizeof(rdef_1.header) <<endl;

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
