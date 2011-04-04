#CFLAGS= -g -Wall -arch i386
CFLAGS = -g -Wall
SRCS= loristest.cpp
CC= gcc
CPP = g++

LORISDIR = ../Loris
LORISFILES = ../Loris/ReassignedSpectrum.C ../Loris/FourierTransform.C ../Loris/LorisExceptions.C ../Loris/Notifier.C ../Loris/fftsg.c ../Loris/KaiserWindow.C ../Loris/SpectralPeakSelector.C ../Loris/Envelope.C ../Loris/LinearEnvelope.C ../Loris/Partial.C ../Loris/PartialBuilder.C ../Loris/Breakpoint.C
LORISOBJ = ReassignedSpectrum.o FourierTransform.o LorisExceptions.o Notifier.o fftsg.o KaiserWindow.o SpectralPeakSelector.o Envelope.o LinearEnvelope.o Partial.o PartialBuilder.o Breakpoint.o 


all: loristest randomsplinetest

loris: ../lorisanalysis.cpp  
	$(CPP) $(CFLAGS) -c ../lorisanalysis.cpp $(LORISFILES)

loristest: loris loristest.cpp
	$(CPP) $(CFLAGS) lorisanalysis.o $(LORISOBJ) -lfftw3 -o loristest loristest.cpp

randomspline: ../randomspline.cpp
	$(CPP) $(CFLAGS) -c ../randomspline.cpp

randomsplinetest: randomspline
	$(CPP) $(CFLAGS) randomspline.o randomsplinetest.cpp -o randomsplinetest


