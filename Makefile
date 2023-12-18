SRC_stazioni=./
SRC_cuda=./cuda_routines
SOURCES_data_stream=$(shell find ${SRC_data_stream} -maxdepth 1 -name '*.cpp')
SOURCES_rdef=$(shell find ${SRC_rdef} -maxdepth 1 -name '*.cpp')
SOURCES_timetag=$(shell find ${SRC_timetag} -maxdepth 1 -name '*.cpp')
SOURCES_stazioni=$(shell find ${SRC_stazioni} -maxdepth 1 -name '*.cpp')
SOURCES_cuda=$(shell find ${SRC_cuda} -maxdepth 1 -name '*.cpp')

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
