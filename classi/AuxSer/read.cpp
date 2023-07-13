#include "FDD_classes.h"

int FDD_File::read()
{
	// open file
	fstream file;
	file.open(filename, std::ios::in);

	
	
	if (file.is_open())
	{
		cout <<"FD file pos = " << file.tellg() <<endl;
	}
	

	// READING 
	
	string line;		//line
	stringstream ss_line;
	int l;			//line iterator
	int c;			//column iterator
	int char_idx;
	int temp; 		//integer value
	double dtemp;		//double value
	int value[2];	
	string word;

	double t0;			// seconds from midnight of initial time tag
	//int yy, month, dd, hh, mm;
	//double ss;
	
	data.timetag = {};
	data.SC_1W_R = {};
	data.SC_1W_RR = {};
	data.SC_1W_RRR = {};
	data.SC_EL = {};
	data.SC_AZ = {};
	data.SC_J2000_X = {};
	data.SC_J2000_Y = {};
	data.SC_J2000_Z = {};
	data.SC_J2000_VX = {};
	data.SC_J2000_VY = {};
	data.SC_J2000_VZ = {};
	data.D_1W_QUA_delay_ST_ST2 = {};
	data.D_1W_QUA_delayR_ST_ST2 = {};
	data.QUA_EL = {};
	data.QUA_AZ = {};

	l = 0;
	while(getline(file,line))
	{
		l ++; //ad a line
		//cout << "line = " << l <<endl;

		if (l<15)
		{
			switch (l) 
			{ 

				case 1:
				// spacecraft id ----------------------------------------------------------------------------
				char_idx = 0;
				while(char_idx<4)
				{
					header.spacecraft_ID[char_idx] = line.at( line.length() - 1 - 3 + char_idx) ;
					char_idx ++;
				}
				break;
				// --------------------------------------------------------------------------------------------	
				case 2:
				// second line station id
				word = "";
				ss_line << line;
				char_idx = 0;
				while( !ss_line.eof())
				{	
					ss_line >> word;
					if ( stringstream(word) >> temp )
					{
						value[char_idx] = temp;
						char_idx ++;
					}
				}
				if (value[0] == 1)
				{
					header.station_id = value[1];
				}
				else 
				{
					header.station2_id = value[1];
				}
				ss_line.clear();
				break;
				// ---------------------------------------------------------------------------------------------
				case 3:
				word = "";
				// st1 id
				ss_line << line;
				char_idx = 0;
				temp = 0;
				while( !ss_line.eof())
				{	
					ss_line >> word;
					if ( stringstream(word) >> temp )
					{
						value[char_idx] = temp;
						char_idx ++;
					}
				}
				
				if (value[0] == 1)
				{
					header.station_id = value[1];
				}
				else 
				{
					header.station2_id = value[1];
				}
				ss_line.clear();
				break;
				// ---------------------------------------------------------------------------------------------
				case 4:
				// quasar id;
				char_idx = 0;
				while(char_idx<5)
				{
					header.quasar_ID[char_idx] = line.at( line.length() - 1 - 4 + char_idx);
					char_idx++;
				}	
				break;
				// ---------------------------------------------------------------------------------------------
				case 5:
				// Quasar Right Ascension (deg)
				word = "";
				ss_line << line;
				dtemp = 0.0;
				while(!ss_line.eof())
				{
					ss_line >> word;
					if( stringstream(word) >> dtemp)
					{
						header.quasar_RA = dtemp;
					}
				}
				ss_line.clear();
				break;
				// -------------------------------------------------------------------------------------------------
				case 6:
				// Quasar Declination (deg)
				word = "";
				ss_line << line;
				dtemp = 0.0;
				while(!ss_line.eof())
				{
					ss_line >> word;
					if( stringstream(word) >> dtemp)
					{
						header.quasar_DEC = dtemp;
					}
				}
				ss_line.clear();
				break;
				// -----------------------------------------------------------------------------------------------------
				case 7:
				//Quasar Right Ascension sigma (arcsec)
				word = "";
				ss_line << line;
				dtemp = 0.0;
				while(!ss_line.eof())
				{
					ss_line >> word;
					if( stringstream(word) >> dtemp)
					{
						header.quasar_RA_sigma = dtemp;
					}
				}
				ss_line.clear();
				break;
				// ----------------------------------------------------------------------------------------------------
				case 8:
				// Quasar Declination sigma (arcsec)
				word = "";
				ss_line << line;
				dtemp = 0.0;
				while(!ss_line.eof())
				{
					ss_line >> word;
					if( stringstream(word) >> dtemp)
					{
						header.quasar_DEC_sigma = dtemp;
					}
				}
				ss_line.clear();
				break;
				// -----------------------------------------------------------------------------------------------------
				case 9:
				// Quasar Uncertainty Correlation
				word = "";
				ss_line << line;
				dtemp = 0.0;
				while(!ss_line.eof())
				{
					ss_line >> word;
					if( stringstream(word) >> dtemp)
					{
						header.quasar_unc_corr = dtemp;
					}
				}
				ss_line.clear();
				break;
				// ---------------------------------------------------------------------------------------------------------
				case 10:
				//Spacecraft-Station#2-Quasar angle (deg)
				word = "";
				ss_line << line;
				dtemp = 0.0;
				while(!ss_line.eof())
				{
					ss_line >> word;
					if( stringstream(word) >> dtemp)
					{
						header.SC_ST_QUA_angle = dtemp;
					}
				}
				ss_line.clear();
				break;
				// ------------------------------------------------------------------------------------------------------------
				case 11:
				//Sun-Station#2-Quasar angle (deg)
				word = "";
				ss_line << line;
				dtemp = 0.0;
				while(!ss_line.eof())
				{
					ss_line >> word;
					if( stringstream(word) >> dtemp)
					{
						header.SUN_ST_SC_angle = dtemp;
					}
				}
				ss_line.clear();
				break;
				// ------------------------------------------------------------------------------------------------------------
				case 12:
				//Maximum expected differential one-way S/C delay error due to S/C position uncertainty (ns)
				word = "";
				ss_line << line;
				dtemp = 0.0;
				while(!ss_line.eof())
				{
					ss_line >> word;
					if( stringstream(word) >> dtemp)
					{
						header.MAX_D_1W_Delay_Error = dtemp;
					}
				}
				ss_line.clear();
				break;
				// --------------------------------------------------------------------------------------------------------------
				case 13:
				// Tropospheric model
				word = "";
				ss_line << line;
				temp = 0.0;
				while(!ss_line.eof())
				{
					ss_line >> word;
					if( stringstream(word) >> temp)
					{
						header.tropo_model = temp;
					}
				}
				ss_line.clear();
				break;
				// -------------------------------------------------------------------------------------------------------------
				case 14:
				// void
				break;
			
			}
		}
		else
		{
			//DATA
				
			//save initial timetag
			if (l==15)
			{
			 	for(int i=0; i<24; i++)
				{
					header.initial_timetag[i] = line.at(i);
					//header.initial_timetag[i] = line[i];

				}
				
				
				int yy, month, dd, hh, mm;
				double ss;
				char sss[6];
				sscanf(header.initial_timetag, "%d/%d/%d %d:%d:%s", &yy, &month, &dd, &hh, &mm, sss);
				ss = atof(sss);
				
				t0 = (3600.0*double(hh)) + (60.0*double(mm)) + double(ss); 
				cout <<"t0 " <<t0 <<endl;

			}
		
			line.erase(0,23);
			
			data.timetag.push_back( t0 + double(l-15)*0.1 ); 
			
			
			ss_line << line;

			c = 0;
			dtemp = 0.0;
			while (ss_line >> dtemp)
			{
				//cout <<"c = " <<c <<endl;
				switch (c)
				{
						
					case 0:
					// range
					data.SC_1W_R.push_back(dtemp);
					break;
					// ------------------------------------------------------------
					case 1:
					//range rate	
					data.SC_1W_RR.push_back(dtemp);
					break;
					// -----------------------------------------------------------
					case 2:
				        //range rate rate
					data.SC_1W_RRR.push_back(dtemp);
					break;
					// ------------------------------------------------------------
					case 3:
					// elevation
					data.SC_EL.push_back(dtemp);
					break; 
					// ------------------------------------------------------------
					case 4:
					// azimuyh
					data.SC_AZ.push_back(dtemp);
					break;
					// ------------------------------------------------------------
					case 5:
					// x
					data.SC_J2000_X.push_back(dtemp);
					break;
					// -------------------------------------------------------------
					case 6:
					// y 
					data.SC_J2000_Y.push_back(dtemp);
					break;
					// ------------------------------------------------------------
					case 7:
					// z
					data.SC_J2000_Z.push_back(dtemp);
					break;
					// ------------------------------------------------------------
					case 8:
					// vx
					data.SC_J2000_VX.push_back(dtemp);
					break;
					// ------------------------------------------------------------
					case 9:
					// vy 
					data.SC_J2000_VY.push_back(dtemp);
					break;
					// ------------------------------------------------------------
					case 10:
					// vz
					data.SC_J2000_VZ.push_back(dtemp);
					break;
					// -----------------------------------------------------------
					case 11:
					// mistero_1
					data.D_1W_QUA_delay_ST_ST2.push_back(dtemp);
					break;
					// ------------------------------------------------------------
					case 12:
					// mistero_2
					data.D_1W_QUA_delayR_ST_ST2.push_back(dtemp);
					break;
					// -----------------------------------------------------------
					case 13:
					// quazar elevation
					data.QUA_EL.push_back(dtemp);
					break;
					// ----------------------------------------------------------
					case 14:
					// quazar azimuth
					data.QUA_AZ.push_back(dtemp);
					break;

				}
				
				c++;	
			}
			ss_line.clear();


			
		}

		
	}
	
	file.close();

	return 0;

}
