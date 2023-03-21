#include "correlator_utils.h" 
#include "../../ReadFilesFunc/read_utils.h"
#include <math.h>

int fs = 50000;      //Hz
int secpc = 60;      //60sec

double rho_ii(double ac, double x)
{
	double g = exp(-x)*( (1+2*x)*( cyl_bessel_i(0,x) ) + 2*x*cyl_bessel_i(1,x) );
	double f = 2*sqrt(ac/(1+(2*x))/pi)*g;
	
	return f;
}

double rho_ij(double ac, double x1, double x2)
{
	double g = exp(-x1)*( cyl_bessel_i(0,x1) + cyl_bessel_i(1,x1) );
	double f = 2*sqrt(ac/(1+2*x2)/pi)*sqrt(4*x1*x2)*g;
	return f;
}

double rho_ji(double ac, double x1, double x2)
{
	double g = exp(-x2)*( cyl_bessel_i(0,x2) + cyl_bessel_i(1,x2) );
	double f = 2*sqrt(ac/(1+2*x1)/pi)*sqrt(4*x1*x2)*g;
	return f;
}



int main()
{	
	
	fstream I1 ("./output_files/i1.bin", ios::out | ios::binary);	
	fstream I2 ("./output_files/i2.bin", ios::out | ios::binary);	
	fstream Q1 ("./output_files/q1.bin", ios::out | ios::binary);	
	fstream Q2 ("./output_files/q2.bin", ios::out | ios::binary);
		
	//------------------------------------------------ reading input files -------------------------------------------------------------- 
	
	PATHS paths;
	ifstream input_path_file ("./input_path_filtered.txt");		//offa_1 Low snr	
	//ifstream input_path_file ("./input_offa_2.txt");		//offa_2 Mid snr
	//ifstream input_path_file ("./input_offa_3.txt");		//offa_3 High snr fc=0
	//ifstream input_path_file ("./input_offa_3a.txt");		//offa_3 High snr
	//ifstream input_path_file ("./input_offa_4.txt");		//offa_4 Low snr 2bit
	
	read_input_path(input_path_file, paths);
	
	ifstream i1_file (paths.path_to_i1_file);
	ifstream q1_file (paths.path_to_q1_file);
	ifstream i2_file (paths.path_to_i2_file);
	ifstream q2_file (paths.path_to_q2_file);
	ifstream dyn_file (paths.path_to_dyn_file);
	ifstream phi1_file (paths.path_to_phi1_file);
	ifstream phi2_file (paths.path_to_phi2_file);
	ifstream pf_file (paths.path_to_pf_file);
	
	//read all samples 
	vector<int> i1, i2, q1, q2;
	read_2byte_vect(i1_file, i1);	
	read_2byte_vect(i2_file, i2);	
	read_2byte_vect(q1_file, q1);	
	read_2byte_vect(q2_file, q2);

	vector< complex<float> > s1;
	vector< complex<float> > s2;
	vector< complex<float> > u1;
	vector< complex<float> > u2;
	s1.resize(i1.size());
	s2.resize(i1.size());
	u1.resize(i1.size());
	u2.resize(i1.size());

	int start=0;
	int end=i1.size();

	// ho diviso per due
	for (int ind=0; ind<i1.size(); ind++)
	{
		s1[ind] = complex<float> ( float(i1[ind])/2, float(q1[ind])/2);
		u1[ind] = complex<float> ( float(sign(i1[ind])), float(sign(q1[ind])) );
		s2[ind] = complex<float> ( float(i2[ind])/2, float(q2[ind])/2);
		u2[ind] = complex<float> ( float(sign(i2[ind])), float(sign(q2[ind])) );

	}
	
	
	// standard deviation
	complex<double> sigma_1;
	complex<double> sigma_u1;
	complex<double> sigma_2;
	complex<double> sigma_u2;
	standard_deviation(s1, start, end, sigma_1);
	standard_deviation(u1, start, end, sigma_u1);
	standard_deviation(s2, start, end, sigma_2);
	standard_deviation(u2, start, end, sigma_u2);
	//printf(" sigma_1 = (%f, %f)     sigma_2 = (%f, %f) \n", real(sigma_1), imag(sigma_1), real(sigma_2), imag(sigma_2));
	
	// autocorrelation
	double ac_1, ac_2;
	autocorrelation(s1, start, end, ac_1);
	autocorrelation(s2, start, end, ac_2);
	printf(" ac_1 = %.12f , ac_2 = %.12f \n", ac_1, ac_2);

		
	// cross correlation (non normalizzata)
	int ampcorr = 0;
	
	double p11;
	vector< complex<double> > C11;
	vector<int> nc11;
	cross_correlation(nthreads, ampcorr, u1, s1, start, end, C11, nc11);
	p11 = sqrt(norm(C11[ampcorr]));
	printf("complex p11 = (%f, %f) \n", real(C11[ampcorr]), imag(C11[ampcorr]));
	
	ampcorr = 0;			
	double p22;
	vector< complex<double> > C22;
	vector<int> nc22;
	cross_correlation(nthreads, ampcorr, u2, s2, start, end, C22, nc22);
	p22 = sqrt(norm(C22[ampcorr]));
	printf("complex p22 = (%f, %f) \n", real(C22[ampcorr]), imag(C22[ampcorr]));

	ampcorr = 0;
        double p12;
        vector< complex<double> > C12;
        vector<int> nc12;
        cross_correlation(nthreads, ampcorr, u1, s2, start, end, C12, nc12);
        p12 = sqrt(norm(C12[ampcorr]));
	printf("complex p12 = (%f, %f) \n", real(C12[ampcorr]), imag(C12[ampcorr]));

	ampcorr = 0;
        double p21;
        vector< complex<double> > C21;
        vector<int> nc21;
        cross_correlation(nthreads, ampcorr, u2, s1, start, end, C21, nc21);
        p21 = sqrt(norm(C21[ampcorr]));
	printf("complex p21 = (%f, %f) \n", real(C21[ampcorr]), imag(C21[ampcorr]));

	vector<double> x;
	x.resize(10000*5);
	for (int ind=0; ind<x.size(); ind++)
	{
		x[ind] = ind*0.001;
	}
	
	double rho_11;
	double rho_22;
	double rho_12;
	double rho_21;
	rho_11 = rho_ii(ac_1, 0.1);
	rho_22 = rho_ii(ac_2, 0.1);
	rho_12 = rho_ij(ac_2, 0.1, 0.1);
	rho_21 = rho_ji(ac_1, 0.1, 0.1);

	printf("rho_11 = %f \n", rho_11);
	printf("rho_22 = %f \n", rho_22);
	printf("rho_12 = %f \n", rho_12);
	printf("rho_21 = %f \n", rho_21);

	int L = 10;
	double M[L][L];

	double m1, m2, m3, m4;
	for (int row=0; row<L; row++)
	{
		for(int col=0; col<L; col++)
		{
			m1 = rho_ii(ac_1, x[row]) - p11;
			m2 = rho_ii(ac_2, x[col]) - p22;
			m3 = rho_ij(ac_2, x[row], x[col]) - p12;
			m4 = rho_ji(ac_1, x[row], x[col]) - p21;
			
			M[row][col] = pow(m1,2) + pow(m2,2) + pow(m3,2) + pow(m4,2);

		}
	}


	//------------------------------------------------------------------------------------------------------------------------------------

	/*
	// teorici per SN01 = 40 dB
	
	//double SN01 = pow(10, 40/10); //dB
	//double SNR_1 = SN01/fs;
	double SNR_1 = pow(10, 3/10);
	double n1 = ac_1/(1+SNR_1);
	double p1 = ac_1 - n1;
	double maxcorr = sqrt(norm(CC[ind_max]))/(sqrt(norm(sigma_1*conj(sigma_2))));
	double p2 = maxcorr*maxcorr*ac_1*ac_2/p1;
	double n2 = ac_2 - p2;
	*/

	// -------------------------------------------------------------------------------------------------------------------------------------
	
	printf("\n Risultati: \n");
	printf(" ac_1 = %f , ac_2 = %f \n", ac_1, ac_2);
	printf(" p11 = %.12f \n", p11);
	printf(" p22 = %.12f \n", p22);
	printf(" p12 = %.12f \n", p12);
	printf(" p21 = %.12f \n", p21);
		
	/*
	//printf("\n Valori con SN01 = 40 dB \n");
	printf("\n Valori con SNR_1 = 3 dB \n");
	printf("N1 = %e \n", n1);
	printf("N2 = %e \n", n2);
	printf("P1 = %e \n", p1);
	printf("P2 = %e \n", p2);
	*/

	return 0;
}
