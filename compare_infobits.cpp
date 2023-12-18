// INPUT
// path to simulated codebits
// path to decoded codebits
// number of bits to compare
// first bit
// bool: repeat correlation (yes)

#include <iostream>
#include <cmath>
#include <fstream>
#include <string>
#include <cstring>
#include <sstream>
#include <vector>
#include <algorithm>
#include <omp.h>
#include <stdlib.h>
#include <bitset>
using namespace std;

class Frame {
        int sod;
        double pico;
        vector<int> data;

};

// Read bit list function ------------------------------------------------------------------------
int read_bit_list(fstream& data, long int numbits, vector<int> &v) //read 0/1 from input file
{
        if (data.is_open())
        {
                cout<< "file aperto" <<endl;
                double e;
                string line;
                stringstream ss_line;
                long int i = 0;
                while (getline(data, line) && i<numbits)
                {
                        ss_line << line;
                        while ( ss_line >> e )
                        {
                                v.push_back( int (e) );
                        }
                        ss_line.clear();
                        i++;
                }
        }
        return 0;

};

int read_infobit_list(fstream& data, long int numbits, vector<Frame> &frame_list) //read 0/1 from input file
{
        //TODO
        int framesize = 8920;
        if (data.is_open())
        {
                cout<< "file aperto" <<endl;
                double e;
                string line;
                stringstream ss_line;
                long int i = 0;
                while (getline(data, line) && i<numbits)
                {
                        ss_line << line;
                        while ( ss_line >> e )
                        {
                                v.push_back( int (e) );
                        }
                        ss_line.clear();
                        i++;
                }
        }
        return 0;

};
// --------------------------------------------------------------------------------------------------------------------------------------
int correlate_interval_bits(int &ampcorr, int start, int end, vector<int> &s1, vector<int> &s2, vector<double> &CC, vector<int> &nc)
{
        double L = end-start;

                for (int j=0; j<=2*ampcorr; j++)
                {
                        double c = 0;
                        for (int k=start; k<end; k++)
                        {
                                c = c + double(s1[ampcorr+k]*(s2[k+j]));
                        }
                        CC.push_back(c/L);
                        nc.push_back(-ampcorr+j);
                }

        return 0;
};

// -------------------------------------------------------------------------------------------------------------------------------------
int main(int argc, char* argv[])
{       
        int ChunkSize = 8920;						//frame size
        FILE * out_1 = fopen("./output/compare.txt", "w");
        FILE * out_2 = fopen("./output/BER_per_chunk.txt", "w");
        int DelayRange = 10;						//delay range to test
        int CheckTable[DelayRange][1]; //[numb of delay applied][1] 	//check table is single column because no inversion
        int slip_bits = 0;						//initialize number of slip bits

        string path_sim;	// input: path to simulated codebits
        string path_dec;	// input: path to decoded codebits
        long int nbits;		// input: number of bits
        int n0;			// input: inital bits
        bool repeat_corr;	// input: repeat corr
	
	// input check
        if (argc !=6)
        {
                printf("ERROR...\ncompare_bits [path to sim bit txt] [path to demod bit txt] [number of bits to compare] [start index]\n");
                printf("Seconds count starts from zero \n");
                return 1;
        }
        else
        {
                path_sim = argv[1];
                path_dec = argv[2];
                nbits = atoi(argv[3]);
                n0 = atoi(argv[4]);
                repeat_corr = atoi(argv[5]);
        }

        if (nbits-n0 < ChunkSize) {
                printf("Enter a number of bits larger than Frame size (8920)!");
                return 0;
        }

        fstream file_sim(path_sim, std::ios::in);
        fstream file_dec(path_dec, std::ios::in);
        
        vector<int> v_sim;
        vector<int> v_dec;
	vector<int> errors;			//bit error (1/0)
        vector<int> incremental_errors;		//accumulated errors with increasing number of bits
        read_bit_list(file_sim, nbits, v_sim);
        read_bit_list(file_dec, nbits, v_dec); 
        long int size_1 = v_sim.size();
        long int size_2 = v_dec.size();
        long int n1 = min(nbits, size_1);
        long int n2 = min(nbits, size_2);
        long int n = min(n1, n2);

        printf("Initial Bit: %d , Number of skipped frames: %d\n", n0, n0/ChunkSize);
        printf("Bits to compare: %ld , Number of frames: %ld\n", n, n/ChunkSize);
        printf("Size 1 : %ld\n", size_1);
        printf("Size 2 : %ld\n", size_2);
        printf("Number of Bits to compare : %ld\n", n);
        printf("Number of frames in simulated input : %ld\n", size_1/ChunkSize);
        printf("Number of frames in decoded input : %ld\n", size_2/ChunkSize);

        vector<double> CC;
        vector<int> nc;
        int ampcorr = 3*ChunkSize;
        correlate_interval_bits(ampcorr, 0, 10*ChunkSize, v_sim, v_dec, CC, nc);
        int ind_max = max_element(CC.begin(), CC.end()) - CC.begin();
        int max_corr = CC[ind_max];
        int offset = nc[ind_max];
        printf("Delay computed with cross-correlation :%d \n", offset);
       
        // ------------------------------------------------------------------------------------------------------------------------
        // SET all bits with the correct inversion
        // Introduce also the Initial Offset 
        vector<int> bit_ref;
        int bit_value;
        for (int ind=offset+n0; ind<n; ind++)
        {
		bit_ref.push_back(v_dec[ind]); //no inversion
        }
        int size_ref = bit_ref.size();
        printf("Size of Decoded Signal after First Offset correction : %d\n", size_ref);
        vector<int> bit_ref_corr;
        for (int ind=0; ind<size_ref; ind++)
        {
                bit_ref_corr.push_back(bit_ref[ind]);
        }


        int Iter = size_ref/ChunkSize;
        // ------------------------------------------------------------------------------------------------------------------------
        // SHIFT DEM SIGNAL
        vector<int> bit_local_corr;
        vector<int> errors_per_chunk;
        vector<int> tested_per_chunk;
        vector<int> BER_per_chunk;
        if (repeat_corr) 
        {  
                int new_offset = 0;
                for (int it=0; it<size_ref; it+= ChunkSize)
                {
                        // Align chunk
                        int counter = 0;
                        while (counter<ChunkSize && it+counter+new_offset<size_ref)
                        {
                                bit_ref_corr[it+counter]=( bit_ref[it+counter+new_offset]);
                                counter++;
                        }

                        printf("\n***** Doing Iteration starting from sample %d *****\n", it );
                        vector<int> errors(3);
                        for (int d=-1; d<2; d++)
                        {
                                errors[d+1] = 0;
                                int counter = 0;
                                while (counter<ChunkSize && it+counter+d<size_ref)
                                {
                                        errors[d+1] += abs( v_sim[n0+it+counter] - bit_ref_corr[it+counter+d]);
                                        counter++;
                                }
                                printf("Delay : %d ---> Errors %d / %d samples \n", d, errors[d+1], counter);
                        }
                        int ind_min_new = min_element(errors.begin(), errors.end()) - errors.begin();
                        int err_min_new = errors[ind_min_new];
                        errors_per_chunk.push_back(err_min_new);
                        tested_per_chunk.push_back(counter);
                        BER_per_chunk.push_back( double(err_min_new)/double(counter));
                        fprintf(out_2,"%-d\t%d\t%e\n", err_min_new, counter, double(err_min_new)/double(counter));

                        if (errors[0] == errors[1] && errors[1] == errors[2]) {
                                new_offset += 0;
                        }
                        else {
                                if (ind_min_new-1!=0) {slip_bits++; }
                                new_offset += ind_min_new - 1;
                        }
                        printf("Minimum is at delay %d, Errors are %d, New Offset is %d\n", ind_min_new-1, err_min_new, new_offset);
                }

        }
        // ------------------------------------------------------------------------------------------------------------------------
        // COMPARE
        if (!repeat_corr)
        {
                vector<int> bit_errors(n);
                incremental_errors.resize(n);
                int error_count = 0;
                for (int ind=0; ind<bit_ref_corr.size(); ind++)
                {
                        bit_errors[ind] = abs(v_sim[ind+n0]-bit_ref_corr[ind]);
                        if (bit_errors[ind] !=0) { error_count += 1; };               
                        incremental_errors[ind] = error_count;
                        fprintf(out_1, "%d\t%d\t%d\n", v_sim[ind+n0], bit_ref_corr[ind], error_count);        
                }

                double error_ratio = double(error_count)/double(bit_ref_corr.size()-n0);

                printf("Error Count : %d over %ld bits\n", error_count, bit_ref_corr.size()-n0);
                printf("Bit Error Ratio : %.6e\n", error_ratio);
        }
        else {
                int tot_errors = 0;
                int tot_count = 0;
                for (int iter=0; iter<BER_per_chunk.size(); iter++)
                {
                        if (slip_bits==0)
                        {
                                tot_errors += errors_per_chunk[iter];
                                tot_count += tested_per_chunk[iter]; 
                        }
                        else 
                        {
                                if (errors_per_chunk[iter]<50)
                                {
                                        tot_count += tested_per_chunk[iter];
                                        tot_errors += errors_per_chunk[iter];
                                }
                        }
                        //double BERMargin = 55.0/(double)(tested_per_chunk[iter] +100);  // so 1000 bits will give us a Margin of 55/1100 =  0.05 on the BER = 5.0%

                }
                printf("Slip Bits : %d\n", slip_bits);
                printf("Number of Errors over %d bits tested : %d\n", tot_count, tot_errors);
                printf("BER : %e\n", double(tot_errors)/double(tot_count));
        }
      
        return 0;
}

