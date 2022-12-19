#include "module_FSC.h"

int FSC::set_signals(Signal &new_signal_1, Signal &new_signal_2, FD &new_fd, int i)
{	
	ichunk = i;
	signal_1 = new_signal_1;
	signal_2 = new_signal_2;
	fd = new_fd;

	return 0;	
}
