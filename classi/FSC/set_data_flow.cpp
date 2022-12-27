#include "module_FSC.h"


int main( int argc, char* argv[]  )
{	
	//OpenMP
	nthreads = atoi(argv[1]);
        omp_set_num_threads(nthreads);

	
	int fs = 8000000; //sampling frequency Hz
	int secpc = 5; //seconds per chunk
	int bt = 1; //buffer time s
	//------------------------------------------------ reading input files -------------------------------------------------------------- 
	PATHS paths;
	ifstream input_path_file ("./input_path.txt");	
	read_input_path(input_path_file, paths);
	
	ifstream i1_file (paths.path_to_i1_file);
	ifstream q1_file (paths.path_to_q1_file);
	ifstream i2_file (paths.path_to_i2_file);
	ifstream q2_file (paths.path_to_q2_file);
	ifstream dyn_file (paths.path_to_dyn_file);
	ifstream phi1_file (paths.path_to_phi1_file);
	ifstream phi2_file (paths.path_to_phi2_file);
	ifstream pf_file (paths.path_to_pf_file);
	
	vector<char> i1, i2, q1, q2;
	read_2byte_vect(i1_file, i1);	
	read_2byte_vect(i2_file, i2);	
	read_2byte_vect(q1_file, q1);	
	read_2byte_vect(q2_file, q2);	
	
	vector<double> dt0, d0, d1, d2;
	read_dynamics(dyn_file, dt0, d0, d1, d2);

	int seconds = dt0.size(); //s
	int chunks = seconds/secpc; //each chunk is of 5sec
	int spc = secpc*fs; //samples per chunk

	printf("sampling frequency = %d Hz \n", fs);
	printf("buffer_time = %d s \n", bt);
	printf("seconds = %d \n", seconds);
	printf("secpc = %d \n", secpc);
	printf("chunks = %d \n", chunks);
	printf("spc = %d \n", spc);
	
	vector< vector<double> > PLO_1(seconds);
	vector< vector<double> > PLO_2(seconds);
	vector<double> LOt0_1;
	vector<double> LOt0_2;
	read_phase(phi1_file, LOt0_1, PLO_1);
	read_phase(phi2_file, LOt0_2, PLO_2);



	return 0;

}	
