SRC_read=./ReadFilesFunc
SRC_pesi=./pesi
SRC_TimeTag=./TimeTag
SRC_AuxSer=./AuxSer
SRC_pu=./PackUnpackTest/routines
SRC_data_stream=../data_stream
SRC_fd_utils=../fd_utils
SRC_rdef_utils=../rdef_utils
SRC_FSC=./subroutines_FSC
SRC_SSC=./subroutines_SSC/offa-ssc
SOURCES_read=$(shell find ${SRC_read} -maxdepth 1 -name '*.cpp')
SOURCES_pesi=$(shell find ${SRC_pesi} -maxdepth 1 -name '*.cpp')
SOURCES_TimeTag=$(shell find ${SRC_TimeTag} -maxdepth 1 -name '*.cpp')
SOURCES_AuxSer=$(shell find ${SRC_AuxSer} -maxdepth 1 -name '*.cpp')
SOURCES_pu=$(shell find ${SRC_pu} -maxdepth 1 -name '*.cpp')
SOURCES_data_stream=$(shell find ${SRC_data_stream} -maxdepth 1 -name '*.cpp')
SOURCES_fd_utils=$(shell find ${SRC_fd_utils} -maxdepth 1 -name '*.cpp')
SOURCES_rdef_utils=$(shell find ${SRC_rdef_utils} -maxdepth 1 -name '*.cpp')
SOURCES_FSC=$(shell find ${SRC_FSC} -maxdepth 1 -name '*.cpp')
SOURCES_SSC=$(shell find ${SRC_SSC} -maxdepth 1 -name '*.cpp')


testfft:
	g++ -Ofast -w -I./AuxSer -I./TimeTag -I./subroutines_FSC -I./ReadFilesFunc  -o test_fft test_fft.cpp ${SOURCES_AuxSer} ${SOURCES_TimeTag} ${SOURCES_FSC}  ${SOURCES_read} -fopenmp

mainfiltered:
	g++ -Ofast -w -I../data_stream -I../fd_utils -I../rdef_utils -I./TimeTag -I./subroutines_FSC -o main_filtered main_filtered.cpp ${SOURCES_data_stream} ${SOURCES_fd_utils} ${SOURCES_rdef_utils} ${SOURCES_TimeTag} ${SOURCES_FSC} -fopenmp


mainssc:
	g++ -Ofast -w -I../data_stream -I../fd_utils -I../rdef_utils -I./TimeTag -I./subroutines_SSC/offa-ssc -I./ReadFilesFunc  -o main_ssc main_ssc.cpp ${SOURCES_data_stream} ${SOURCES_fd_utils} ${SOURCES_rdef_utils} ${SOURCES_TimeTag} ${SOURCES_SSC}  ${SOURCES_read} -fopenmp

mainfsc:
	g++ -Ofast -w -I../data_stream -I../fd_utils -I../rdef_utils -I./TimeTag -I./subroutines_FSC -o main_fsc main_fsc.cpp ${SOURCES_data_stream} ${SOURCES_fd_utils} ${SOURCES_rdef_utils} ${SOURCES_TimeTag} ${SOURCES_FSC} -fopenmp

inputhandler:
	g++ -Ofast -w -I./AuxSer -I./TimeTag -o input_handler input_handler.cpp ${SOURCES_AuxSer}  ${SOURCES_TimeTag} -fopenmp

test_rdef_aligner:
	g++ -Ofast -w -I../rdef_utils -I./TimeTag -I../data_stream -o rdef_aligner test_rdef_aligner.cpp ${SOURCES_rdef_utils} ${SOURCES_data_stream} ${SOURCES_TimeTag} -fopenmp

test_rdef_reader:
	g++ -Ofast -w -I../rdef_utils -I./TimeTag -I../data_stream -o rdef_reader test_rdef_reader.cpp ${SOURCES_rdef_utils} ${SOURCES_data_stream} ${SOURCES_TimeTag} -fopenmp

test_rdef_reader_pro:
	g++ -Ofast -w -I../rdef_utils -I./TimeTag -I../data_stream -o rdef_reader_pro  test_rdef_reader_pro.cpp ${SOURCES_rdef_utils} ${SOURCES_data_stream} ${SOURCES_TimeTag} -fopenmp

test_rdef_spectrum:
	g++ -Ofast -w -I../data_stream -I../rdef_utils -I./TimeTag -I./PackUnpackTest/routines -I./subroutines_FSC -o rdef_spectrum  test_rdef_spectrum.cpp  ${SOURCES_data_stream} ${SOURCES_rdef_utils}  ${SOURCES_TimeTag}  ${SOURCES_pu} ${SOURCES_FSC} -fopenmp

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
