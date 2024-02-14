#include <vector>
#include "TimeTag_module.h"

int get_record(int ind, vector<int> record_size)
{	
	int record = 0;
	int samp_count = record_size[record];

	while( ind >= samp_count && record < (int)(record_size.size() - 1)) 
	{
		record++;
		samp_count += record_size[record];
	}

	return record;
}

