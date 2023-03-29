#include "correlator_utils.h"

// check pesi


int check_pesi(double ac_1, double ac_2, complex<double> C12, complex<double> r12, complex<double> r21, PowerData &low, PowerData &high)
{
		
	// ---------- LOW SNR -------------------------------------------------------------------------
        	
	double c1 = sqrt(norm(r12)/norm(C12));
        double c2 = sqrt(norm(r21)*norm(C12));
        double x;
        double x0 = 0.5*ac_2;

        double err = 1;
        while ( err > pow(10,-12) )
        {
                double f3 = 1 - exp((x0 - ac_2)/x0) - c1*(ac_2 - x0);
                double df3 = - exp((x0 - ac_2)/x0)*(ac_2/(x0*x0)) + c1;

                x = x0 - f3/df3;

                err = abs(x-x0);

                x0 = x;
        }
	
	low.n2 = x;
	low.p2 = ac_2 - low.n2;
	low.n1 = ac_1/(1+log(low.p2/(low.p2-c2)));
	low.p1 = ac_1 - low.n1;
	
	low.w1 = 1;
	low.w2 = (C12)*(complex<double> (low.n1/low.p1/low.n2, 0));
	double LW = sqrt(norm(low.w1)+norm(low.w2));

	low.w1 = low.w1/LW;
	low.w2 = low.w2/LW;

	/*
	// combine
	vector< complex<float> > CombinedLow;
	CombinedLow.resize(s1.size());
	for (int ind=start; ind<end; ind++)
	{
		CombinedLow[ind] = s1[ind]*(complex<float>(low.w1))/float(LW) + s2[ind]*(complex<float>(low.w2))/float(LW);
	}	
	
	// correlate s1 with s_combined
	int amp=2;
	vector< complex<float> > Lr_1c;
	vector<int> Lind_1c;
	cross_correlation(nthreads, amp, s1, CombinedLow, start, end, Lr_1c, Lind_1c);
	low.r1c = norm(Lr_1c[amp]);	
	*/	

	
	// ---------- HIGH SNR --------------------------------------------------------------------------
	

	double d = sqrt(norm(r12));
	high.p2 = sqrt(norm(C12))/d;
	high.p1 = sqrt(norm(C12))*d;
	high.n1 = ac_1 - high.p1;
	high.n2 = ac_2 - high.p2;
	
	high.w1 = 1;
        high.w2 = (C12)*(complex<double> (high.n1/high.p1/high.n2, 0));
	double HW = sqrt(norm(high.w1)+norm(high.w2));

	high.w1 = high.w1/HW;
	high.w2 = high.w2/HW;
	
	/*
	// combine
	vector< complex<float> > CombinedHigh;
	CombinedHigh.resize(s1.size());
	for (int ind=start; ind<end; ind++)
	{
		CombinedHigh[ind] = s1[ind]*(complex<float>(high.w1))/float(HW) + s2[ind]*(complex<float>(high.w2))/float(HW);
	}	
	
		
	// correlate s1 with s_combined
	vector< complex<float> > Hr_1c;
	vector<int> Hind_1c;
	cross_correlation(nthreads, amp, s1, CombinedHigh, start, end, Hr_1c, Hind_1c);
	high.r1c = norm(Hr_1c[amp]);
	*/	

	// ------------------------------------------------------------------------------------------------------------
	
	return 0;
}

