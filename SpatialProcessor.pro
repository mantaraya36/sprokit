# -------------------------------------------------
# Project created by QtCreator 2010-11-25T17:54:35
# -------------------------------------------------
TARGET = SpatialProcessor
CONFIG += qt
OBJECTS_DIR = build
MOC_DIR = build/moc
UI_DIR = build/ui

# TEMPLATE = app
# Dependencies
LIBSDIFPATH = /usr/local/lib
SDIFHEADERPATH = /usr/local/include
macx { 
    CONFIG += x86
    
    # CONFIG += x86_64 ppc64
    LIBS += $${LIBSDIFPATH}/libsdif.dylib
    LIBS += -lsndfile \
        -lfftw3 \
        -lm \
        -ljack
    INCLUDEPATH += $${SDIFHEADERPATH}
    message(Building for OS X.)
}
else { 
    unix { 
        LIBS += $${LIBSDIFPATH}/libsdif.so
        LIBS += -lsndfile \
            -lfftw3 \
            -lm \
            -ljack
        INCLUDEPATH += $${SDIFHEADERPATH}
    }
    win32 { 
        LIBS += $${LIBSDIFPATH}/libsdif.dll
        LIBS += sndfile.dll \
            fftw3.dll \
            m.dll
        INCLUDEPATH += $${SDIFHEADERPATH}
    }
}
INCLUDEPATH += Loris/

# Sources
SOURCES = main.cpp \
    mainwindow.cpp \
    oscillator.cpp \
    oscillatorbank.cpp \
    randomspline.cpp \
    randomstream.cpp \
    sdifsynth.cpp \
    filesynth.cpp \
    testfilesynth.cpp \
    modulators.cpp \
    topology.cpp \
    synth.cpp \
    frequencybands.cpp \
    lpfilter.cpp \
    lorisanalysis.cpp \
    Loris/Analyzer.C \
    Loris/LorisExceptions.C \
    Loris/AssociateBandwidth.C \
    Loris/Notifier.C \
    Loris/Breakpoint.C \
    Loris/BreakpointUtils.C \
    Loris/Partial.C \
    Loris/PartialBuilder.C \
    Loris/Envelope.C \
    Loris/LinearEnvelope.C \
    Loris/F0Estimate.C \
    Loris/FourierTransform.C \
    Loris/ReassignedSpectrum.C \
    Loris/KaiserWindow.C \
    Loris/SpectralPeakSelector.C \
    Loris/phasefix.C \
    Loris/fftsg.c \ # trajectorygenerator.cpp \
    rtsynth.cpp \
    audiofilesynth.cpp \
    rtpartial.cpp \
    rtpartialbuilder.cpp
HEADERS = mainwindow.h \
    oscillator.h \
    oscillatorbank.h \
    randomspline.h \
    randomstream.h \
    sdifsynth.h \
    filesynth.h \
    testfilesynth.h \
    modulators.h \
    topology.h \
    synth.h \
    frequencybands.h \
    lpfilter.h \
    lorisanalysis.h \
    Loris/Analyzer.h \
    Loris/LorisExceptions.h \
    Loris/AssociateBandwidth.h \
    Loris/Notifier.h \
    Loris/Breakpoint.h \
    Loris/BreakpointUtils.h \
    Loris/Partial.h \
    Loris/PartialList.h \
    Loris/Envelope.h \
    Loris/LinearEnvelope.h \
    Loris/PartialPtrs.h \
    Loris/F0Estimate.h \
    Loris/FourierTransform.h \
    Loris/ReassignedSpectrum.h \
    Loris/KaiserWindow.h \
    Loris/SpectralPeaks.h \
    Loris/SpectralPeakSelector.h \
    Loris/PartialBuilder.h \
    Loris/BreakpointEnvelope.h \
    Loris/phasefix.h \ # trajectorygenerator.h \
    rtsynth.h \
    audiofilesynth.h \
    rtpartial.h \
    rtpartialbuilder.h
FORMS = mainwindow.ui
