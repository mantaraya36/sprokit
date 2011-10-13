#-------------------------------------------------
#
# Project created by QtCreator 2011-10-11T21:18:11
#
#-------------------------------------------------

QT       += core

QT       -= gui

TARGET = VariousTests
CONFIG   += console
CONFIG   -= app_bundle

TEMPLATE = app

macx {
	CONFIG += x86
	# CONFIG += x86_64 ppc64
#    LIBS += $${LIBSDIFPATH}/libsdif.dylib
	LIBS += -lsndfile \
		-lfftw3 \
		-lm \
#		-ljack
	message(Building for OS X.)
}
else {
	unix {
#        LIBS += $${LIBSDIFPATH}/libsdif.so
		LIBS += -lsndfile \
			-lfftw3 \
			-lm \
#			-ljack
	}
	win32 {
#        LIBS += $${LIBSDIFPATH}/libsdif.dll
		LIBS += sndfile.dll \
			fftw3.dll \
			m.dll
	}
}
INCLUDEPATH += Loris/

# Sources
SOURCES = main.cpp \
	../oscillator.cpp \
	../randomspline.cpp \
	../sdifsynth.cpp \
	../filesynth.cpp \
	../modulators.cpp \
	../topology.cpp \
	../synth.cpp \
	../testsynth.cpp \
	../frequencybands.cpp \
	../lorisanalysis.cpp \
	../Loris/LorisExceptions.C \
	../Loris/AssociateBandwidth.C \
	../Loris/Notifier.C \
	../Loris/Breakpoint.C \
	../Loris/BreakpointUtils.C \
	../Loris/Envelope.C \
	../Loris/LinearEnvelope.C \
	../Loris/F0Estimate.C \
	../Loris/FourierTransform.C \
	../Loris/ReassignedSpectrum.C \
	../Loris/KaiserWindow.C \
	../Loris/SpectralPeakSelector.C \
	../Loris/fftsg.c \ # trajectorygenerator.cpp \
	../rtpartial.cpp \
	../rtpartialbuilder.cpp
HEADERS = ../oscillator.h \
	../randomspline.h \
	../sdifsynth.h \
	../filesynth.h \
	../modulators.h \
	../topology.h \
	../synth.h \
	../testsynth.h \
	../frequencybands.h \
	../lorisanalysis.h \
	../Loris/LorisExceptions.h \
	../Loris/AssociateBandwidth.h \
	../Loris/Notifier.h \
	../Loris/Breakpoint.h \
	../Loris/BreakpointUtils.h \
	../Loris/PartialList.h \
	../Loris/Envelope.h \
	../Loris/LinearEnvelope.h \
	../Loris/PartialPtrs.h \
	../Loris/F0Estimate.h \
	../Loris/FourierTransform.h \
	../Loris/ReassignedSpectrum.h \
	../Loris/KaiserWindow.h \
	../Loris/SpectralPeaks.h \
	../Loris/SpectralPeakSelector.h \
	../Loris/BreakpointEnvelope.h \ # Loris/phasefix.h # trajectorygenerator.h \
	../rtpartial.h \
	../rtpartialbuilder.h

