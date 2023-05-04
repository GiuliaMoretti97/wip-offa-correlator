SRC_read=./ReadFilesFunc
SRC_pesi=./pesi
SRC_TimeTag=./TimeTag
SRC_AuxSer=./AuxSer
SRC_pu=./PackUnpackTest/routines
SRC_FD=./FD_handler
SOURCES_read=$(shell find ${SRC_read} -maxdepth 1 -name '*.cpp')
SOURCES_pesi=$(shell find ${SRC_pesi} -maxdepth 1 -name '*.cpp')
SOURCES_TimeTag=$(shell find ${SRC_TimeTag} -maxdepth 1 -name '*.cpp')
SOURCES_AuxSer=$(shell find ${SRC_AuxSer} -maxdepth 1 -name '*.cpp')
SOURCES_pu=$(shell find ${SRC_pu} -maxdepth 1 -name '*.cpp')
SOURCES_FD=$(shell find ${SRC_FD} -maxdepth 1 -name '*.cpp')



inputhandler:
	g++ -Ofast -w -I./AuxSer -I./TimeTag  -I./FD_handler -o input_handler input_handler.cpp ${SOURCES_AuxSer}  ${SOURCES_TimeTag} ${SOURCES_FD}  -fopenmp

rdef_handler:
	g++ -Ofast -w -I./AuxSer -I./TimeTag -I./FD_handler -o main_rdef_handler main_rdef_handler.cpp ${SOURCES_AuxSer}  ${SOURCES_TimeTag}  ${SOURCES_FD}  -fopenmp

test_rdef_reader:
	g++ -Ofast -w -I./AuxSer -I./TimeTag -I./PackUnpackTest/routines -o rdef_reader  test_rdef_reader.cpp ${SOURCES_AuxSer}  ${SOURCES_TimeTag}  ${SOURCES_pu} -fopenmp

test_rdef:
	g++ -Ofast -w -I./AuxSer -I./TimeTag -o rdef rdef.cpp ${SOURCES_AuxSer}  ${SOURCES_TimeTag} -fopenmp

test_corrtime:
	g++ -Ofast -w -I./AuxSer -I./TimeTag -o CorrTime_compute_test CorrTime_compute_test.cpp ${SOURCES_AuxSer}  ${SOURCES_TimeTag} -fopenmp

test_timetag:
	g++ -Ofast -w -I./TimeTag -o  timetag timetag.cpp ${SOURCES_TimeTag} -fopenmp

testpesi84:
	g++ -Ofast -w -o main84pesi  main84pesi.cpp ${SOURCES_read} ${SOURCES_pesi} -fopenmp

testpesi:
	g++ -Ofast -w -o main_pesi  main_pesi.cpp ${SOURCES_read} ${SOURCES_pesi} -fopenmp
read_pack:
	g++ -Ofast -w -o rp  read_Pack.cpp ${SOURCES_read}  -fopenmp
pack:
	g++ -Ofast -w -o main_pack  pack.cpp ${SOURCES_read}  -fopenmp
unpack:
	g++ -Ofast -w -o main_unpack  unpack.cpp ${SOURCES_read}  -fopenmp
