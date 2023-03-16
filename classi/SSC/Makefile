SRC_routines=./routines
SRC_TimeTag=../TimeTag
SOURCES_routines=$(shell find ${SRC_routines} -maxdepth 1 -name '*.cpp')
SOURCES_TimeTag=$(shell find ${SRC_TimeTag} -maxdepth 1 -name '*.cpp')


ssc_prova_2:
	g++ -Ofast -w -I./routines  -o main_ssc  main_ssc.cpp ${SOURCES_routines} ${SOURCES_TimeTag}  -fopenmp

ssc_prova:
	g++ -Ofast -w -I./../TimeTag/routines -I./routines  -o main_ssc  main_ssc.cpp ${SOURCES_routines} -fopenmp
