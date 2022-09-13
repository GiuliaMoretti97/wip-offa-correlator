#include "giulia_module.h"


//read matrix filtro polifase 
int read_polyphase_filter_matrix(ifstream& PF_data, vector<float> &Fvec) 
{  
	if (PF_data.is_open())
	{
		cout <<"Matrice filtro polifase aperta \n";
		string line;
		double value;
		stringstream ss_line;
		for (int row=0;row<128;row++)
		{
			getline(PF_data,line);
			ss_line << line;
			for (int col=0;col<64;col++)
			{
                        	ss_line >> value;
				Fvec[row*64+col]=float(value);
			}
			ss_line.clear();
		}
	}
return 0;
}


// Filto polifase (interpolazione)
int polyphase_filter(int num, double fc, int tot, vector<float> &Fvec, double tau_clock, vector<double> &dyn, vector< complex<float> > &s_ing, vector<  complex<float> > &s_out)
{
	s_out.resize(tot);
	double da = dyn[0];
	double db = dyn[1];
	double dc = dyn[2];
	#pragma omp parallel for 
	for (int ind=0; ind < tot; ind++)
	{	
		double t = (double) ind/num;	
		double delay = da*t*t + db*t + dc;
		double tau = delay + tau_clock;
		int intsamp = floor((double)tau*fc);
		double frac_delay = ( (double) tau*fc) - intsamp;
		if ( abs(frac_delay) >=  numeric_limits<double>::epsilon() )
		{	
			int Row = round(frac_delay*128);
			if ( Row == 128)
			{
				s_out[ind] = s_ing[ind+intsamp+1];
			}
			else
			{
				complex<float> s_out_summ = 0; 
				for (int sample=0; sample<64; sample++)
				{
					s_out_summ+= s_ing[ind+intsamp-31+sample]*Fvec[Row*64+63-sample];
				}
				s_out[ind]=s_out_summ;
			}
		}
		else
		{	
			s_out[ind]=s_ing[ind+intsamp];
		}
	}
	return 0;
}










