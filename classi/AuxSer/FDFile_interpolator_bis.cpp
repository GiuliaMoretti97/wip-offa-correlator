#include "FDD_classes.h"
#include "spline.h"

const double clight = 299792.458; //Km/s

// FDFile_interpolator
// INPUT:
// 	string file_1				FD_file_1 name
// 	string file_2				FD_file_1 name
// 	TimeTag timetag0			Initial TimeTag of the RDEF files
//	int numseconds				num of seconds to return 
// OUTPUT:	
// 	vector< vector<double> > &dyn_coeff	list of the dynamics coefficients

int FDFile_interpolator_bis(FDD_File &FD1, FDD_File &FD2, InitObject &init, DataFlow &data_flow_1, DataFlow &data_flow_2)
{
	TimeTag timetag0;
	timetag0.year = data_flow_1.records[0].header.timetag0_year;
	timetag0.doy = data_flow_1.records[0].header.timetag0_doy;
	timetag0.sod = data_flow_1.records[0].header.timetag0_sod;
	timetag0.pico = data_flow_1.records[0].header.timetag0_pico;

	int numseconds = init.time_span;

	vector<double> epochs;
	int pps = 20;
	int nn = pps*numseconds;

	// read files
	FD1.read();
	FD2.read();
	
	cout <<"FD1.header.initial_timetag : " <<FD1.header.initial_timetag <<endl;	
	cout <<"FD2.header.initial_timetag : " <<FD2.header.initial_timetag <<endl;	
	// make spline 
	FD1.make_spline();
	FD2.make_spline();


	// intial time tag
	int yy_1, month_1, dd_1, hh_1, mm_1;
        int yy_2, month_2, dd_2, hh_2, mm_2;
        char sss_1[6];
        char sss_2[6];
	double ss_1, ss_2;
	int loy;
        TimeTag tt1;
        TimeTag tt2;
	sscanf(FD1.header.initial_timetag, "%d/%d/%d %d:%d:%s", &yy_1, &month_1, &dd_1, &hh_1, &mm_1, sss_1);
        sscanf(FD2.header.initial_timetag, "%d/%d/%d %d:%d:%s", &yy_2, &month_2, &dd_2, &hh_2, &mm_2, sss_2);
	ss_1 = atof(sss_1);
	ss_1 = atof(sss_2);
	printf("yy_1 = %d, month_1 = %d, dd_1 = %d, hh_1 = %d, mm_1 = %d, ss_1 = %5.3f \n", yy_1, month_1, dd_1, hh_1, mm_1, ss_1);
	printf("yy_2 = %d, month_2 = %d, dd_2 = %d, hh_2 = %d, mm_2 = %d, ss_2 = %5.3f \n", yy_2, month_2, dd_2, hh_2, mm_2, ss_2);

	// Initial TimeTag of the FD (FD1 = FD2)
	tt1.year = yy_1;
	tt1.doy = dd_1;
	for (int m=0; m<month_1-1; m++)
	{
		tt1.doy += monthL[m];
	}
	if (is_leap_year(yy_1, loy) && month_1>2)
	{
		tt1.doy = tt1.doy + 1;
	}
	tt1.sod = (hh_1*3600) + (mm_1*60) + floor(ss_1);
	tt1.pico = (ss_1 - floor(ss_1))*pow(10,12);

	// diff from TimeTag_FD and TimeTag_RDEF
	int diffsec;
	double diffpico;
	diff_TimeTag(tt1, timetag0, diffsec, diffpico);
	
	double t0 = double(tt1.sod) + double(diffsec) + double(tt1.pico)*pow(10,-12) + double(diffpico)*pow(10,-12);
	double dt = double(diffsec) + double(diffpico)*pow(10,-12);
	
	int idx0 = round((dt)/0.1);
	int idxL = idx0 + round(numseconds/0.1);
			
	// MEAN ELEVATION IN THE CHUNK
	double mean_EL_1 = 0.0;
	double mean_EL_2 = 0.0;
	for (int i=idx0; i<idxL; i++)
	{	
		mean_EL_1 += FD1.data.SC_EL[i];
		mean_EL_2 += FD2.data.SC_EL[i];
	}
	mean_EL_1 = mean_EL_1/double(idxL-idx0); 
	mean_EL_2 = mean_EL_2/double(idxL-idx0); 
	//printf("MEAN ELEVATION FROM FD: %.6f, %.6f \n", mean_EL_1, mean_EL_2);

	// Interpolation ---------------------------------------------------------------------------------------------------------------- 
	
	double ti;
	double rho_a;
	double rho_b;
	double tau;
	double dtau;
	vector<double> tau_stream;
	epochs = {};
	tau_stream = {};	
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
	
	vector< vector<double> > dyn_coeff;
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
	
	// set DATA FLOW ----------------------------------------------------------------------------------------------------------------
	
	data_flow_1.records.resize(numseconds);
	data_flow_2.records.resize(numseconds);
	
	// dynamics
	for (int sec=0; sec<numseconds; sec++)
	{
		data_flow_1.records[sec].header.dynamics_polynomial[0] = 0.0;	
		data_flow_1.records[sec].header.dynamics_polynomial[1] = 0.0;	
		data_flow_1.records[sec].header.dynamics_polynomial[2] = 0.0;

		data_flow_2.records[sec].header.dynamics_polynomial[0] = dyn_coeff[sec][3];	
		data_flow_2.records[sec].header.dynamics_polynomial[1] = dyn_coeff[sec][2];	
		data_flow_2.records[sec].header.dynamics_polynomial[2] = dyn_coeff[sec][1];
	}	
	
	// carrier offset and carrier rate
	double FLO_1, FLO_2, dFLO_1, dFLO_2, Ft;
	FLO_1 = data_flow_1.records[0].header.RFtoCHfreq + data_flow_1.records[0].header.phase_polynomial[1];
	FLO_2 = data_flow_2.records[0].header.RFtoCHfreq + data_flow_2.records[0].header.phase_polynomial[1];
	dFLO_1 = 2*data_flow_1.records[0].header.phase_polynomial[2];
	dFLO_2 = 2*data_flow_2.records[0].header.phase_polynomial[2];
	Ft = FLO_1/(1.0 - (FD1.data.SC_1W_RR[idx0]/clight));
	
	if (init.comb_scheme == ssc)
	{
		data_flow_1.chunk_header.carrier_offset = 0.0;
		data_flow_1.chunk_header.carrier_rate  = -Ft*FD1.data.SC_1W_RRR[idx0]/(clight*1000.0) - dFLO_1;
		data_flow_2.chunk_header.carrier_offset = Ft*(1 - (FD2.data.SC_1W_RR[idx0]/clight)) - FLO_2;
		data_flow_2.chunk_header.carrier_rate  = -Ft*FD2.data.SC_1W_RRR[idx0]/(clight*1000.0) - dFLO_2;
	}
	else if ( init.comb_scheme == FFSC)
	{
		data_flow_1.chunk_header.carrier_offset = 0.0;	
		data_flow_1.chunk_header.carrier_rate = 0.0;	
		data_flow_2.chunk_header.carrier_offset = 0.0;	
		data_flow_2.chunk_header.carrier_rate = 0.0;
		
	}
	else if ( init.comb_scheme == SFSC)
	{
		
		data_flow_1.chunk_header.carrier_offset = 0.0;	
		data_flow_2.chunk_header.carrier_offset = 0.0;	
		data_flow_1.chunk_header.carrier_rate = -Ft*FD1.data.SC_1W_RRR[idx0]/(clight*1000.0) - dFLO_1;
		data_flow_2.chunk_header.carrier_rate = -Ft*FD2.data.SC_1W_RRR[idx0]/(clight*1000.0) - dFLO_2;
	}
	
	// weights by G/T table
	// TO DO
	data_flow_1.chunk_header.weight = sqrt(2.0)/2.0; 
	data_flow_2.chunk_header.weight = sqrt(2.0)/2.0;
       	
	/* //temporaneo 	
	// implementation of G/T table
	double Loss_1, Loss_2, T1, T2;
	Loss_1 = linear_fit(FD1.tw.El_Loss, FD1.tw.Loss, mean_EL_1);	//dB
	Loss_2 = linear_fit(FD2.tw.El_Loss, FD2.tw.Loss, mean_EL_2);	//dB
	T1 = linear_fit(FD1.tw.El_Temp, FD1.tw.Temp, mean_EL_1);	//K
	T2 = linear_fit(FD2.tw.El_Temp, FD2.tw.Temp, mean_EL_2);	//K
	double G1 = FD1.tw.Gain - Loss_1;				//dB
	double G2 = FD2.tw.Gain - Loss_2;				//dB
	double G1_lin = pow(10.0, G1/10.0);				//linear
	double G2_lin = pow(10.0, G2/10.0);				//linear
	double Wnorm = sqrt( G1_lin/T1/T1 + G2_lin/T2/T2 );	
	data_flow_1.chunk_header.weight = sqrt(G1_lin)/T1/Wnorm;	//w1
	data_flow_2.chunk_header.weight = sqrt(G2_lin)/T2/Wnorm;	//w2
	
	printf("\n *** TABLES RESULTS *** \n");
	cout <<"Loss_1	[dB]=" <<Loss_1 <<endl;
	cout <<"Loss_2	[dB]=" <<Loss_2 <<endl;
	cout <<"T1	[K]=" <<T1 <<endl;
	cout <<"T2	[K]=" <<T2 <<endl;
	cout <<"G1	[dB]=" <<G1 <<endl;
	cout <<"G2	[dB]=" <<G2 <<endl;
	cout <<"G1_lin	    =" <<G1_lin <<endl;
	cout <<"G2_lin	    =" <<G2_lin <<endl;
	cout <<"Wnorm 	    =" <<Wnorm <<endl;
	cout <<"w1 	= " <<data_flow_1.chunk_header.weight <<endl;
	cout <<"w2 	= " <<data_flow_2.chunk_header.weight <<endl;
	*/
	
	/*	
	printf("\n *** Check FREQUENCIES *** \n");
	printf("dt and idx0 = %f, %d \n", dt, idx0);
	printf("rho_dot_1 =  \t %.6f Km/s\n", FD1.data.SC_1W_RR[idx0]);
	printf("rho_dot_2 =  \t %.6f Km/s\n", FD2.data.SC_1W_RR[idx0]);
	printf("rho_ddot_1 = \t %.6f m/s/s\n", FD1.data.SC_1W_RRR[idx0]);
	printf("rho_ddot_2 = \t %.6f m/s/s\n", FD2.data.SC_1W_RRR[idx0]);
	printf("Ft = 	     \t %.6f Hz\n", Ft);
	printf("FLO_1 =      \t %.6f Hz\n", FLO_1);	
	printf("dFLO_1 =     \t %.6f Hz/s\n", dFLO_1);	
	printf("FLO_2 =      \t %.6f Hz\n", FLO_2);	
	printf("dFLO_2 =     \t %.6f Hz/s\n", dFLO_2);	
	*/

	// ------------------------------------------------------------------------------------------------------------------------------
	
		
	int n = FD1.data.timetag.size();

	// intial time tag
        //sscanf(FD1.header.initial_timetag, "%d/%d/%d %d:%d:%f", &yy_1, &month_1, &dd_1, &hh_1, &mm_1, &ss_1);
        //sscanf(FD2.header.initial_timetag, "%d/%d/%d %d:%d:%f", &yy_2, &month_2, &dd_2, &hh_2, &mm_2, &ss_2);

	/*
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
	printf("Initial DATE 1 : %d/%d/%d %d:%d:%f \n", yy_1, month_1, dd_1, hh_1, mm_1, ss_1);
	printf("Initial DATE 2 : %d/%d/%d %d:%d:%f \n", yy_2, month_2, dd_2, hh_2, mm_2, ss_2);
	
	printf("Check vector size = %d , %d \n", FD1.data.timetag.size(), FD2.data.timetag.size());
	*/
	
	
	return 0;
}
