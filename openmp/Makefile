SRC_double=./subroutines
SRC_float=./subroutines_float
SRC_float_bin=./subroutines_bin
SRC_test=./subroutines_float
SRC_work=./subroutines_work
SRC_new=./subroutines_new
SRC_for_testing=./subroutines_for_testing
SOURCES_double=$(shell find ${SRC_double} -maxdepth 1 -name '*.cpp')
SOURCES_float=$(shell find ${SRC_float} -maxdepth 1 -name '*.cpp')
SOURCES_float_bin=$(shell find ${SRC_float_bin} -maxdepth 1 -name '*.cpp')
SOURCES_test=$(shell find ${SRC_test} -maxdepth 1 -name '*.cpp')
SOURCES_work=$(shell find ${SRC_work} -maxdepth 1 -name '*.cpp')
SOURCES_new=$(shell find ${SRC_new} -maxdepth 1 -name '*.cpp')
SOURCES_for_testing=$(shell find ${SRC_for_testing} -maxdepth 1 -name '*.cpp')

float_prova:
	g++ -Ofast -w -I./subroutines_float -I ../eigen-3.4.0 -o sig_corr sig_corr.cpp ${SOURCES_float} -fopenmp
double:
	g++ -Ofast -w -I./subroutines -I ../eigen-3.4.0 -o signal_openmp signal_elaboration_one.cpp ${SOURCES_double} -fopenmp

float:
	g++ -Ofast -w -I./subroutines_float -I ../eigen-3.4.0 -o signal_openmp_float signal_elaboration_float.cpp ${SOURCES_float} -fopenmp

float_bin:
	g++ -Ofast -w -I./subroutines_bin -I ../eigen-3.4.0 -o signal_openmp_bin signal_elaboration_bin.cpp ${SOURCES_float_bin} -fopenmp

test:
	g++ -Ofast -w -I./subroutines_float -I ../eigen-3.4.0 -o signal_openmp_test signal_elaboration_test.cpp ${SOURCES_test} -fopenmp


work:
	g++ -Ofast -w -I./subroutines_work -I ../eigen-3.4.0 -o signal_work signal_work.cpp ${SOURCES_work} -fopenmp

test8:
	g++ -Ofast -w -I./subroutines_bin -I ../eigen-3.4.0 -o signal_test8 signal_test8.cpp ${SOURCES_float_bin} -fopenmp

test2:
	g++ -Ofast -w -I./subroutines_bin -I ../eigen-3.4.0 -o signal_test2 signal_test2.cpp ${SOURCES_float_bin} -fopenmp

test8_sec:
	
	g++ -Ofast -w -I./subroutines_bin -I ../eigen-3.4.0 -o signal_seconds signal_seconds.cpp ${SOURCES_float_bin} -fopenmp

secbysec:
	g++ -Ofast -w -I./subroutines_bin -I ../eigen-3.4.0 -o sec_by_sec  second_by_second.cpp ${SOURCES_float_bin} -fopenmp

corr:
	g++ -Ofast -w -I./subroutines_bin -I ../eigen-3.4.0 -o correlator  correlator.cpp ${SOURCES_float_bin} -fopenmp

corr_prova:
	g++ -Ofast -w -I./subroutines_bin -I ../eigen-3.4.0 -o correlator_prove  prove_corr.cpp ${SOURCES_float_bin} -fopenmp


corr_new:
	g++ -Ofast -w -I./subroutines_new -I ../eigen-3.4.0 -o correlator_new  corr_new.cpp ${SOURCES_new} -fopenmp


corr_new2:
	g++ -Ofast -w -I./subroutines_new -I ../eigen-3.4.0 -o correlator_new2  corr_new2.cpp ${SOURCES_new} -fopenmp

corr_int:
	g++ -Ofast -w -I./subroutines_new -I ../eigen-3.4.0 -o correlator_intelligente  corr_intelligente.cpp ${SOURCES_new} -fopenmp

AP_d:
	g++ -Ofast -w -I./subroutines_new -I ../eigen-3.4.0 -o AP_delay_computing  AP_delay_computing.cpp ${SOURCES_new} -fopenmp


corr_for_testing:
	g++ -Ofast -w -I./subroutines_for_testing -I ../eigen-3.4.0 -o correlator_for_testing  corr_int_for_testing.cpp ${SOURCES_for_testing} -fopenmp

plot_exo:
	g++ -Ofast -w -I./subroutines_bin -I ../eigen-3.4.0 -o plot_exomars  plot_exomars.cpp ${SOURCES_float_bin} -fopenmp


