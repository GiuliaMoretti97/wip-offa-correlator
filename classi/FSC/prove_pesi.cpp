#include "module_FSC.h" 

int fs = 50000;      //Hz
int secpc = 60;      //60sec

int main()
{	
	
	fstream I1 ("./output_files/i1.bin", ios::out | ios::binary);	
	fstream I2 ("./output_files/i2.bin", ios::out | ios::binary);	
	fstream Q1 ("./output_files/q1.bin", ios::out | ios::binary);	
	fstream Q2 ("./output_files/q2.bin", ios::out | ios::binary);
		
	//------------------------------------------------ reading input files -------------------------------------------------------------- 
	
	PATHS paths;
	ifstream input_path_file ("./input_path_filtered.txt");		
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
	s1.resize(i1.size());
	s2.resize(i1.size());

	int start=0;
	int end=i1.size();

	for (int ind=0; ind<i1.size(); ind++)
	{
		s1[ind] = complex<float> ( float(i1[ind]), float(q1[ind]));
		s2[ind] = complex<float> ( float(i2[ind]), float(q2[ind]));
	}

	// standard deviation
	complex<float> sigma_1;
	complex<float> sigma_2;
	standard_deviation(s1, start, end, sigma_1);
	standard_deviation(s2, start, end, sigma_2);
	
	// autocorrelation
	float ac_1, ac_2;
	autocorrelation(s1, start, end, ac_1);
	autocorrelation(s2, start, end, ac_2);

		
	// cross correlation (non normalizzata)
	int ampcorr = 16;
	vector< complex<float> > CC;
	vector<int> nc;
	cross_correlation(nthreads, ampcorr, s1, s2, start, end, CC, nc);
		
        vector<float> CCnorm;
        CCnorm.resize(CC.size());
        for (int i=0; i<CC.size(); i++)
        {	
		//CC[i] = CC[i]/(sigma_1*conj(sigma_2));
		CCnorm[i] =  sqrt(norm(CC[i]));         //module
        }

        int ind_max = max_element(CCnorm.begin(), CCnorm.end()) - CCnorm.begin();
        float CC_max = CCnorm[ind_max];
	float phi = atan2( imag(CC[ind_max]), real(CC[ind_max]));
	double C12 = double(CC_max);

	// r12
	complex<float> r12;
	complex<float> r21;
	r12 = 0.0;
	r21 = 0.0;
	for (int ind=0; ind<s1.size(); ind++)
	{
		r12 += (s1[ind]/s2[ind]);
		r21 += (s2[ind]/s1[ind]);
	}
	r12 = r12/float(s1.size());
	r21 = r21/float(s1.size());
	
	// ---------- LOW SNR -------------------------------------------------------------------------
	double N2;
	double c1 = sqrt(norm(r12)/norm(C12));
	double c2 = sqrt(norm(r21)*norm(C12));
	double x;
	double iniziale = 0.8*ac_2;
	double x0 = iniziale; //valore iniziale
	
	vector<double> XN2;
	
	double err = 1;
	while ( err > pow(10,-12) ) 
	{
		double f3 = 1 - exp((x0 - ac_2)/x0) - c1*(ac_2 - x0);
		double df3 = - exp((x0 - ac_2)/x0)*(ac_2/(x0*x0)) + c1;
		
		x = x0 - f3/df3;	
		//cout << "x = " <<x <<endl;

		XN2.push_back(x);
		
		err = abs(x-x0);

		x0 = x;
	}	
	
	N2 = x;
	
	ofstream XN2_file ("./output_txt/XN2_file");
	XN2_file.precision(12);
	for (int ind=0; ind<XN2.size(); ind++)
	{
		XN2_file << XN2[ind] <<endl;
	}
	
	double P2;
	P2 = ac_2 - N2;
	double snr1;
	snr1 = log(P2/(P2-c2));
	double N1;
	N1 = ac_1/(1+snr1);
	double P1;
	P1 = ac_1 - N1;

	// pesi
	double w1;
	complex<double> w2;
	w1 = 1;
	w2 = complex<double>(CC[ind_max])*(complex<double> (N1/P1/N2, 0));
	double normW = sqrt(norm(w1)+norm(w2));
	// combined
	vector< complex<float> > sc;
	sc.resize(i1.size());
	for (int ind=0; ind<i1.size(); ind++)
	{	
		//sc[ind] = float(w1)*s1[ind] + complex<float>(w2)*s2[ind];
		sc[ind] = float(w1/normW)*s1[ind] + complex<float>(w2)/float(normW)*s2[ind];
	}

	// correlate s1 vs sc
	vector< complex<float> > r1c;
	vector<int> n1c;
	cross_correlation(nthreads, ampcorr, s1, sc, start, end, r1c, n1c);
	complex<float> R1c;
	
	R1c = r1c[ampcorr]; //in mezzo	


	// ---------- HIGH SNR ------------------------------------------------------------------------------------------------------------
	
	double d = sqrt(norm(r12));
	double Hp2 = sqrt(norm(C12))/d;
	double Hp1 = sqrt(norm(C12))*d;
	double Hn1 = ac_1 - Hp1;
	double Hn2 = ac_2 - Hp2;
	//pesi
	double Hw1 = 1;
	complex<double> Hw2;
	Hw2 = complex<double>(CC[ind_max])*(complex<double> (Hn1/Hp1/Hn2, 0));
	double HnormW = sqrt(norm(Hw1) + norm(Hw2)); 
	
	// combine
	vector< complex<float> > Hsc;
        Hsc.resize(i1.size());
        for (int ind=0; ind<i1.size(); ind++)
        {
                //Hsc[ind] = float(Hw1)*s1[ind] + complex<float>(Hw2)*s2[ind];
                Hsc[ind] = float(Hw1/HnormW)*s1[ind] + complex<float>(Hw2)/float(HnormW)*s2[ind];
        }
	
	// correlate s1 vs sc
	vector< complex<float> > Hr1c;
        vector<int> Hn1c;
        cross_correlation(nthreads, ampcorr, s1, Hsc, start, end, Hr1c, Hn1c);
        complex<float> H_R1c;
        H_R1c = Hr1c[ampcorr]; //in mezzo



	
	//------------------------------------------------------------------------------------------------------------------------------------

	// teorici per SN01 = 40 dB
	
	double SN01 = pow(10, 40/10); //dB
	double SNR_1 = SN01/fs;
	double n1 = ac_1/(1+SNR_1);
	double p1 = ac_1 - n1;
	double maxcorr = sqrt(norm(CC[ind_max]))/(sqrt(norm(sigma_1*conj(sigma_2))));
	double p2 = maxcorr*maxcorr*ac_1*ac_2/p1;
	double n2 = ac_2 - p2;

	// -------------------------------------------------------------------------------------------------------------------------------------
	
	printf("\n Massimo della funzione di correlazione \n");
	printf(" sigma_1 = (%f, %f)	sigma_2 = (%f, %f) \n", real(sigma_1), imag(sigma_1), real(sigma_2), imag(sigma_2));
	printf(" ac_1 = %f , ac_2 = %f \n", ac_1, ac_2);
	printf("CC_max_complex = (%f,%f), CC_max_norm  = %f \n", real(CC[ind_max]), imag(CC[ind_max]), CC_max);
	printf(" phase of CC_max  = %f rad \n ", phi);
	printf(" r12  = (%e, %e), r12_norm = %e \n ", real(r12), imag(r12), sqrt(norm(r12)));
	printf(" r21  = (%e, %e), r21_norm = %e \n ", real(r21), imag(r21), sqrt(norm(r21)));
	
	printf("\n Risultati LOW SNR \n");
	printf("N1 = %e \n", N1);
	printf("N2 = %e \n", N2);
	printf("P1 = %e \n", P1);
	printf("P2 = %e \n", P2);
	printf("R1c = (%e, %e) , modulo = %.6f \n", real(R1c), imag(R1c), sqrt(norm(R1c)));	
	printf(" w1 = (%f, %f)   w2 = (%f, %f) \n", real(w1), imag(w1), real(w2), imag(w2));	

	printf("\n Risultati HIGH SNR \n");
	printf("N1 = %e \n", Hn1);
	printf("N2 = %e \n", Hn2);
	printf("P1 = %e \n", Hp1);
	printf("P2 = %e \n", Hp2);
	printf("R1c = (%e, %e) , modulo = %.6f \n", real(H_R1c), imag(H_R1c), sqrt(norm(H_R1c)));
	printf(" w1 = (%f, %f)   w2 = (%f, %f) \n", real(Hw1), imag(Hw1), real(Hw2), imag(Hw2));

	printf("\n Valori con SN01 = 40 dB \n");
	printf("N1 = %e \n", n1);
	printf("N2 = %e \n", n2);
	printf("P1 = %e \n", p1);
	printf("P2 = %e \n", p2);

	ofstream NP_file ("./output_txt/NP_file");
	NP_file.precision(12);	
	NP_file <<iniziale <<"\n" <<N1 <<"\n" <<N2 <<"\n" <<P1 <<"\n" <<P2 <<"\n" <<err <<endl;



	return 0;
}
