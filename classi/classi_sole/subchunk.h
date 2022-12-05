//subchunk

class subchunk {
	
	//input
	class * signal_1;
       	class * signal_2;
	class * settings;
	double dt_reg;
	int start;
	int end;
	int isubchunk;
	class * fd;
	bool correlate_TF;
	bool update_w_TF;

	//input-outpu
	double w1;
	double w2;
	double phase_res;
	double delay_res;
	
	//output
	vector<double> AP_delay;
	class * signal_c;
	double SNR1;
	double SNR2;
	double SNRc;
	double amp1;
	double amp2;
	double N1;
	double N2;
	double maxcorr;

	//methods
	int compute_delay();
	int timeInterpolation();
	int fringeRotation();
	int signalsAlignment;
	int combination();
	int tauphaseUpdate();
	int computeSNRs();
	int weightsUpdate();

};
