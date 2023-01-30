#include <vector>
#include <complex> 

// -------------------------------------------------------- OUTPUT struct (check) -------------------------------------------------------------------

struct outputFSC 
	{	
		vector< complex<float> > combined_signal;
		vector<double> timetag;
		vector<double> maxCorr;
		vector<double> PhiRes;
		vector<double> TauRes;
		vector<double> SNR_1;
		vector<double> SNR_2;
		vector<double> SNR_C;

	};


//---------------------------------------------------------- CLASSES ----------------------------------------------------------------------------------
