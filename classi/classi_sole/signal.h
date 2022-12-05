//signal class

class signal{

`	//input
	char station_id;
	enum station;
	vector< complex<float> > samples;
	double Fsampling;
	double T0;
	vector< vector<double> > phaseLO_polynomial;
	vector<double> phaseLO_T0;
	double nominal_frequency;
	enum modulation_scheme;
	double modulation_index;
	double subcarrier_frequency;
	double symbol_rate;
	double N0;
	
	//input-output
	double SNR;
	vector<double> pll_phase;
	vector< complex<float> > samples_interpolated;
	vector< complex<float> > samples_rotated;
	vector< complex<float> > fft_filtered;
	vector< complex<float> > samples_stopped;
	
	//methods
	int autocorrelate();
	int pll();
	int filter();
	

};









}
