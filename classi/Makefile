SRC_read=./ReadFilesFunc
SOURCES_read=$(shell find ${SRC_read} -maxdepth 1 -name '*.cpp')


pack:
	g++ -Ofast -w -o main_pack  pack.cpp ${SOURCES_read}  -fopenmp
unpack:
	g++ -Ofast -w -o main_unpack  unpack.cpp ${SOURCES_read}  -fopenmp
