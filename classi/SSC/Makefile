SRC_routines=./routines
SOURCES_routines=$(shell find ${SRC_routines} -maxdepth 1 -name '*.cpp')

ssc_prova:
	g++ -Ofast -w -I./../TimeTag/routines -I./routines  -o main_ssc  main_ssc.cpp ${SOURCES_routines} -fopenmp
