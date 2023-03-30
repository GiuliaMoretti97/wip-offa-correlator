#include "./routines/utils.h" 
#include "../ReadFilesFunc/read_utils.h"


int main()
{
				
	int num;
	int nsamples;
	int nbits;

	string path_i = "../../TESTREAL_INPUT/TESTREALDATA_60SEC/stationI_2";
	string path_q = "../../TESTREAL_INPUT/TESTREALDATA_60SEC/stationQ_2";
	string path_bin = "../../TESTREAL_INPUT/TESTREALDATA_60SEC/s2.bin";
	
	ifstream i_file (path_i);
	ifstream q_file (path_q);
	ifstream s_file (path_bin);
	
	// read signals samples 
	// with 2k+1
	vector<int> i;
	vector<int> q;
	read_2byte_vect(i_file, i);
	read_2byte_vect(q_file, q);
	
	printf(" I and Q from RDEF : \n");
	for (int ind=0; ind<20; ind++)
	{
		printf(" (%d, %d) \n", i[ind], q[ind]);
	}
	
	num = 8000000*60;	
	nsamples = num;
	nbits = 2;

	
	printf(" \n *** TEST PACKER *** \n");
	printf(" fs = %d \n", num/60);
	printf(" nbits: %d \n", nbits);
	printf(" num = %d \n", num);
	
	
	// read packed data
	vector<unsigned int> packed_read;
	read_32bit_packed(s_file, packed_read);
	printf("packed_read.size() = %d \n", packed_read.size());
	
	// reasset 
	// find k
	vector< complex<int> > unpacked_samples;
	unpacked_samples.resize(num);
	for (int ind=0; ind<num; ind++)
	{
		unpacked_samples[ind] = complex<int> ( ((i[ind])-1)/2, ((q[ind])-1)/2.0 ) ;

	}
	
	printf("UNPACKED SAMPLES LIST : \n ");
	for (int ind = 0; ind<20; ind++)
	{
		printf(" (%d, %d)  ---> RDEF: (%d, %d) \n", real(unpacked_samples[ind]), imag(unpacked_samples[ind]), i[ind], q[ind] );
	}	
		
	// pack data
	vector<unsigned int> packed_samples;
	pack_function(nbits, packed_samples, unpacked_samples);	
	printf(" packed_samples.size() = %d \n",  packed_samples.size());	
		
	// unpack data
	vector< complex<int> > unpacked_test;
	unpack_function(nbits, packed_read, unpacked_test);
	printf(" unpacked_test.size() = %d \n", unpacked_test.size());
	
	omp_set_num_threads(16);
	
	// compare pack
	#pragma omp parallel for
	for (int ind=0; ind<packed_samples.size(); ind++)
	{
		if ( packed_samples[ind]  != packed_read[ind])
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
