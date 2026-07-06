SRC=/home/giulia/OFFA-ORCA
SRC_read=./ReadFilesFunc
SRC_pesi=./pesi
SRC_TimeTag:=${SRC}/offa-correlator/timeTag
SRC_AuxSer=./AuxSer
SRC_pu=./PackUnpackTest/routines
SRC_data_stream:=${SRC}/offa-correlator/dataStream
SRC_fd_utils:=${SRC}/fd_utils
SRC_rdef_utils:=${SRC}/rdef_utils
SRC_FSC:=${SRC}/offa-correlator/correlator_fsc
SRC_SSC:=${SRC}/offa-correlator/correlator_ssc
SRC_PLL:=${SRC}/offa-correlator/pll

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
SOURCES_PLL=$(shell find ${SRC_PLL} -maxdepth 1 -name '*.cpp')

TIME_LIB=${SOURCES_TimeTag}
TIME_INCLUDE=-I${SRC_TimeTag}

SERV_LIB=${SOURCES_data_stream} ${SOURCES_fd_utils} ${SOURCES_rdef_utils}
SERV_INCLUDE=-I${SRC_data_stream} -I${SRC_fd_utils} -I${SRC_rdef_utils}

FSC_LIB=${SOURCES_FSC} ${SOURCES_PLL}
FSC_INCLUDE=-I${SRC_FSC} -I${SRC_PLL}




testfft:
	g++ -Ofast -w -I${SRC_AuxSer} ${TIME_INCLUDE} ${FSC_INCLUDE} -I${SRC_read}  -o test_fft test_fft.cpp ${SOURCES_AuxSer} ${SOURCES_TimeTag} ${FSC_LIB}  ${SOURCES_read} -fopenmp

mainfiltered:
	g++ -Ofast -w ${TIME_INCLUDE} ${SERV_INCLUDE} ${FSC_INCLUDE} -o main_filtered main_filtered.cpp ${TIME_LIB} ${SERV_LIB} ${FSC_LIB} -fopenmp


mainssc:
	g++ -Ofast -w  ${TIME_INCLUDE} ${SERV_INCLUDE} -I${SRC_SSC} -I${SRC_read}  -o main_ssc main_ssc.cpp ${TIME_LIB} ${SERV_LIB} ${SOURCES_SSC} ${SOURCES_read} -fopenmp

mainfsc:
	g++ -O2 -g -w ${TIME_INCLUDE} ${SERV_INCLUDE} ${FSC_INCLUDE} -o main_fsc main_fsc.cpp ${TIME_LIB} ${SERV_LIB} ${FSC_LIB} -fopenmp

inputhandler:
	g++ -Ofast -w -I${SRC_AuxSer} -I${SRC_TimeTag} -o input_handler input_handler.cpp ${SOURCES_AuxSer}  ${SOURCES_TimeTag} -fopenmp

test_fd_handler:
	g++ -Ofast -w ${TIME_INCLUDE} ${SERV_INCLUDE} -o fd_handler test_fd_handler.cpp ${TIME_LIB} ${SERV_LIB} -fopenmp

test_rdef_aligner:
	g++ -Ofast -w ${TIME_INCLUDE} ${SERV_INCLUDE} ${FSC_INCLUDE} -o rdef_align test_rdef_aling.cpp ${SERV_LIB} ${TIME_LIB} ${FSC_LIB} -fopenmp

test_rdef_reader:
	g++ -Ofast -w ${TIME_INCLUDE} ${SERV_INCLUDE} -o rdef_reader test_rdef_reader.cpp ${SERV_LIB} ${TIME_LIB} -fopenmp

test_rdef_reader_pro:
	g++ -Ofast -w ${TIME_INCLUDE} ${SERV_INCLUDE} -o rdef_reader_pro  test_rdef_reader_pro.cpp ${SERV_LIB} ${TIME_LIB} -fopenmp

test_pll:
	g++ -Ofast -w ${TIME_INCLUDE} ${SERV_INCLUDE} ${FSC_INCLUDE} -o pll test_pll.cpp ${SERV_LIB} ${TIME_LIB} ${FSC_LIB} -fopenmp

test_rdef_spectrum:
	g++ -Ofast -w ${TIME_INCLUDE} ${SERV_INCLUDE} -I./PackUnpackTest/routines ${FSC_INCLUDE} -o rdef_spectrum  test_rdef_spectrum.cpp  ${SERV_LIB} ${TIME_LIB}  ${SOURCES_pu} ${FSC_LIB} -fopenmp

test_rdef:
	g++ -Ofast -w -I${SRC_AuxSer} -I${SRC_TimeTag} -o rdef rdef.cpp ${SOURCES_AuxSer}  ${SOURCES_TimeTag} -fopenmp

test_corrtime:
	g++ -Ofast -w -I${SRC_AuxSer} -I${SRC_TimeTag} -o CorrTime_compute_test CorrTime_compute_test.cpp ${SOURCES_AuxSer}  ${SOURCES_TimeTag} -fopenmp

test_timetag:
	g++ -Ofast -w ${TIME_INCLUDE} -o  timetag timetag.cpp ${TIME_LIB} -fopenmp

pesitest:
	g++ -Ofast -w ${TIME_INCLUDE} ${SERV_INCLUDE} ${FSC_INCLUDE} -o pesi_test pesi_test.cpp ${SOURCES_read} ${TIME_LIB} ${SERV_LIB} ${FSC_LIB} -fopenmp

testpesi:
	g++ -Ofast -w -o main_pesi  main_pesi.cpp ${SOURCES_read} ${SOURCES_pesi} -fopenmp
