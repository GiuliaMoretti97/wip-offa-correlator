SRC_stazioni=./
SRC_cuda=./cuda_routines
SRC_timetag=/home/giulia/OFFA-ORCA/offa-correlator/timeTag
SRC_fd=/home/giulia/OFFA-ORCA/fd_utils
SRC_rdef=/home/giulia/OFFA-ORCA/rdef_utils
SRC_data_stream=/home/giulia/OFFA-ORCA/offa-correlator/dataStream
SOURCES_data_stream=$(shell find ${SRC_data_stream} -maxdepth 1 -name '*.cpp')
SOURCES_rdef=$(shell find ${SRC_rdef} -maxdepth 1 -name '*.cpp')
SOURCES_timetag=$(shell find ${SRC_timetag} -maxdepth 1 -name '*.cpp')
SOURCES_fd=$(shell find ${SRC_fd} -maxdepth 1 -name '*.cpp')
SOURCES_stazioni=$(shell find ${SRC_stazioni} -maxdepth 1 -name '*.cpp')
SOURCES_cuda=$(shell find ${SRC_cuda} -maxdepth 1 -name '*.cpp')

find_tcorr:
	g++ -I${SRC_timetag} ${SRC_rdef}/CorrTime.h -I${SRC_data_stream} find_tcorr.cpp -o find_tcorr.r ${SRC_rdef}/CorrTime_compute.cpp ${SOURCE_data_stream} 
fd:
	g++ -I${SRC_timetag} -I${SRC_fd} -I${SRC_data_stream} test_fd.cpp -o test_fd.r ${SOURCES_timetag} ${SOURCES_fd} ${SOURCE_data_stream} 
stdm:
	g++ -I${SRC_timetag} -I${SRC_fd} -I${SRC_data_stream} test_stdm.cpp -o test_stdm.r ${SOURCES_timetag} ${SOURCES_fd} ${SOURCE_data_stream} 
compare_infobits:
	g++ compare_infobits.cpp -o CompareInfoBits 
2bin:
	g++ binary_signal.cpp -o binary_signal ${SOURCES_stazioni}

cuda_test_2:
	nvcc cuda_test2.cu -o cuda_test2 ${SOURCES_stazioni}

cuda_test_40:
	nvcc cuda_test40.cu -o cuda_test40 ${SOURCES_stazioni}

cuda_work:
	nvcc -I ./cuda_routines cuda_working.cu -o cuda_working ${SOURCES_cuda}
