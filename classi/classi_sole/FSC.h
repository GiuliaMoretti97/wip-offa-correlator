//FSC class

class FSC {
	enum FSCtype;
	int ichunk;
	class signal_1;
	class signal_2;
	class buffer_1;
	class buffer_2;
	class fd;
	class settings;
	double dt_reg;

	public:
	class subchunk;
	class signal_c;

	//metodi (da controllare) 
	void set_signals();
	void merge_buffers();
	int initSubChunks();
	int processSubChunks();
	int RunCorrelation();
	int getCombinedSignal();
	int getAncillaryData();


};

