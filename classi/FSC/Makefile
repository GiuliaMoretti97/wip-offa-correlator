SRC_routines=./routines
SRC_routines_new=./routines_new
SRC_routines_double=./routines_double
SRC_TimeTag=../TimeTag
SOURCES_routines=$(shell find ${SRC_routines} -maxdepth 1 -name '*.cpp')
SOURCES_routines_new=$(shell find ${SRC_routines_new} -maxdepth 1 -name '*.cpp')
SOURCES_routines_double=$(shell find ${SRC_routines_double} -maxdepth 1 -name '*.cpp')
SOURCES_TimeTag=$(shell find ${SRC_TimeTag} -maxdepth 1 -name '*.cpp')

rc_0:
	g++ -Ofast -w -I./routines  -o rc0 RunCorrelation.cpp ${SOURCES_routines} -fopenmp

pesi_double:
	g++ -Ofast -w -I./routines_double  -o prove_pesi_double prove_pesi_double.cpp ${SOURCES_routines_double} -fopenmp

pesi_b:
	g++ -Ofast -w -I./routines_double  -o pesi_bessel pesi_bessel.cpp ${SOURCES_routines_double} -fopenmp

fsc:
	g++ -Ofast -w -I./routines_double  -o main_fsc main_fsc.cpp ${SOURCES_routines_double} -fopenmp

fsc_prova:
	g++ -Ofast -w -I./routines_double  -o main_fsc main_fsc.cpp ${SOURCES_routines_double} ${SOURCES_TimeTag} -fopenmp

fsc_new:
	g++ -Ofast -w -I./routines_new  -o main_fsc main_fsc.cpp ${SOURCES_routines_new} -fopenmp

filtered_fsc:
	g++ -Ofast -w -I./routines_double  -o main_filtered_fsc main_filtered_fsc.cpp ${SOURCES_routines_double} -fopenmp

filtered_fsc_prova:
	g++ -Ofast -w -I./routines_double  -o main_filtered_fsc main_filtered_fsc.cpp ${SOURCES_routines_double} ${SOURCES_TimeTag} -fopenmp

filtered_fsc_new:
	g++ -Ofast -w -I./routines_new  -o main_filtered_fsc main_filtered_fsc.cpp ${SOURCES_routines_new} -fopenmp
