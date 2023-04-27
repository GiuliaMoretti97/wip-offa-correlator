#include "FDD_classes.h"
#include "spline.h"
const double clight = 299792.458; //Km/s

int FDFile_interpolator(string file_1, string file_2, double t0, int numseconds, vector< vector<double> > &dyn_coeff)
{

	// create FDD_File class
	FDD_File FD1(file_1);
	FDD_File FD2(file_2);
	
	vector<double> epochs;
	int pps = 20;
	int nn = pps*numseconds;


	//open files 	
	FD1.file.open(FD1.filename, ios_base::in);
	FD2.file.open(FD2.filename, ios_base::in);
	
	// read files
	FD1.read();
	FD2.read();

	// make spline 
	FD1.make_spline();
	FD2.make_spline();
	
	double ti;
	double rho_a;
	double rho_b;
	double tau;
	double dtau;
	vector<double> tau_stream;
	
	for (int ind=0; ind<nn; ind++)
        {
           
                ti = t0 + double(ind)/double(pps);
                rho_a = ( FD1.SPLINE(ti) );
		epochs.push_back(ti);


                tau = 0.0;
                dtau = 1.3;
                while ( abs(dtau) > 10e-13)
                {
                        rho_b = FD2.SPLINE(ti+tau);
                        dtau = (rho_b-rho_a)/clight - tau;
                        tau += dtau;
                }

                        tau_stream.push_back(tau);

        }

	dyn_coeff.resize(numseconds, vector<double>(4));
	vector<double> x;
        vector<double> y;
        int i0, iL;
        for (int sec=0; sec<numseconds; sec++)
        {
                x = {};
                y = {};
                i0 = sec*pps;
                iL = i0 + pps;

                for (int i=i0; i<iL; i++)
                {
                        x.push_back(epochs[i]);
                        y.push_back(tau_stream[i]);
                }

                double a, b, c;
                parabola_coefficients(y, x, a, b, c);
                dyn_coeff[sec][0] = epochs[i0];
		dyn_coeff[sec][1] = a;
                dyn_coeff[sec][2] = b;
                dyn_coeff[sec][3] = c;
        }
	
	/*
	int n = FD1.data.timetag.size();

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
	*/

	return 0;
}
