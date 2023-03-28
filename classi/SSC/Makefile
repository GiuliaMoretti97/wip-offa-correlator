SRC_routines=./routines
SRC_TimeTag=../TimeTag
SRC_read=../ReadFilesFunc
SOURCES_routines=$(shell find ${SRC_routines} -maxdepth 1 -name '*.cpp')
SOURCES_TimeTag=$(shell find ${SRC_TimeTag} -maxdepth 1 -name '*.cpp')
SOURCES_read=$(shell find ${SRC_read} -maxdepth 1 -name '*.cpp')


ssc_prova:
	g++ -Ofast -w -I./routines  -o main_ssc  main_ssc.cpp ${SOURCES_routines} ${SOURCES_TimeTag} ${SOURCES_read}  -fopenmp

pack:
	g++ -Ofast -w -I./routines  -o main_pack  pack.cpp ${SOURCES_routines} ${SOURCES_TimeTag} ${SOURCES_read}  -fopenmp
