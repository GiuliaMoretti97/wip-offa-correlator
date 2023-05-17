#include<algorithm> 
#include "./pesi/pesi_utils.h"
#include "./ReadFilesFunc/read_utils.h"

int nthreads = 16;
int ampcorr = 0;

int main()
{	
	
		
	omp_set_num_threads(nthreads);
		
	// INPUT SET -------------------------------------------------------------------------------------------------------------
	
	string path_s1 = "/home/giulia/TESTCORRWEIGHT4/station_1";
	string path_s2 = "/home/giulia/TESTCORRWEIGHT4/station_2";
	
	ifstream s1_file (path_s1);
       	ifstream s2_file (path_s2);
	
	int nbits = 8;
	int Fs = 30000;
	int nsamples = Fs*6000;
	int nintervals = 60;
	double Tcorr = 100;
	int samples_per_interval = Tcorr*double(Fs);


	vector<double> i1;
	vector<double> q1;
	read_signal(s1_file, nsamples, i1, q1);

	vector<double> i2;
	vector<double> q2;
	read_signal(s2_file, nsamples, i2, q2);
		

	// create
	vector< complex<float> > s1;
	vector< complex<float> > s2;
	s1.resize(nsamples);
	s2.resize(nsamples);
	vector< complex<float> > x1;
	vector< complex<float> > x2;
	x1.resize(nsamples);
	x2.resize(nsamples);

		#pragma omp parallel for
		for (int samp=0; samp<nsamples; samp++)
		{
			s1[samp] = complex<float> (float(i1[samp])/2.0, float(q1[samp])/2.0);
			s2[samp] = complex<float> (float(i2[samp])/2.0, float(q2[samp])/2.0);
			x1[samp] = complex<float> (sign( float(i1[samp])), sign( float(q1[samp])));
			x2[samp] = complex<float> (sign( float(i2[samp])), sign( float(q2[samp])));

		}
	
	// ----------------------------------------------------------------------------------------------------------------------

	vector<double> SNR1;
	vector<double> SNR2;
	vector<double> AC1;
	vector<double> AC2;
	double SNR1_mean = 0.0;
	double SNR2_mean = 0.0;
	double PN1_mean = 0.0;
	double PN2_mean = 0.0;
	double w1_mean = 0.0;
	double w2_mean = 0.0;
	vector<double> PN1;
	vector<double> PN2;
	vector<double> PS1;
	vector<double> PS2;
	vector<double> W1;
	vector<double> W2;
	AC1.resize(nintervals);
	AC2.resize(nintervals);
	SNR1.resize(nintervals);
	SNR2.resize(nintervals);
	PN1.resize(nintervals);
	PN2.resize(nintervals);
	PS1.resize(nintervals);
	PS2.resize(nintervals);
	W1.resize(nintervals);
	W2.resize(nintervals);
	

	auto T1 = chrono::steady_clock::now();	
	int start;
	int end;
	double ac1, ac2;
	double p11, p22, p12, p21;
	double w1, w2;
	int spi = samples_per_interval;
	for (int ind=0; ind<nintervals; ind++)
	{
		
		
		printf(" >>> doing Interval num %d \n", ind);

		start = ind*samples_per_interval;
		end = start + samples_per_interval;
	
		// ac1 ac2
		autocorrelation(s1, start, end, ac1);
		autocorrelation(s2, start, end, ac2);
		AC1[ind] = ac1;
		AC2[ind] = ac2;
		
		// p11
		ampcorr = 0;
		vector< complex<double> > CC_11;
		vector<int> nc_11;
		cross_correlation(nthreads, ampcorr, x1, s1, start, end, CC_11, nc_11);
		p11 = sqrt(norm(CC_11[ampcorr]));

		// p22
		ampcorr = 0;
		vector< complex<double> > CC_22;
		vector<int> nc_22;
		cross_correlation(nthreads, ampcorr, x2, s2, start, end, CC_22, nc_22);
		p22 = sqrt(norm(CC_22[ampcorr]));
	
		// p12
		ampcorr = 0;
		vector< complex<double> > CC_12;
		vector<int> nc_12;
		cross_correlation(nthreads, ampcorr, x1, s2, start, end, CC_12, nc_12);
		p12 = sqrt(norm(CC_12[ampcorr]));
		
		// p21
		ampcorr = 0;
		vector< complex<double> > CC_21;
		vector<int> nc_21;
		cross_correlation(nthreads, ampcorr, x2, s1, start, end, CC_21, nc_21);
		p21 = sqrt(norm(CC_21[ampcorr]));

		//printf("ac1 = %.6f, ac2 = %.6f \n", ac1, ac2);
		//printf("p11 = %.6f, p22 = %.6f \n", p11, p22);
		//printf("p12 = %.6f, p21 = %.6f \n", p12, p21);
		
		// minimize function --------------------------------------------------------------
		double snr1, snr2, pn1, pn2;
		if (nbits == 8)
		{
			weights_8bit(ac1, ac2, p11, p22, p12, p21, snr1, snr2, pn1, pn2);
			//weights_2bit(ac1, ac2, p11, p22, p12, p21, snr1, snr2, pn1, pn2);
		}
		else
		{
			//weights_2bit(ac1, ac2, p11, p22, p12, p21, snr1, snr2, pn1, pn2);
		}
		// --------------------------------------------------------------------------------

		SNR1[ind] = snr1;
		SNR2[ind] = snr2;
		PN1[ind] = pn1;
		PN2[ind] = pn2;
		PS1[ind] = snr1*pn1;
		PS2[ind] = snr2*pn2;
		W1[ind] = sqrt(snr1/pn1)/sqrt( snr1/pn1 + snr2/pn2 );
		W2[ind] = sqrt(snr2/pn2)/sqrt( snr1/pn1 + snr2/pn2 );

		//printf("snr_1 = %.6f, snr_2 = %.6f \n", snr1, snr2);
		
		// weights
		
		SNR1_mean += snr1;
		SNR2_mean += snr2;
		PN1_mean += pn1;
		PN2_mean += pn2;


	}


	auto T2 = chrono::steady_clock::now();

	auto elapsed_21 = std::chrono::duration_cast<std::chrono::microseconds>(T2- T1).count();

	printf(" \n EAPSED TIME = %.6f microseconds \n", double(elapsed_21));


	printf("\n... creating output files...\n ");

	// output files
	ofstream snr1_file ("./snr1.txt");
	ofstream snr2_file ("./snr2.txt");
	ofstream pn1_file ("./pn1.txt");
	ofstream pn2_file ("./pn2.txt");
	ofstream ac1_file ("./ac1.txt");
	ofstream ac2_file ("./ac2.txt");

	for (int ind=0; ind<nintervals; ind++)
	{
		snr1_file << SNR1[ind] <<endl;
		snr2_file << SNR2[ind] <<endl;
		pn1_file <<PN1[ind] <<endl;
		pn2_file <<PN2[ind] <<endl;
		ac1_file << AC1[ind] <<endl;
		ac2_file <<AC2[ind] <<endl;
	}
	
	SNR1_mean = SNR1_mean/nintervals;
	SNR2_mean = SNR2_mean/nintervals;
	PN1_mean = PN1_mean/nintervals;
	PN2_mean = PN2_mean/nintervals;
	
	double SNR1_median, SNR2_median;
	double w1_median, w2_median;
	double PN1_median, PN2_median;
	sort(SNR1.begin(), SNR1.end());
	sort(SNR2.begin(), SNR2.end());
	sort(PN1.begin(), PN1.end());
	sort(PN2.begin(), PN2.end());
	sort(W1.begin(), W1.end());
	sort(W2.begin(), W2.end());
	if (nintervals % 2 == 0)
	{
		SNR1_median = (SNR1[nintervals/2 - 1] + SNR1[nintervals/2])/2.0;
		SNR2_median = (SNR2[nintervals/2 - 1] + SNR2[nintervals/2])/2.0;
		PN1_median = (PN1[nintervals/2 - 1] + PN1[nintervals/2])/2.0;
		PN2_median = (PN2[nintervals/2 - 1] + PN2[nintervals/2])/2.0;
		w1_median = (W1[nintervals/2 - 1] + W1[nintervals/2])/2.0;
		w2_median = (W2[nintervals/2 - 1] + W2[nintervals/2])/2.0;
	}
	else
	{		
		SNR1_median = SNR1[nintervals/2];
		SNR2_median = SNR2[nintervals/2];
		PN1_median = PN1[nintervals/2];
		PN2_median = PN2[nintervals/2];
		w1_median = W1[nintervals/2];
		w2_median = W2[nintervals/2];
	}	
	
	double wnorm = sqrt( (SNR1_mean/PN1_mean) + (SNR2_mean/PN2_mean) );
	w1_mean = sqrt(SNR1_mean/PN1_mean)/wnorm;
	w2_mean = sqrt(SNR2_mean/PN2_mean)/wnorm;
	
	printf(" \n ***** Mean RESULTS ***** \n");
	printf("SNR1_mean = %.6f \n", SNR1_mean);
	printf("SNR2_mean = %.6f \n", SNR2_mean);
	printf("PN1_mean =  %.6f \n", PN1_mean);
	printf("PN2_mean =  %.6f \n", PN2_mean);
	printf("w1_mean =   %.6f \n", w1_mean);
	printf("w2_mean =   %.6f \n", w2_mean);
	printf("\n ***** Median RESULTS ***** \n");
	printf("SNR1_median = 	%.6f \n", SNR1_median);
	printf("SNR2_median = 	%.6f \n", SNR2_median);
	printf("PN1_median = 	%.6f \n", PN1_median);
	printf("PN2_median = 	%.6f \n", PN2_median);
	printf("w1_median = 	%.6f \n", w1_median);
	printf("w2_median = 	%.6f \n", w2_median);


	printf("\n Last interval values: \n");
	printf("ac1 = %.6f \n", ac1);
	printf("ac2 = %.6f \n", ac2);
	printf("p11 = %.6f \n", p11);
	printf("p22 = %.6f \n", p22);
	printf("p12 = %.6f \n", p12);
	printf("p21 = %.6f \n", p21);

	
	
	return 0;
}

