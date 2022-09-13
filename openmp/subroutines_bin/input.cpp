
#include "giulia_module.h"

using namespace std;





//function to access data
int access_input(string &option, struct correlator_inputs &ci)
{
	ci.path_to_F = "./data/Polyphase_Filter.txt";
	printf("check string %s ", option.c_str());
	//segnale 40Mhz 1sec di dati, dinamica fissa
	if (option  == "40_Mhz")
	{
		ci.numero_campioni = 40000000;
		ci.numero_campioni_usati = 39000000;
		ci.seconds = 1;
		ci.path_to_s1 = "./data/station1_new40.bin";
		ci.path_to_s2 = "./data/station2_new40.bin";
		ci.path_to_dynamics = "./data/dynamics.txt";
		ci.path_to_fr1 = "./data/LOfrequency1";
		ci.path_to_fr2 = "./data/LOfrequency2";
	}
	//segnale 2Mhz, 1sec di dati, dinamica fissa 
	if (option == "test_2_Mhz")
	{

		ci.numero_campioni = 2000000;
		ci.numero_campioni_usati =  1900000;
		ci.seconds = 1;
		ci.path_to_s1 = "../data/station1_test.bin";
		ci.path_to_s2 = "../data/station2_test.bin";
		ci.path_to_dynamics = "../data/dynamics.txt";
		ci.path_to_fr1 = "../data/LOfrequency1";
		ci.path_to_fr2 = "../data/LOfrequency2";
	}
	else 
	{
		printf("\n errore \n");
	}
	return 0;
}

