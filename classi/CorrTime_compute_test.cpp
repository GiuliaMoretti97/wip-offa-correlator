#include "CorrTime.h"
// --------------------------------------------------------------------------------------------------------------------------------------

int main()
{
	string input_path = "./input_corr.txt";
	ifstream input_file (input_path);
	FILE * fp;
	fp = fopen("./output/output_corr.txt","w");	
	vector<double> rs;
	vector<double> sn0;
	vector<double> midx;
	vector<double> fs;
	
	// ----------- READING -----------------------------------
	string line;
	stringstream ss_line;
	double value;
	int n;
	int c;
	
	n = 0;
	while(getline(input_file, line))
	{
		c = 0;
		ss_line << line;
		while(ss_line >> value)
		{
			switch (c)
			{
				case 0:
				rs.push_back(value);
				break;

				case 1:
				sn0.push_back(value);
				break;

				case 2:
				midx.push_back(value);
				break;

				case 3:
				fs.push_back(value);
				break;
			}

			c++;
		}
		ss_line.clear();
		n++;
	}
	
	// ------------------------------------------------------
	printf("size n = %d \n", n);
	
	vector<double> esn0;
	vector<double> b;
	vector<double> T;
	vector<double> TT;
	vector<double> Loss;
	vector<double> SNRcorr;
	double sn0_1;
	double sn0_2;
	esn0.resize(n);
	T.resize(n);
	TT.resize(n);
	Loss.resize(n);
	b.resize(n);
	SNRcorr.resize(n);

	for (int i=0; i<n; i++)
	{
		// set data 
		if ( sin(midx[i]) != 1)
		{
			b[i] = 4.0*rs[i];
		}
		else
		{
			printf("GMSK at %d \n",i);
			b[i] = fs[i];
		}
		esn0[i]  = sn0[i] - 10*log10(rs[i]);
		sn0_1 = sn0[i] - 10*log10(2.0);
		sn0_2 = sn0[i] - 10*log10(2.0);
		
		// CORR TIME AND SNR COMPUTE -----------------------------------------------------------
		CorrTime_compute(esn0[i], rs[i],  midx[i], b[i], T[i], Loss[i]);		

		SNRcorr[i] = SNRcorr_compute(sn0_1, sn0_2, midx[i], rs[i], b[i], T[i]);
		
		// -------------------------------------------------------------------------------------
		// output file
		fprintf(fp, "%-10.3f\t%10.3f\t%.12f\t\t%f\t\t%.12f\t\t%.12f\t\t%.6f\t\t%.6f  \n", rs[i], sn0[i], midx[i], fs[i], T[i], 1/T[i], Loss[i], SNRcorr[i]);
	}

	
	

	
	return 0;
}
