SRC_read=../ReadFilesFunc
SOURCES_read=$(shell find ${SRC_read} -maxdepth 1 -name '*.cpp')


read_pack:
	g++ -Ofast -w -o rp  read_Pack.cpp ${SOURCES_read}  -fopenmp
pack:
	g++ -Ofast -w -o main_pack  pack.cpp ${SOURCES_read}  -fopenmp
unpack:
	g++ -Ofast -w -o main_unpack  unpack.cpp ${SOURCES_read}  -fopenmp
