//scrivo gli inputs per il segnale a 40Mhz
#include <iostream>
#include <cmath>
#include <fstream>
#include <string>
#include <cstring>
#include <sstream>
#include <vector>
#include <complex>

#include "math.h"
#include <stdio.h>
using namespace std;

//try struct
struct correlator_inputs{
	int num;
	int na;
	int seconds;
	string path_to_s1;
	string path_to_s2;
	string path_to_dynamics;
	string path_to_F;
	string path_to_fr1;
	string path_to_fr2;
	} ci;


//function to access data
int access_input(string &option)
{
	
	ci.path_to_F = "./data/Polyphase_Filter.txt";
	printf("check string %s ", option.c_str());
	//segnale 40Mhz 1sec di dati, dinamica fissa
	if (option  == "40_Mhz")
	{
		ci.num = 40000000;
		ci.na = 39900000;
		ci.seconds = 1;
		ci.path_to_s1 = "./data/station1_new40.bin";
		ci.path_to_s2 = "./data/station2_new40.bin";
		ci.path_to_dynamics = ".data/dynamics.txt";
		ci.path_to_fr1 = "./data/LOfrequency1";
		ci.path_to_fr2 = "./data/LOfrequency2";
	}
	//segnale 2Mhz, 1sec di dati, dinamica fissa 
	if (option == "test_2Mhz")
	{

		ci.num = 2000000;
		ci.na =  1900000;
		ci.seconds = 1;
		ci.path_to_s1 = "./data/station1_test.txt";
		ci.path_to_s2 = "./data/station2_test.txt";
		ci.path_to_dynamics = ".data/dynamics.txt";
		ci.path_to_fr1 = "./data/LOfrequency1";
		ci.path_to_fr2 = "./data/LOfrequency2";
	}
	else 
	{
		printf("\n errore \n");
	}
	return 0;
}

int main()
{	

	string option;
	cout<< "Enter one between: \n 40_Mhz \n test_2Mhz" <<endl;
	cin >> option;


	access_input(option);
	
	
	cout << "num = " << ci.num <<endl;
	cout << "na = " <<ci.na <<endl;
	cout << "seconds = " <<ci.seconds <<endl;
	cout << ci.path_to_s1 <<endl; 
	cout << ci.path_to_s2 <<endl; 
	cout << ci.path_to_dynamics <<endl; 
	cout << ci.path_to_F <<endl; 
	cout << ci.path_to_fr1 <<endl; 
	cout << ci.path_to_fr2 <<endl; 
	

	return 0;
}




