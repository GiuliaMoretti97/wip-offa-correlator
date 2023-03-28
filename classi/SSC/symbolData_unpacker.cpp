// TO CHECK
//
int symbolData_unpacker(Bitstream &sig, DataFlow &input_data)
{
	int nrecords = input_data.chunk_header.nrecords;
	int nsamp = 0; 
	int nbit = input_data.chunk_header.sample_size;

	int sym_per_word = 32/nbit;
		
	bitset<32> word;
	bitset<16> sym;
	
	int wi;
	int si;
	double val;
	
	//double esn0;
	//float Qf;
	//double MF_scale_factor;
	
	for(int i=0;i<nrecords;i++)
	{
		nsamp+=input_data.records[i].header.nsamples;
	}
	

	sig.samples.resize(nsamp);
	nsamp = 0; 
	for(int i=0;i<nrecords;i++)
        {
		//esn0 = pow(10,input_data.records[i].header.es_n0/10.0);
		//Qf = input_data.records[i].header.quantization_factor;
		//MF_scale_factor = (4.0/Qf) * sqrt(esn0) * (sqrt(1.0/pi())*exp(-esn0)+ sqrt(esn0)*(erfc(-sqrt(esn0))-1));
		
		debug("record %d: Qf = %f; esn0 = %f; MF_scale_factor = %f\n",i,Qf,input_data.records[i].header.es_n0,MF_scale_factor);
                
		for(int j=0;j<input_data.records[i].header.nsamples;j++)
		{
			sym.reset();
			wi = j/sym_per_word;
			si = j%sym_per_word;
			
			word = bitset<32> (input_data.records[i].data.samplesI[wi]);
			 
			for(int l=0;l<nbit;l++)
			{
				sym[nbit-1-l]=word[31-si*nbit-l];
			}
			
			val = static_cast<double> (sym.to_ulong());
			
			if (val < pow(2.0,nbit-1)) 
			{
				// ???
				sig.samples[nsamp+j] = val*MF_scale_factor;
			}
			else 
			{
				// ???
				sig.samples[nsamp+j] = (val + 1.0 - pow(2.0,nbit))*MF_scale_factor;
			}
		}

		nsamp += input_data.records[i].header.nsamples;
	}
	
	return 0;
}
