SRC_read=../ReadFilesFunc
SRC_routines=./routines
SOURCES_read=$(shell find ${SRC_read} -maxdepth 1 -name '*.cpp')
SOURCES_routines=$(shell find ${SRC_routines} -maxdepth 1 -name '*.cpp')



read_test:
	g++ -Ofast -w -o read_and_test  read_and_test.cpp ${SOURCES_read} ${SOURCES_routines} -fopenmp
test:
	g++ -Ofast -w -o main_test  test.cpp ${SOURCES_read} ${SOURCES_routines} -fopenmp
read_pack:
	g++ -Ofast -w -o rp  read_Pack.cpp ${SOURCES_read}  -fopenmp
pack:
	g++ -Ofast -w -o main_pack  pack.cpp ${SOURCES_read}  -fopenmp
unpack:
	g++ -Ofast -w -o main_unpack  unpack.cpp ${SOURCES_read}  -fopenmp
