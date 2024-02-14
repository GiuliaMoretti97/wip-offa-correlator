#include "module_FSC.h"

//Method of Subchunk class
//
//Aligmnet of 'signal_2.samples' with respect to 'signal_1.samples'
//
//compute_delay()  	compute the A Priori delay according to FD files
//timeInterpolation() 	delay compensation with samples interpolation (polyphase filter) and clock offset 
//fringeRotation()  	phase alignment according to PLO files and phase offset 

int  Subchunk::signalsAlignment()
{	
	double Fs = signal_1->Fsampling;
	auto t1 = chrono::steady_clock::now();
	//compute AP_delay
	this->compute_delay();
	auto t2 = chrono::steady_clock::now();
	//printf("\t\tsignalsAlignment: delay computed \n");
	auto elapsed_21 = std::chrono::duration_cast<std::chrono::microseconds>(t2- t1).count();

	
	//time interpolation with polyphase filter
	int res=this->timeInterpolation();
	if (res!=0) {
		return res;
	}
	auto t3 = chrono::steady_clock::now();
	//printf("\t\tsignalsAlignment: time interpolation done\n");		
	auto elapsed_32 = std::chrono::duration_cast<std::chrono::microseconds>(t3- t2).count();
	//finge rotation
	this->fringeRotation();
	auto t4 = chrono::steady_clock::now();
	//printf("\t\tsignalsAlignment: fringe rotation done\n");
	auto elapsed_43 = std::chrono::duration_cast<std::chrono::microseconds>(t4- t3).count();
	
	/*
	// skipping time interpolation and fringe rotation
	printf("Skip time interpolation and fringe rotation : samples_interpolated = samples_rotated = samples\n");
	//buffer_offset is due to the fact that buffer_2 = 2*buffer_1
	int bo;
	if (ichunk == 0) {
		bo = 0;
	}
	else {
		bo =  int(init->buffer_time*Fs);
	}
	for (int ind=start; ind<end; ind++) {
		signal_2->samples_interpolated[ind] = signal_2->samples[ind+bo];
		signal_2->samples_rotated[ind] = signal_2->samples[ind+bo];
	}
	*/

	/*	
	// chunk_1 as referemce 
	if (start == 0 && ichunk == 1)
	{
		printf(" \n **** Signals Alignment Functions 50 ms **** \n");
		printf(" compute_delay = 		%.6f \n", double(elapsed_21));
		printf(" time interpolation  = 		%.6f \n", double(elapsed_32));
		printf(" fringe rotation = 		%.6f \n", double(elapsed_43));

	}
	*/

	return 0;
}
