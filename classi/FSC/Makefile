SRC_routines=./routines
SOURCES_routines=$(shell find ${SRC_routines} -maxdepth 1 -name '*.cpp')

rc_0:
	g++ -Ofast -w -I./routines  -o rc0 RunCorrelation.cpp ${SOURCES_routines} -fopenmp
set_df:
	g++ -Ofast -w -I./routines  -o set_data_flow set_data_flow.cpp ${SOURCES_routines} -fopenmp
