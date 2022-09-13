// compiler = make 2bin
// INPUT da tastiera = path ad un file di tipo ASCII
// Coverte il file dato in binario ed effettua un check rileggendolo da binario e convertendo in ASCII
// OUTPUT nella cartella corrente = out_binary.bin

#include <iostream>
#include <fstream>
#include <string>

using namespace std;

int read_ASCII2binary(ifstream& inFile, ofstream& outFile)
{

	double value;
	int int_value;
	char char_value;
	int index = 0;
	while (inFile >> value)
  	{
		
		int_value = int( (value-1)/2 );
		char_value = static_cast<char>(int_value);
		if (index<10)
		{
			printf("value = %f,  int = %d, char = %c \n", value, int_value, char_value);
		}
    		outFile.write( (const char*)(&char_value), sizeof(char));
	
		
		index++;

  	}	
	return 0;
}

int read_binary2ASCII(ifstream& inFile, ofstream& outFile)
{
	char char_value;
	int int_value;
	double value;
	int index=0;
	string s_value;
	while (inFile >> char_value)
	{
		int_value = int(char_value);
		value = double( 2*int_value +1);
		s_value = to_string(value);

		//outFile.write( (const char*)(&value), sizeof(float));
		if (index % 2 == 0)
		{
			outFile <<"   " <<s_value <<"   "; //3spazi
		}
		else
		{
			outFile <<"   " <<s_value <<"\n"; 
		}
		

		if (index<10)
		{
			printf(" check value in ASCII = %f \n", value);
		}
		index++;

		
	}

	return 0;
}


int main ()
{
	string path;
	cout<<"Enter station file path = " ;
	cin >> path;
	
	ofstream outFile("out_binary.bin", ios::binary);
	ifstream inFile(path.c_str());
	if (inFile.is_open())
	{
		printf(" file %s aperto correttamente\n  ", path.c_str());

		read_ASCII2binary(inFile, outFile);
		

	}
	else
	{
		printf("Il file non si apre\n");
	}

	ifstream bin_file("out_binary.bin", ios::binary);
	ofstream ASCII_file("bin2ASCII.txt");
	
	read_binary2ASCII(bin_file, ASCII_file);	
	

	inFile.close();
	outFile.close();

	return 0;
}

