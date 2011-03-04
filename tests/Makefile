CFLAGS= -g -Wall -arch i386
SRCS= loristest.cpp
CC= gcc
CPP = g++

all: loristest


loris: ../lorisanalysis.cpp
	$(CPP) $(CFLAGS) -c ../lorisanalysis.cpp

loristest: loris loristest.cpp
	$(CPP) $(CFLAGS) lorisanalysis.o -lfftw3 -o loristest loristest.cpp
