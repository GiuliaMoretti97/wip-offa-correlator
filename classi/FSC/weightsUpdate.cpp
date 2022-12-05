#include "module_FSC.h"

int Subchunk :: weightsUpdate()
{
 	if (update_w_TF)
	{
		//weigths
		w1=(amp1/N1)/((amp1/N1)+(amp2/N2));
 		w2=(amp2/N2)/((amp1/N1)+(amp2/N2));
	}

	return 0;
}
