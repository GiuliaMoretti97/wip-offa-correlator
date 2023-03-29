#include "./routines/utils.h" 
#include "../ReadFilesFunc/read_utils.h"


int main()
{
				
	int num;
	int nsamples;
	int nbits;
	string bin_path = "../../TESTUNPACKER/TESTUNPACKER2bit/stat1bin";
	string ascii_path = "../../TESTUNPACKER/TESTUNPACKER2bit/stat1ascii";

	num = 8000000;	
	nsamples = num;
	nbits = 2;
	ifstream sbin (bin_path);
	ifstream sascii (ascii_path);

	printf(" \n *** TEST PACKER *** \n");
	printf(" BIN : %s \n", bin_path.c_str());
	printf(" ASCII : %s \n", ascii_path.c_str());
	printf(" nbits: %d \n", nbits);
	printf(" num = %d \n", num);
	
	
	// read packed data
	vector<unsigned int> samples;
	read_32bit_packed(sbin, samples);
	
	// read ascii data
	vector<double> i;
	vector<double> q;
	read_signal(sascii, num, i, q);

	// reasset 
	vector< complex<int> > unpacked_samples;
	unpacked_samples.resize(num);
	for (int ind=0; ind<num; ind++)
	{
		i[ind] = (i[ind] - 1)/2;
		q[ind] = (q[ind] - 1)/2;
		unpacked_samples[ind] = complex<int> ( int(i[ind]), int(q[ind]));

	}
	
	printf("UNPACKED SAMPLES LIST : \n ");
	for (int ind = 0; ind<10; ind++)
	{
		printf(" (%f, %f) \n", (i[ind]), (i[ind]));
	}	
		
	// pack data
	vector<unsigned int> packed_samples;
	pack_function(nbits, packed_samples, unpacked_samples);	
		
	// unpack data
	vector< complex<int> > unpacked_test;
	unpack_function(nbits, samples, unpacked_test);
	printf(" unpacked_test.size() = %d \n", unpacked_test.size());
	
	omp_set_num_threads(16);
	
	// compare
	#pragma omp parallel for
	for (int ind=0; ind<packed_samples.size(); ind++)
	{
		if ( packed_samples[ind]  != samples[ind])
		{
			printf(" SBAGLIATOOO impacchettamento ! \n");
			exit(0);
		}
		else
		{
			if (ind == packed_samples.size() -1)
			{
				printf(" ***** IMAPACCHETTAMENTO RIUSCITO ! ***** \n");
			}
		}
	
	}


	
	// compare
	#pragma omp parallel for
	for (int ind=0; ind<unpacked_samples.size(); ind++)
	{
		if ( unpacked_samples[ind] != unpacked_test[ind])
		{
			printf(" SBAGLIATOOO spacchettamento! \n");
			exit(0);
		}
		else
		{
			if (ind == unpacked_samples.size() -1)
			{
				printf(" ***** SPACCHETTAMENTO RIUSCITO ! ***** \n");
			}
		}
	}
	

	return 0;

}
