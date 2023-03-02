//#include "module_SSC.h"
#include "correlator_utils.h"

//INPUT:
// int ichunk		chunk index iterator
// int SL		signal samples size 
// double buffer_time	buffer time from init [s]
// double f		sampling rate or symbola rate [Hz] or [sps]
// double corr_time	minimum correlation time from init [s]
// 
//OUTPUT:
// int START
// int STOP
// int subchunk_length
// int num_subchunks


int subchunk_organization(int ichunk, int SL, double buffer_time, double f, double corr_time, int &START, int &STOP, int &subchunk_length, int &num_subchunks)
{
	//STOP
	STOP = SL  - int(buffer_time*f);
	
	//START
	if (ichunk == 0)
        {
                START = int(buffer_time*f); //can not process first part
        }
        else
        {
                START = 0;
        }

	int process_length = STOP - START; 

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
