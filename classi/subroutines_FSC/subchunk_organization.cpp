// 	TO BE DELETED

#include "correlator_utils.h"

//INPUT:
// double corr_time	minimum correlation time from init [s]
// double f		Fsampling
// int process_length	STOP-START
//
//OUTPUT:
// int START
// int STOP
// int subchunk_length
// int num_subchunks


int subchunk_organization(double corr_time, double f, int process_length, int &subchunk_length, int &num_subchunks)
{

	//subchunk_length
	subchunk_length = int(corr_time*f);   //(first guess)
	if (subchunk_length > process_length)
        {
                subchunk_length = process_length;
        }
        else
        {

        	//algoritmo da controllare
        	//calcola la lunghezza del subchunk tale che sia maggiore o uguale al correlation time e sottomultiplo del chunk da processare (from START to END)
        	while ((double(process_length)/double(subchunk_length)) - floor(double(process_length)/double(subchunk_length)) != 0)
        	{
                	subchunk_length++;
        	}
        	if (subchunk_length > process_length)
        	{
                	subchunk_length = process_length;
        	}
        }	
        
	//number of subchunks
        num_subchunks = process_length/subchunk_length;

	return 0;
	
}
