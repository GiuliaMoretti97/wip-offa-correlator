#include <iostream>
#include <cmath>
#include <fstream>
#include <string>
#include <sstream>
#include <cstring>
#include <sstream>
#include <vector>
#include <complex>
#include <algorithm>
#include <omp.h>
#include <chrono>
#include <stdlib.h>
#include <bitset>
#include <iomanip>
#include <random>

// INPUT ORDER : Es/N0 [lin]>0	, symbol rate, number of seconds, number of bits 

int main(int argc, char *argv[])
{	

	std::string path_1 = "./input/signal_1.txt";
	std::string path_2 = "./input/signal_2.txt";

	FILE * out_1;
	FILE * out_2;
	out_1 = fopen("./input/signal_1.txt", "w");
	out_2 = fopen("./input/signal_2.txt", "w");
	
	int delay = 6; 				//bit delay
	double Es_N0_1 = 6.0;
	double Es_N0_2 = 6.0;
	double sigma1 = sqrt( 1/2.0/Es_N0_1 );
	double sigma2 = sqrt( 1/2.0/Es_N0_2 );
	double sym_rate = 1000;
	double num_seconds = 100;
	int nbits = 3; 
	double Qf[4] = {2.0, 2.0, 20.0, 20.0};	//quantization factor 2bit,3bit,4bit,8bit
	printf("QF vector : [%f %f %f %f ] \n", Qf[0], Qf[1], Qf[2], Qf[3]);
	double qf;
	
	switch ( nbits )
	{
		case 2: qf = Qf[0]; break;
		case 3: qf = Qf[1]; break;
		case 4: qf = Qf[2]; break;
		case 8: qf = Qf[3]; break;
	}
	
	int nsim = int(sym_rate*num_seconds);
		
	printf("------------------ REPORT OF PRODUCED BITSTREAM : \n");
	printf("Path of S1 : %s \n", path_1.c_str());
	printf("Path of S2 : %s \n", path_2.c_str());
	printf("Sym Rate : %f \n", sym_rate);
	printf("Tot number of seconds : %f \n", num_seconds);
	printf("Nbits : %d, quantization factor : %f \n", nbits, qf);
	printf("Es/N0 of S1 : %f linear, %f dB \n", Es_N0_1, 10*log10(Es_N0_1));
	printf("Es/N0 of S2 : %f linear, %f dB \n", Es_N0_2, 10*log10(Es_N0_2));
	
	// generate signal
	double uniform;
	double rounded;
	double noise_1, noise_2;
	std::vector<double> signal_1;
	std::vector<double> signal_2;
	std::vector<int> quantized_1;
	std::vector<int> quantized_2;
	double mean_abs_1 = 0.0;
	double mean_abs_2 = 0.0;
	double mean2_1 = 0.0;
	double mean_1 = 0.0;
	double mean_2 = 0.0;
	double mean2_2 = 0.0;
	signal_1.resize(nsim);
	signal_2.resize(nsim);
	quantized_1.resize(nsim);
	quantized_2.resize(nsim);

	std::random_device rd;
	std::random_device rd_1;
	std::random_device rd_2;
	std::default_random_engine generator;
	std::default_random_engine generator_1;
	std::default_random_engine generator_2;
	generator.seed( rd() ); 	//Now this is seeded differently each time.
	generator_1.seed( rd_1() ); 	//Now this is seeded differently each time.
	generator_2.seed( rd_2() ); 	//Now this is seeded differently each time.
	std::uniform_real_distribution<double> distribution (0.0,1.0);
	std::normal_distribution<double> normal_1(0.0, sigma1);
	std::normal_distribution<double> normal_2(0.0, sigma2);
	for (int ind=0; ind<delay; ind++)
	{
		signal_2[ind] = 1.0;
	}

	std::cout<<"uniform" <<std::setw(10) <<"rounded" <<std::setw(10) <<"noise_1" <<std::setw(10) <<"noise_2" <<std::endl;
	for (int ind=0; ind<nsim; ind++)
	{
		// random value between 0 and 1
		uniform = distribution(generator);

		// round it to 0 or to 1 and then to -1 or +1
		rounded = 2.0*round(uniform) - 1.0;
		 

		// generate white gaussian noise	
		noise_1 = normal_1(generator_1);
		noise_2 = normal_2(generator_2);
		
		// sum
		//signal_1[ind] = rounded;
		signal_1[ind] = rounded + noise_1;
		//signal_2[ind] = rounded + noise_2;

		// modify with delay
		if (ind+delay < nsim)
		{
			signal_2[ind + delay] = rounded + noise_2;
			//signal_2[ind + delay] = rounded;
		}
		
		// mean value of signal
		mean_1 += signal_1[ind]*signal_1[ind];
		mean_2 += signal_2[ind]*signal_2[ind];
		// mean of abs valuse of signal
		mean_abs_1 += abs(signal_1[ind]);
		mean_abs_2 += abs(signal_2[ind]);
		
		if (ind<10) {std::cout<<uniform <<std::setw(10) <<rounded <<std::setw(10) <<noise_1 <<std::setw(10) <<noise_2 <<std::endl; }

	}
	normal_1.reset();
	normal_2.reset();
	distribution.reset();
	mean_1 = mean_1/double(nsim);
	mean_2 = mean_2/double(nsim);
	mean_abs_1 = mean_abs_1/double(nsim);
	mean_abs_2 = mean_abs_2/double(nsim);
	double var_1 = 0.0;	
	double var_2 = 0.0;	
	for (int ind=0; ind<nsim; ind++)
	{
		var_1 += pow( (signal_1[ind])*(signal_1[ind]) - mean_1 , 2.0); 
		var_2 += pow( (signal_2[ind])*(signal_2[ind]) - mean_2 , 2.0); 
	}
		
	var_1 = var_1/double(nsim);
	var_2 = var_2/double(nsim);
	double std_1 = sqrt((-4.0*pow(mean_abs_1,2.0) + sqrt( 16.0*pow(mean_abs_1,4) + 8*var_1 ) )/4.0); 
	double std_2 = sqrt((-4.0*pow(mean_abs_2,2.0) + sqrt( 16.0*pow(mean_abs_2,4) + 8*var_2 ) )/4.0); 
	printf(" ***** Before quantization : \n");
	printf("ES/N0 of st 1 : %f \n", mean_abs_1*mean_abs_1/(2.0*std_1*std_1));
	printf("ES/N0 of st 2 : %f \n", mean_abs_2*mean_abs_2/(2.0*std_2*std_2));
	printf("Mean of abs values of s1 : 	%f \n", mean_abs_1);	
	printf("Mean of abs values of s2 : 	%f \n", mean_abs_2);	
	printf("Mean of values of s1 : 	%f \n", mean_1);	
	printf("Mean of values of s2 : 	%f \n", mean_2);	
	
	double muq_1 = 0.0;
	double muq_2 = 0.0;
	double muq_abs_1 = 0.0;
	double muq_abs_2 = 0.0;

	// quantize signal
	for (int ind=0; ind<nsim; ind++)
	{
		quantized_1[ind] = round(signal_1[ind]*qf/mean_abs_1);
		quantized_2[ind] = round(signal_2[ind]*qf/mean_abs_2);
		
		muq_1 += quantized_1[ind]*quantized_1[ind];
		muq_2 += quantized_2[ind]*quantized_2[ind];
		
		muq_abs_1 += abs(quantized_1[ind]);
		muq_abs_2 += abs(quantized_2[ind]);

		// write on file
		fprintf(out_1, "%d \n", quantized_1[ind]);
		fprintf(out_2, "%d \n", quantized_2[ind]);

		//std::cout<< signal[ind] <<std::setw(10) <<quantized[ind] <<std::endl;
	}
	muq_1 = muq_1/double(nsim);
	muq_2 = muq_2/double(nsim);
	muq_abs_1 = muq_abs_1/double(nsim);
	muq_abs_2 = muq_abs_2/double(nsim);

	// variance
	double Qvar_1 = 0.0;
	double Qvar_2 = 0.0;
	for (int ind=0; ind<nsim; ind++)
	{
		Qvar_1 += pow( (quantized_1[ind])*(quantized_1[ind]) - muq_1 , 2.0); 
		Qvar_2 += pow( (quantized_2[ind])*(quantized_2[ind]) - muq_2 , 2.0); 
	}
	Qvar_1 = Qvar_1/double(nsim);
	Qvar_2 = Qvar_2/double(nsim);
	
	double Qstd_1 = sqrt((-4.0*pow(muq_abs_1,2.0) + sqrt( 16.0*pow(muq_abs_1,4) + 8*Qvar_1 ) )/4.0); 
	double Qstd_2 = sqrt((-4.0*pow(muq_abs_2,2.0) + sqrt( 16.0*pow(muq_abs_2,4) + 8*Qvar_2 ) )/4.0);

	printf(" --------------- > After quantization : \n");
	printf("ES/N0 of st 1 : %f \n", muq_abs_1*muq_abs_1/(2.0*Qstd_1*Qstd_1));
	printf("ES/N0 of st 2 : %f \n", muq_abs_2*muq_abs_2/(2.0*Qstd_2*Qstd_2));
	printf("Mean of abs values of s1 : 	%f \n", muq_abs_1);	
	printf("Mean of abs values of s2 : 	%f \n", muq_abs_2);	
	printf("Mean of values of s1 : 	%f \n", muq_1);	
	printf("Mean of values of s2 : 	%f \n", muq_2);	
	

	// compute es/n0 after quantization
	
	// write on file
	

	return 0;
}
