#include "utils.h"
#include "spline.h"

// ---------- FDD_Header ------------------------------------------------------------------------

class FDD_Header
{
	public:
	char spacecraft_ID[4];
	int station_id;
	int station2_id;
	char quasar_ID[5];
	double quasar_RA;
	double quasar_DEC;
	double quasar_RA_sigma;
	double quasar_DEC_sigma;
	double quasar_unc_corr;
	double SC_ST_QUA_angle;
	double SUN_ST_SC_angle;
	double MAX_D_1W_Delay_Error;
	int tropo_model;
	char initial_timetag[24];
};

// ---------- FDD_Data --------------------------------------------------------------------------

class FDD_Data
{
	public:
	vector<double> timetag;			//timetag
	vector<double> SC_1W_R; 		//range
	vector<double> SC_1W_RR; 		//range rate
	vector<double> SC_1W_RRR;		//range rate rate
	vector<double> SC_EL;			//elevation
	vector<double> SC_AZ;			//azimuth
	vector<double> SC_J2000_X;		// x
	vector<double> SC_J2000_Y; 		// y
	vector<double> SC_J2000_Z; 		// z
	vector<double> SC_J2000_VX;		// vx
	vector<double> SC_J2000_VY;		// vy
	vector<double> SC_J2000_VZ; 		// vz
	vector<double> D_1W_QUA_delay_ST_ST2;	
	vector<double> D_1W_QUA_delayR_ST_ST2;
	vector<double> QUA_EL;			// quazar el
	vector<double> QUA_AZ;			// quazar az
};

// ---------- FDD_File --------------------------------------------------------------------------

class FDD_File
{
	
	public:
	string filename;
	fstream file;
	FDD_Header header;
	FDD_Data   data;
	tk::spline SPLINE;

	FDD_File() {};
	FDD_File(string name) : filename(name) {};
	
	int read();
	int make_spline();

	//write(self)
	
	
};
int FDFile_interpolator(string file_1, string file_2, double t0, int numseconds, vector< vector<double> > &dyn_coeff);

//int FDFile_interpolator(FDD_File &FD1, FDD_File &FD2, double t0, int numseconds, vector< vector<double> > &dyn_coeff);
