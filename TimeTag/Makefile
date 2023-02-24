SRC_routines=./routines
SOURCES_routines=$(shell find ${SRC_routines} -maxdepth 1 -name '*.cpp')

main:
	g++ -I ./routines main_timetag.cpp -o main_timetag ${SOURCES_routines}
