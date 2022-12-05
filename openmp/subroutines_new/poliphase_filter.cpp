#include "module.h"
//contiene:
//read_polyphase_filter_matrix
//polyphase_filter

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
				//Fvec[row*64+col]=float(value);
				Fvec.push_back(float(value));
			}
			ss_line.clear();
		}
	}
return 0;
}


// try  Filto polifase (interpolazione)
// iter = intervallino corrente 
int polyphase_filter(int cl, int now, int iter, double fc, int tot, vector<float> &Fvec, double tau_clock, vector<double> &dyn, vector< complex<float> > &s_ing, vector<  complex<float> > &s_out)
{
	//ofstream delay_file ("../output_correlator/delay_file.txt");
	//delay_file.precision(16);
	s_out.resize(tot);
	//s_out.reserve(tot);
	double da = dyn[0];
	double db = dyn[1];
	double dc = dyn[2];
	double dt0 = dyn[3];

	#pragma omp parallel for 
	for (int ind=0; ind < tot; ind++)
	{	
		//printf("polifase ind = %d at iter %d  \n", ind, iter);	
		double t = (double)dt0 + (double) ind/fc + (double) (iter)*double(cl)/fc - (double)now;	
		double delay = (double)da*(t-dt0)*(t-dt0) + (double)db*(t-dt0) + (double)dc;
		double tau = (double)(delay + tau_clock);
		int intsamp = floor((double)tau*fc);
		double frac_delay;
		if (tau >= 0)
		{
			frac_delay = ( (double) tau*fc) - intsamp;
		}
		else
		{
			frac_delay = 1+ ( (double) tau*fc) - intsamp;
		}

		//printf("tempi nel filtro polifase calcolati iter %d, ind %d \n", iter, ind);	
		//delay_file <<"    " <<t <<"     " <<delay <<"     "  <<intsamp << "    " <<frac_delay <<"\n";
		if ( abs(frac_delay) >=  numeric_limits<double>::epsilon() )
		{
			//if (ind==2)
			//{printf(" siamo nel primo if ! %d, %d \n", iter, ind);}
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



int polyphase_filter_pro(int plus, int cl, int now, int iter, double fc, int tot, vector<float> &Fvec, double tau_clock, vector<double> &dyn, vector< complex<float> > &s_ing, vector<  complex<float> > &s_out)
{
	//ofstream delay_file ("../output_correlator/delay_file.txt");
	//delay_file.precision(16);
	s_out.resize(tot);
	//s_out.reserve(tot);
	double da = dyn[0];
	double db = dyn[1];
	double dc = dyn[2];
	double dt0 = dyn[3];

	#pragma omp parallel for 
	for (int ind=0; ind < tot; ind++)
	{	
		//printf("polifase ind = %d at iter %d  \n", ind, iter);	
		double t = (double)dt0 + (double) ind/fc + (double) (iter)*double(cl)/fc - (double)now;	
		double delay = (double)da*(t-dt0)*(t-dt0) + (double)db*(t-dt0) + (double)dc;
		double tau = (double)(delay + tau_clock);
		int intsamp = floor((double)tau*fc);
		double frac_delay;
		if (tau >= 0)
		{
			frac_delay = ( (double) tau*fc) - intsamp;
		}
		else
		{
			frac_delay = 1 + ( (double) tau*fc) - intsamp;
		}

		//printf("tempi nel filtro polifase calcolati iter %d, ind %d, intsamp %d \n", iter, ind, intsamp);	
		//delay_file <<"    " <<t <<"     " <<delay <<"     "  <<intsamp << "    " <<frac_delay <<"\n";
		if ( abs(frac_delay) >=  numeric_limits<double>::epsilon() )
		{
			//if (ind==2)
			//{printf(" siamo nel primo if ! %d, %d \n", iter, ind);}
			int Row = round(frac_delay*128);
			if ( Row == 128)
			{
				s_out[ind] = s_ing[plus+ind+intsamp+1];
			}
			else
			{
				complex<float> s_out_summ = 0; 
				for (int sample=0; sample<64; sample++)
				{
					s_out_summ+= s_ing[plus+ind+intsamp-31+sample]*Fvec[Row*64+63-sample];
				}
				s_out[ind]=s_out_summ;
			}
		}
		else
		{	
			s_out[ind]=s_ing[plus+ind+intsamp];
		}
	}
	return 0;
}



