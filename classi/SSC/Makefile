SRC_aux=./../AuxSer
SRC_routines=./routines
SRC_routines_try=./routines_try
SRC_TimeTag=./../TimeTag
SRC_read=./../ReadFilesFunc
SOURCES_aux=$(shell find ${SRC_aux} -maxdepth 1 -name '*.cpp')
SOURCES_routines=$(shell find ${SRC_routines} -maxdepth 1 -name '*.cpp')
SOURCES_routines_try=$(shell find ${SRC_routines_try} -maxdepth 1 -name '*.cpp')
SOURCES_TimeTag=$(shell find ${SRC_TimeTag} -maxdepth 1 -name '*.cpp')
SOURCES_read=$(shell find ${SRC_read} -maxdepth 1 -name '*.cpp')

test:
	g++ -Ofast -w -I./routines_try -I./../AuxSer -I../TimeTag -I./../ReadFilesFunc -o ssc_test  ssc_test.cpp ${SOURCES_routines_try} ${SOURCES_aux} ${SOURCES_TimeTag} ${SOURCES_read}  -fopenmp

try:
	g++ -Ofast -w -I./routines_try -I./../AuxSer -I../TimeTag -I./../ReadFilesFunc -o ssc_try  ssc_try.cpp ${SOURCES_routines_try} ${SOURCES_aux} ${SOURCES_TimeTag} ${SOURCES_read}  -fopenmp

ssc_prova:
	g++ -Ofast -w -I./routines  -o main_ssc  main_ssc.cpp ${SOURCES_routines} ${SOURCES_TimeTag} ${SOURCES_read}  -fopenmp

pack:
	g++ -Ofast -w -I./routines  -o main_pack  pack.cpp ${SOURCES_routines} ${SOURCES_TimeTag} ${SOURCES_read}  -fopenmp
