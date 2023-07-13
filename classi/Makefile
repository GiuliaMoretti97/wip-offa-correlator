SRC_read=./ReadFilesFunc
SRC_pesi=./pesi
SRC_TimeTag=./TimeTag
SRC_AuxSer=./AuxSer
SRC_pu=./PackUnpackTest/routines
SRC_FSC=./subroutines_FSC
SOURCES_read=$(shell find ${SRC_read} -maxdepth 1 -name '*.cpp')
SOURCES_pesi=$(shell find ${SRC_pesi} -maxdepth 1 -name '*.cpp')
SOURCES_TimeTag=$(shell find ${SRC_TimeTag} -maxdepth 1 -name '*.cpp')
SOURCES_AuxSer=$(shell find ${SRC_AuxSer} -maxdepth 1 -name '*.cpp')
SOURCES_pu=$(shell find ${SRC_pu} -maxdepth 1 -name '*.cpp')
SOURCES_FSC=$(shell find ${SRC_FSC} -maxdepth 1 -name '*.cpp')


testfft:
	g++ -Ofast -w -I./AuxSer -I./TimeTag -I./subroutines_FSC -I./ReadFilesFunc  -o test_fft test_fft.cpp ${SOURCES_AuxSer} ${SOURCES_TimeTag} ${SOURCES_FSC}  ${SOURCES_read} -fopenmp

mainfiltered:
	g++ -Ofast -w -I./AuxSer -I./TimeTag -I./subroutines_FSC -I./ReadFilesFunc  -o main_filtered main_filtered.cpp ${SOURCES_AuxSer} ${SOURCES_TimeTag} ${SOURCES_FSC}  ${SOURCES_read} -fopenmp

mainfsc:
	g++ -Ofast -w -I./AuxSer -I./TimeTag -I./subroutines_FSC -I./ReadFilesFunc  -o main_fsc main_fsc.cpp ${SOURCES_AuxSer} ${SOURCES_TimeTag} ${SOURCES_FSC}  ${SOURCES_read} -fopenmp

inputhandler:
	g++ -Ofast -w -I./AuxSer -I./TimeTag -o input_handler input_handler.cpp ${SOURCES_AuxSer}  ${SOURCES_TimeTag} -fopenmp

test_rdef_reader_pro:
	g++ -Ofast -w -I./AuxSer -I./TimeTag -I./PackUnpackTest/routines -o rdef_reader_pro  test_rdef_reader_pro.cpp ${SOURCES_AuxSer}  ${SOURCES_TimeTag}  ${SOURCES_pu} -fopenmp

test_rdef_reader:
	g++ -Ofast -w -I./AuxSer -I./TimeTag -I./PackUnpackTest/routines -o rdef_reader  test_rdef_reader.cpp ${SOURCES_AuxSer}  ${SOURCES_TimeTag}  ${SOURCES_pu} -fopenmp

test_rdef:
	g++ -Ofast -w -I./AuxSer -I./TimeTag -o rdef rdef.cpp ${SOURCES_AuxSer}  ${SOURCES_TimeTag} -fopenmp

test_corrtime:
	g++ -Ofast -w -I./AuxSer -I./TimeTag -o CorrTime_compute_test CorrTime_compute_test.cpp ${SOURCES_AuxSer}  ${SOURCES_TimeTag} -fopenmp

test_timetag:
	g++ -Ofast -w -I./TimeTag -o  timetag timetag.cpp ${SOURCES_TimeTag} -fopenmp

pesitest:
	g++ -Ofast -w -o pesi_test pesi_test.cpp ${SOURCES_read} ${SOURCES_pesi} -fopenmp

testpesi:
	g++ -Ofast -w -o main_pesi  main_pesi.cpp ${SOURCES_read} ${SOURCES_pesi} -fopenmp

read_pack:
	g++ -Ofast -w -o rp  read_Pack.cpp ${SOURCES_read}  -fopenmp
pack:
	g++ -Ofast -w -o main_pack  pack.cpp ${SOURCES_read}  -fopenmp
unpack:
	g++ -Ofast -w -o main_unpack  unpack.cpp ${SOURCES_read}  -fopenmp
