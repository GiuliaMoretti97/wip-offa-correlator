#include "module_FSC.h"

// Method of Subchunk class
//
// It calculates 'w1' and 'w2'
// It updates 'set.w1_pre' and 'set.w2_pre' for next operation

int Subchunk :: weightsUpdate()
{
	//weigths
	
	// norm[w1,w2] = 1
	//double normW = sqrt( pow((amp1/N1),2) + pow((amp2/N2),2));  
	double normW = sqrt( SNR_1/N1+ SNR_2/N2);  
	
	// w1 + w2 = 1
	//double normW = (amp1/N1)+(amp2/N2);

	w1=sqrt(SNR_1/N1)/normW;
 	w2=sqrt(SNR_2/N2)/normW;

	set->w1_pre = w1;
	set->w2_pre = w2;	
	
	
	printf("\n ***** compute weights info ***** \n");
	printf("w1 = %.6f, w2 = %.6f \n", w1, w2);
	

	return 0;
}
