#include "routines.h"

//elaborazione di un secondo di dati  con CUDA --> polyphase filter + fringe rotation + combination
//polyphase filter senza uso di shared memory (conv. semplice)
//uso di array (non vectors)
//uso di cudaMemalloc() e malloc()
// nb --> ho dovuto usare malloc() per sig1 e sig2 altrimenti non riesco a usarli fuori dal kernel
//piccola ottimizzazione matematica per diminuire i tempi del kernel

#define eps pow(10,-16) //eps

float N01= pow(10, -30.11298/10); //noise spectrum station1
int block_dim = 128;
int grid_dim = 128;

__constant__ double dyn_a[1], dyn_b[1], dyn_c[1];
__constant__ double PHI0_1[1], FLO_1[1], PHI0_2[1], FLO_2[1];
__device__ float F[128*64];


//-----kernel-------------------------------------------------------------------------------------------------------------------------
// INPUTS --> i1, i2, q1, q2, w1, w2
// OUTPUTS --> i_comb, q_comb, i_rot, q_roti, i_int, q_int, delta_phi

__global__ void signals(int * d_N, int * d_NA, int * d_sec, float * i1, float * i2, float * q1, float * q2,  float * w1, float * w2, float * i_comb, float * q_comb, float * i_rot, float * q_rot, float * i_int, float * q_int, double * delta_phi)
{
	
	int N = *d_N;
	int NA = *d_NA;
	int sec = *d_sec;
	double  pi=3.141592653589793; //pi greco (NON MODIFICARE)

	int tid = threadIdx.x + blockIdx.x*blockDim.x;
	double t;
	double delay;
	int intsamp;
	double frac_delay;
	int row;
	__shared__ float auxF[64];


	while (tid < NA)
	{
		t = (double) tid/N; //t sample
		delay = dyn_a[0]*(t*t) + dyn_b[0]*t + dyn_c[0]; //delay
		intsamp = floor((double)delay*N);
		frac_delay = ((double)delay*N) - intsamp;

		row = round(frac_delay*128);

		//delta_phi[tid] = (FLO_2[0] - FLO_1[0])*t[tid];
		delta_phi[tid] = PHI0_2[0] - PHI0_1[0] + (2*pi*(FLO_2[0] - FLO_1[0])*t) + 2*pi*FLO_2[0]*(delay);
		//printf("phase = %f ", delta_phi[tid]);
			
		for (int i=0; i<64; i++)
		{
			auxF[i] = F[64*row+63-i];
		}

		//Polyphase Filter
		if ( abs( frac_delay >= eps ) )
		{
			//esegui il filtro polifase
			if ( row == 128 )
			{
				//compione interpolato = campione successivo
				i_int[tid] = i2[tid+intsamp+1];
				q_int[tid] = q2[tid+intsamp+1];


			}
			else 
			{
				float i_term = 0;
				float q_term = 0;
				for (int col=0; col<64; col++)
				{
					i_term +=  i2[tid+intsamp-31+col]*(auxF[col]);
					q_term +=  q2[tid+intsamp-31+col]*(auxF[col]);


				}
				i_int[tid] = i_term;
				q_int[tid] = q_term;

			}
		}
		else
		{	
			//campione interpolato = campione stesso 
			i_int[tid] = i2[tid+intsamp];
			q_int[tid] = q2[tid+intsamp];


		}
		


		//fringe rotation
		double seno = 0;
		double coseno = 0;
		sincos(*delta_phi, &seno, &coseno);
		i_rot[tid] = i_int[tid]*coseno - q_int[tid]*seno;
		q_rot[tid] = i_int[tid]*seno + q_int[tid]*coseno;

		//combination 
		i_comb [tid] = (*w1)*i1[tid] + (*w2)*i_rot[tid];
		q_comb [tid] = (*w1)*q1[tid] + (*w2)*q_rot[tid];

		tid += blockDim.x*gridDim.x;

		__syncthreads();
	}
}




//-------------------------------------------------------------------------------------------------------------------------------------------



//autocorrelation function
int auto_correlation(float * i, float * q, float &ac)
{
ac = 0;
int length = sizeof(*i)/sizeof(i[0]);
	for (int k=0; k<length; k++)
	{
	complex<float> s (i[k],q[k]);
	ac+=  real(s*conj(s))/length ;
	} 
return 0;
}


// main -----------------------------------------------------------------------------------------------------------------------------------
int main()
{

	int num; //num of samples 
	int na; //used num of sample
	int secs; //number of seconds 
	string path_s1, path_s2, path_dyn, path_F, path_fr1, path_fr2;
		
		
	struct correlator_inputs ci;	
	string option;
	cout<<"Enter one between \n test_2_Mhz \n 40_Mhz \n" <<endl;
	cin >> option;
	access_input(option, ci);

	num = ci.numero_campioni;
	na = ci.numero_campioni_usati;
	secs = ci.seconds;
	path_s1 = ci.path_to_s1;
	path_s2 = ci.path_to_s2;
	path_dyn = ci.path_to_dynamics;
	path_F = ci.path_to_F;
	path_fr1 = ci.path_to_fr1;
	path_fr2 = ci.path_to_fr2;
	
	int span;
	span = (double) 60*num/1000;

	//print info sul codice
	printf("\n --- INFO GENERALI ---\n"); 
	printf("elaborazione di un secondo di dati  con CUDA --> polyphase filter + fringe rotation + combination \n"	
	"polyphase filter senza uso di shared memory (conv. semplice) \n"
	"uso di array (non vectors) \n" 
        "uso di cudaMallocHost() e malloc()  \n ");
	printf("secs = %d \n", secs);
	printf("piccola ottimizzazione matematica per diminuire i tempi del kernel \n \n");
        printf("fc = %d \n", num);
	printf("num campioni usati = %d \n", na);
	printf("correlation span = %d \n ", span);
	printf("threads in a block  = %d , blocks in a grid = %d \n", block_dim, grid_dim);
	printf("kernel \n  INPUTS --> i1, i2, q1, q2, w1, w2 \n  OUTPUTS --> i_comb, q_comb, i_rot, q_roti, i_int, q_int, delta_phi \n");  

	

	//clock_t t0;
	//t0=clock();
	cudaEvent_t t0, t1, t2, t3, t4, t5, t6;
	cudaEventCreate(&t0);
	cudaEventCreate(&t1);
	cudaEventCreate(&t2);
	cudaEventCreate(&t3);
	cudaEventCreate(&t4);
	cudaEventCreate(&t5);
	cudaEventCreate(&t6);

	cudaEventRecord(t0,0);

	//allocate memory on the host for inputs 
	float *I1, *Q1, *I2, *Q2; 
	I1 = (float*) malloc( num*sizeof(float));
	I2 = (float*) malloc( num*sizeof(float));
	Q1 = (float*) malloc( num*sizeof(float));
	Q2 = (float*) malloc( num*sizeof(float));
	double *h_PHI0_1, *h_PHI0_2, *h_FLO_1, *h_FLO_2;
	cudaMallocHost( (void**) &h_PHI0_1, secs*sizeof(double));
	cudaMallocHost( (void**) &h_PHI0_2, secs*sizeof(double));
	cudaMallocHost( (void**) &h_FLO_1, secs*sizeof(double));
	cudaMallocHost( (void**) &h_FLO_2, secs*sizeof(double));
	double *h_dyn_a, *h_dyn_b, *h_dyn_c;
	cudaMallocHost( (void**) &h_dyn_a, secs*sizeof(double));
	cudaMallocHost( (void**) &h_dyn_b, secs*sizeof(double));
	cudaMallocHost( (void**) &h_dyn_c, secs*sizeof(double));
	float h_F[128*64];
	cudaMallocHost( (void**) &h_F, 128*64*sizeof(float));


	//allocate memory on the host for outputs 
	float *I_comb = (float*) malloc( na*sizeof(float) );
	float *Q_comb = (float*) malloc( na*sizeof(float) );
	float *I_rot = (float*) malloc( na*sizeof(float) );
	float *Q_rot = (float*) malloc( na*sizeof(float) );
	float *I_int = (float*) malloc( na*sizeof(float) );
	float *Q_int = (float*) malloc( na*sizeof(float) );
	double *Delta_Phi = (double*) malloc(na*sizeof(double));

	float w1, w2;
	w1 = 0.5;
	w2 = 0.5; 

	
	cudaEventRecord(t1,0);
	cudaEventSynchronize(t1); 

	float t01;
	cudaEventElapsedTime(&t01, t0, t1);
	
	// reading input files 
	ifstream station_data_1 (path_s1);
	ifstream station_data_2 (path_s2);
	ifstream frequency_1 (path_fr1);
	ifstream frequency_2 (path_fr2);
	ifstream dynamics (path_dyn);
	ifstream filter_matrix (path_F);
	
	read_bin_sig(station_data_1, I1, Q1);
        read_bin_sig(station_data_2, I2, Q2);
	read_frequency(frequency_1, h_PHI0_1, h_FLO_1);
	read_frequency(frequency_2, h_PHI0_2, h_FLO_2);
	read_dynamics(dynamics, h_dyn_a, h_dyn_b, h_dyn_c);
	read_polyphase_matrix(filter_matrix, h_F);

	//----------
	cudaEventRecord(t2,0);
	cudaEventSynchronize(t2); 

	float t12;
	cudaEventElapsedTime(&t12, t1, t2);
	
	// grid and block selection
	dim3 block(block_dim);
	dim3 grid(grid_dim);

	//declare device varaibles
	float *d_I1, *d_Q1, *d_I2, *d_Q2;
	float *d_I_comb, *d_Q_comb;
	float *d_w1, *d_w2;
	float *d_i_rot, *d_q_rot;
	float *d_i_int, *d_q_int;
	double *d_delta_phi;

	int *d_N;
        int *d_NA;
	int *d_sec;	

	//allocate memory on the device
	gpuErrchk( cudaMalloc( (void**) &d_I1, num*sizeof(float)) );
	gpuErrchk( cudaMalloc( (void**) &d_Q1, num*sizeof(float)) );
	gpuErrchk( cudaMalloc( (void**) &d_I2, num*sizeof(float)) );
	gpuErrchk( cudaMalloc( (void**) &d_Q2, num*sizeof(float)) );
	gpuErrchk( cudaMalloc( (void**) &d_I_comb, na*sizeof(float)) );
	gpuErrchk( cudaMalloc( (void**) &d_Q_comb, na*sizeof(float)) );
	gpuErrchk( cudaMalloc( (void**) &d_w1, sizeof(float)));
	gpuErrchk( cudaMalloc( (void**) &d_w2, sizeof(float)));
	gpuErrchk( cudaMalloc( (void**) &d_i_rot, na*sizeof(float)) );
	gpuErrchk( cudaMalloc( (void**) &d_q_rot, na*sizeof(float)) );
	gpuErrchk( cudaMalloc( (void**) &d_i_int, na*sizeof(float)) );
	gpuErrchk( cudaMalloc( (void**) &d_q_int, na*sizeof(float)) );
	gpuErrchk( cudaMalloc( (void**) &d_delta_phi, na*sizeof(double)) );
	
	gpuErrchk( cudaMalloc( (void**) &d_N, sizeof(int)) );
	gpuErrchk( cudaMalloc( (void**) &d_NA, sizeof(int)) );
	gpuErrchk( cudaMalloc( (void**) &d_sec, sizeof(int)) );



	//---	
	cudaEventRecord(t3,0);
	cudaEventSynchronize(t3);
	
	float t23;
	cudaEventElapsedTime(&t23, t2, t3);

	//copy var from host to device
	gpuErrchk( cudaMemcpy( d_I1, I1, num*sizeof(float), cudaMemcpyHostToDevice) );
	gpuErrchk( cudaMemcpy( d_Q1, Q1, num*sizeof(float), cudaMemcpyHostToDevice) );
	gpuErrchk( cudaMemcpy( d_I2, I2, num*sizeof(float), cudaMemcpyHostToDevice) );
	gpuErrchk( cudaMemcpy( d_Q2, Q2, num*sizeof(float), cudaMemcpyHostToDevice) );
	gpuErrchk( cudaMemcpy( d_w1, &w1, sizeof(float), cudaMemcpyHostToDevice));
	gpuErrchk( cudaMemcpy( d_w2, &w2, sizeof(float), cudaMemcpyHostToDevice));
	gpuErrchk( cudaMemcpy( d_N, &num, sizeof(int), cudaMemcpyHostToDevice));
	gpuErrchk( cudaMemcpy( d_NA, &na, sizeof(int), cudaMemcpyHostToDevice));
	gpuErrchk( cudaMemcpy( d_sec, &secs, sizeof(int), cudaMemcpyHostToDevice));

	//copy into constant memory 
	cudaMemcpyToSymbol(dyn_a, h_dyn_a, secs*sizeof(double));
	cudaMemcpyToSymbol(dyn_b, h_dyn_b, secs*sizeof(double));
	cudaMemcpyToSymbol(dyn_c, h_dyn_c, secs*sizeof(double));
	cudaMemcpyToSymbol(PHI0_1, h_PHI0_1, secs*sizeof(double));
	cudaMemcpyToSymbol(PHI0_2 ,h_PHI0_2, secs*sizeof(double));
	cudaMemcpyToSymbol(FLO_1 ,h_FLO_1, secs*sizeof(double));
	cudaMemcpyToSymbol(FLO_2 ,h_FLO_2, secs*sizeof(double));
	cudaMemcpyToSymbol(F ,h_F, 128*64*sizeof(float));
	
		
	//-----------
        cudaEventRecord(t4,0);
	cudaEventSynchronize(t4); 
	float t34;
 	cudaEventElapsedTime(&t34, t3, t4);

	//kernel interpolation + fringe rotation + combination  
	signals <<< grid, block >>> (d_N, d_NA, d_sec, d_I1, d_I2, d_Q1, d_Q2, d_w1, d_w2, d_I_comb, d_Q_comb, d_i_rot, d_q_rot, d_i_int, d_q_int, d_delta_phi);
	cudaDeviceSynchronize();

	//cuda free
	cudaFree(d_I1);
	cudaFree(d_I2);
	cudaFree(d_Q1);
	cudaFree(d_Q2);
	cudaFree(d_w1);
	cudaFree(d_w2);
	cudaFree(d_N);
	cudaFree(d_NA);
	cudaFree(d_sec);

	//----------
	cudaEventRecord(t5,0);
	cudaEventSynchronize(t5); 
	float t45;
	cudaEventElapsedTime(&t45, t4, t5);
	
	//copy results from device to host 
	gpuErrchk( cudaMemcpy( I_comb, d_I_comb, na*sizeof(float), cudaMemcpyDeviceToHost) );
	gpuErrchk( cudaMemcpy( Q_comb, d_Q_comb, na*sizeof(float), cudaMemcpyDeviceToHost) );
	gpuErrchk( cudaMemcpy( I_rot, d_i_rot, na*sizeof(float), cudaMemcpyDeviceToHost) );
	gpuErrchk( cudaMemcpy( Q_rot, d_q_rot, na*sizeof(float), cudaMemcpyDeviceToHost) );
	gpuErrchk( cudaMemcpy( I_int, d_i_int, na*sizeof(float), cudaMemcpyDeviceToHost) );
	gpuErrchk( cudaMemcpy( Q_int, d_q_int, na*sizeof(float), cudaMemcpyDeviceToHost) );
	gpuErrchk( cudaMemcpy( Delta_Phi, d_delta_phi, na*sizeof(double), cudaMemcpyDeviceToHost) );

	cudaEventRecord(t6,0);	
	cudaEventSynchronize(t6);
	float t56;
	cudaEventElapsedTime(&t56, t5, t6);
	
	float t_tot;
	cudaEventElapsedTime(&t_tot, t0, t6);
	cudaEventDestroy(t0);
	cudaEventDestroy(t1);
	cudaEventDestroy(t2);
	cudaEventDestroy(t3);
	cudaEventDestroy(t4);
	cudaEventDestroy(t5);
	cudaEventDestroy(t6);

	//device reset 
	cudaDeviceReset();
	
	//free device memory
	cudaFree(d_I_comb);
	cudaFree(d_Q_comb);
	cudaFree(d_i_rot);
	cudaFree(d_q_rot);
	cudaFree(d_i_int);
	cudaFree(d_q_int);

	//--------------------- correlator in CPU ----------------------------------------------------
	//operazioni su span  ms di dati

	//sigma
	float sigma_i1, sigma_i2, sigma_q1, sigma_q2;	
	standard_deviation(span, I1, sigma_i1);
	standard_deviation(span, Q1, sigma_q1);
	standard_deviation(span, I_rot, sigma_i2);
	standard_deviation(span, Q_rot, sigma_q2);
	complex<float> sigma_1 ( sigma_i1, sigma_q1 );	
	complex<float> sigma_2 ( sigma_i2, sigma_q2 );	
		
	//cross correlation
	int ampcorr = 6;
	int lc = 2*ampcorr+1;
	complex<float> * CC = (complex<float>*) malloc( lc*sizeof(complex<float>));
	cross_correlation(span, ampcorr, I1, Q1, I_rot, Q_rot, sigma_1, sigma_2, CC);
	
	vector<float> CC_norm;
	CC_norm.reserve(lc);
	vector<int> cc_points;
	cc_points.reserve(lc);
	//parabolic fitting of the correlation function
	for (int i=0; i<lc; i++)
	{ 
		CC_norm.push_back(sqrt(norm(CC[i])));
		cc_points.push_back(-ampcorr+i);

	}
	
	float max_value;
	int max_ind;
	max_element(CC_norm, max_value, max_ind);

	cout<< "massimi non interpolati = " <<max_value <<" a " <<max_ind <<endl;
	vector<int> maxCC_inds;
	vector<float> cc_pf;
	vector<int> time_pf;
	for (int i=0; i<lc; i++)
	{
		if (CC_norm[i] >=  max_value/2)
		{
			maxCC_inds.push_back(i); //indici che rispettano la condizione
		}

	}
	for (int i=maxCC_inds[0]; i <= maxCC_inds[maxCC_inds.size()-1]; i++)
        {
        	cc_pf.push_back(CC_norm[i]);
        	time_pf.push_back(cc_points[i]);
        }

	//check
	printf("punti che vado a interpolare con la parabola\n");
	for (int i=0; i<cc_pf.size(); i++)
	{
		printf("%f at %d \n",cc_pf[i],time_pf[i]);
	}


	float max_CC, tau_max;
	parabolic_fitting(cc_pf, time_pf, max_CC, tau_max);

	//autocorrelation
	float ac1, ac2, ac_comb;
	auto_correlation(I1, Q1, ac1);
	auto_correlation(I_rot, Q_rot, ac2);
	auto_correlation(I_comb, Q_comb, ac_comb);


	//calcolo dei pesi
	float N1=(float)N01*num;
	float SNR1,SNR2,SNR_comb;
	float P1 = ac1- N1;
	float A1=sqrt(P1);
	SNR1=P1/N1;
	float aux=SNR1/(1+SNR1);
	SNR2 = (pow(max_value,2))/(aux-(pow(max_value,2)));
	float N2=ac2/(1+SNR2);
	float P2=SNR2*N2;
	float A2=sqrt(P2);
	float Ncomb = (pow(w1,2))*N1 + (pow(w2,2))*N2;
	float Pcomb = ac_comb - Ncomb;
	SNR_comb = Pcomb/Ncomb;
	//weigths
	w1=A1/norm(sigma_1);
	w2=A2/norm(sigma_2);
	//gains
	float gain_1 = SNR_comb/SNR1;
	float gain_2 = SNR_comb/SNR2;
	
	

	//--------------------- check results------------------------------------------------------
	//create vector of the combined signal from gpu results
	vector< complex<float> > cpu_sig1;
	vector< complex<float> > cpu_sig2;
	cpu_sig1.reserve(na);	
	cpu_sig2.reserve(na);	
	vector< complex<float> > gpu_comb;
	gpu_comb.reserve(na);
	vector< complex<float> > gpu_s_rot;
	gpu_s_rot.reserve(na);
	vector< complex<float> > gpu_s_int;
	gpu_s_int.reserve(na);
	for (int i=0; i<na; i++)
	{	
		cpu_sig1.push_back( complex<float> (I1[i], Q1[i]) );
		cpu_sig2.push_back( complex<float> (I2[i], Q2[i]) );
		gpu_comb.push_back( complex<float> (I_comb[i], Q_comb[i]) );
		gpu_s_rot.push_back( complex<float> (I_rot[i], Q_rot[i]));
		gpu_s_int.push_back( complex<float> (I_int[i], Q_int[i]));

	}
	// ---------- FILE SOLUZIONI --------------------------------------------------------------
	//file del segnale num2 solo interpolato con filtro polifase
	ofstream s2_int ("./output_data/to_check/s2_int.txt");
	for (int i=0; i<na; i++)
	{
		string line1 = to_string(I_int[i]);
		string line2 = to_string(Q_int[i]);
		s2_int <<" " <<line1 <<"     " <<line2 <<"\n";
	}
	//file del segnale num2 allineato
	ofstream s2_new ("./output_data/to_check/s2_new.txt");
	for (int i=0; i<na; i++)
	{
		string line1 = to_string(I_rot[i]);
		string line2 = to_string(Q_rot[i]);
		s2_new <<" " <<line1 <<"     " <<line2 <<"\n";
	}
	//file del segnale combinato
	ofstream s_comb ("./output_data/to_check/s_comb.txt");
	for (int i=0; i<na; i++)
	{
		string line1 = to_string(I_comb[i]);
		string line2 = to_string(Q_comb[i]);
		s_comb <<" " <<line1 <<"     " <<line2 <<"\n";
	}
	//file phase
	ofstream phase_file ("./output_data/to_check/delta_phi.txt");
	for (int i=0; i<na; i++)
	{
		string line = to_string(Delta_Phi[i]);
		phase_file << line <<"\n";
	}

	// ---------- PRINT -----------------------------------------------------------------------------
	printf("\n --- RISULTATI ---\n");
	//signal 1 check
	cout<< "signal num 1 = " <<endl;
	for (int i=0; i<10; i++)
	{
		cout<< cpu_sig1[i] <<"\n";
	}
	//interpolation check
	cout<<"segnale interpolato su gpu = " <<endl;
	for (int i=0; i<10; i++)
	{
		cout<< gpu_s_int[i] <<"\n";
	}
	//fringe rotation check
	cout<<"segnale int+ fringe rot su gpu = " <<endl;
	for (int i=0; i<10; i++)
	{
		cout<< gpu_s_rot[i] <<"\n";
	}
	//combination check
	cout<<"segnale combinato su gpu = " <<endl;
	for (int i=0; i<10; i++)
	{
		cout<< gpu_comb[i] <<"\n";
	}
	//sigma check
	cout<<" sigma_1 = " << sigma_1 <<endl;
      	cout<<" sigma_2 = " << sigma_2 <<endl;	
	
	//cross correlation check
	cout<<"cross correlation coefficient = " <<endl;
	for (int i=0; i<(2*ampcorr+1); i++)
	{
		cout<< CC[i] <<" at index " <<cc_points[i] <<" norm = " <<CC_norm[i]  <<"\n";
	}
	//cc max chec
	cout<< "max CC = " <<max_CC <<" , tau_max = " <<tau_max*(1000000000/num) << " ms "<<endl;
	//autocorrelation coeff
	cout<< "ac1 = " << ac1 <<endl;
	cout<< "ac2 = " << ac2 <<endl;
	cout<< "ac_comb = " <<ac_comb <<endl;
	//pesi
	cout<< "w1 = " <<w1 <<" , w2 = " <<w2 <<endl;
	//SNR
	cout<< "SNR_1 = " <<SNR1 <<endl;
	cout<< "SNR_2 = " <<SNR2 <<endl;
	cout<< "SNR_comb = " <<SNR_comb <<endl;
	//gain
	cout<< " gain_1 = " <<10*log10(gain_1) <<" dB " <<endl;
	cout<< " gain_2 = " <<10*log10(gain_2) <<" dB " <<endl;


	



	printf(" \n--- TEMPI DI ESECUZIONE ---\n"); 
	printf(" inizialization with host input allocation  = %f ms  \n", double(t01)); 
	printf(" read input files  = %f ms \n ", double(t12)); 
	printf(" allocate memory on the host for input and output  = %f ms \n", double(t23)); 
	printf(" host to device and constant memory = %f ms \n", double(t34)); 
	printf(" kernel time  = %f  ms \n ", double(t45)); 
	printf(" device to host  = %f ms \n ", double(t56));
	printf(" total time = %f ms \n", double(t_tot)); 

		
	
	return 0;

}
