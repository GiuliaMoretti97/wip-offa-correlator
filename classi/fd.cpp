#include <iostream>
#include <cmath>
#include <fstream>
#include <string>
 #include <sstream>
#include <cstring>
#include <sstream>
#include <vector>
#include <complex>
#include <algorithm>
#include <ctime>
#include <omp.h>
#include <chrono>
#include <stdlib.h>
#include <bitset>
#include <iomanip>
using namespace std;
#include "spline.h"
#include "FDD_classes.h"
#include <Eigen/Dense>
#include "../correlatore_nuovo/classi/TimeTag/TimeTag_module.h"
const double clight =  299792.458; //Km/s

int main()
{
	double t0_master = 27545.9999973257; 	//seconds after mid of rdef file
	double pps = 20; 			//Hz
	int numseconds = 60;
	int nsamples = pps*numseconds;
	int n;
	
	string MG_file = "../FDFILES/MG11_EXMO_S0542_2018_157_073800_FD";
	string CB_file = "../FDFILES/CB11_EXMO_S0542_2018_157_073800_FD";
			
	ofstream MG_rho ("../FDFILES/rho_1");
	ofstream CB_rho ("../FDFILES/rho_2");
	ofstream MG_time ("../FDFILES/time_1");
	ofstream CB_time ("../FDFILES/time_2");
	ofstream dynamics ("../FDFILES/dynamics");

	MG_rho.precision(15);
	CB_rho.precision(15);
	MG_time.precision(15);
	CB_time.precision(15);
	dynamics.precision(15);
	
	// create epoch
	vector<double> epochs;
	epochs.resize(nsamples);
	for (int i=0; i<nsamples; i++)
	{
		epochs[i] = t0_master + double(i)/pps;
	}
	
	// FUNCTION CALL ---------------------------------------------------------------------------------------------------
	
	vector< vector<double> > dyn_coeff;
	//FDFile_interpolator(FD1, FD2, t0_master, numseconds, dyn_coeff);
	FDFile_interpolator(MG_file, CB_file, t0_master, numseconds, dyn_coeff);
	
	// -----------------------------------------------------------------------------------------------------------------
	
	for (int i=0; i<numseconds; i++)
	{
		dynamics << dyn_coeff[i][0] <<"		" <<dyn_coeff[i][3] <<"		" <<dyn_coeff[i][2] <<"		" <<dyn_coeff[i][1] <<endl; 
	}
	
	
	/*	
	n = FD1.data.timetag.size();

	// intial time tag
	int yy_1, month_1, dd_1, hh_1, mm_1;
        int yy_2, month_2, dd_2, hh_2, mm_2;
        double ss_1, ss_2;
        sscanf(FD1.header.initial_timetag, "%d/%d/%d %d:%d:%.3f", &yy_1, &month_1, &dd_1, &hh_1, &mm_1, &ss_1);
        sscanf(FD2.header.initial_timetag, "%d/%d/%d %d:%d:%.3f", &yy_2, &month_2, &dd_2, &hh_2, &mm_2, &ss_2);


	printf("\n ********** print check ********** \n");
	
	printf("SPACECRAFT ID 1 AND 2 \n");
	cout<< FD1.header.spacecraft_ID[0] <<FD1.header.spacecraft_ID[1] <<FD1.header.spacecraft_ID[2] <<FD1.header.spacecraft_ID[3] <<endl; 
	cout<< FD2.header.spacecraft_ID[0] <<FD2.header.spacecraft_ID[1] <<FD2.header.spacecraft_ID[2] <<FD2.header.spacecraft_ID[3] <<endl; 
	
	printf("FD1 stations 1 and 2 = %d, %d \n", FD1.header.station_id, FD1.header.station2_id);
	printf("FD2 stations 1 and 2 = %d, %d \n", FD2.header.station_id, FD2.header.station2_id);
	
	printf("quasar_ID 1 and 2 : \n");
	cout<< FD1.header.quasar_ID[0] <<FD1.header.quasar_ID[1] <<FD1.header.quasar_ID[2] <<FD1.header.quasar_ID[3] <<FD1.header.quasar_ID[4] <<endl;
	cout<< FD2.header.quasar_ID[0] <<FD2.header.quasar_ID[1] <<FD2.header.quasar_ID[2] <<FD2.header.quasar_ID[3] <<FD2.header.quasar_ID[4] <<endl;

	printf("Quasar RA :			fd1 = %f, fd2 = %f \n", FD1.header.quasar_RA, FD2.header.quasar_RA);
	printf("Quasar DEC :			fd1 = %f, fd2 = %f \n", FD1.header.quasar_DEC, FD2.header.quasar_DEC);
	printf("Quasar RA_sigma :		fd1 = %f, fd2 = %f \n", FD1.header.quasar_RA_sigma, FD2.header.quasar_RA_sigma);
	printf("Quasar DEC_sigma :		fd1 = %f, fd2 = %f \n", FD1.header.quasar_DEC_sigma, FD2.header.quasar_DEC_sigma);
	printf("Quasar unc_corr :		fd1 = %f, fd2 = %f \n", FD1.header.quasar_unc_corr, FD2.header.quasar_unc_corr);
	printf("Quasar SC_ST_QUA_angle :	fd1 = %f, fd2 = %f \n", FD1.header.SC_ST_QUA_angle, FD2.header.SC_ST_QUA_angle);
	printf("Quasar SUN_ST_SC_angle :	fd1 = %f, fd2 = %f \n", FD1.header.SUN_ST_SC_angle, FD2.header.SUN_ST_SC_angle);
	printf("MAX_D_1W_Delay_Error :		fd1 = %f, fd2 = %f \n", FD1.header.MAX_D_1W_Delay_Error, FD2.header.MAX_D_1W_Delay_Error);
	printf("Tropospheric moedel :		fd1 = %d, fd2 = %d \n", FD1.header.tropo_model, FD2.header.tropo_model);
	
	printf("Initial DATE 1 : %d/%d/%d %d:%d:%.3f \n", yy_1, month_1, dd_1, hh_1, mm_1, ss_1);
	printf("Initial DATE 2 : %d/%d/%d %d:%d:%.3f \n", yy_2, month_2, dd_2, hh_2, mm_2, ss_2);
	
	printf("Check vector size = %d , %d \n", FD1.data.timetag.size(), FD2.data.timetag.size());
	
	for (int i=0; i<n; i++)
	{
		MG_rho << FD1.data.SC_1W_R[i];
		CB_rho << FD2.data.SC_1W_R[i];
		MG_time << FD1.data.timetag[i];
		CB_time << FD2.data.timetag[i];
	}
	*/

	return 0;
}
