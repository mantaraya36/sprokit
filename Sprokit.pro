
TARGET = Sprokit
CONFIG += qt
OBJECTS_DIR = build
MOC_DIR = build/moc
UI_DIR = build/ui

QT += declarative

#CONFIG+= SP_USE_JACK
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
		 -lm
    INCLUDEPATH += $${SDIFHEADERPATH}
    ICON=Res/icon.icns
    message(Building for OS X.)
}
else { 
    unix { 
        LIBS += $${LIBSDIFPATH}/libsdif.so
        LIBS += -lsndfile \
            -lfftw3 \
			-lm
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
SOURCES = \
    oscillator.cpp \
    randomspline.cpp \
    sdifsynth.cpp \
    filesynth.cpp \
    modulators.cpp \
    topology.cpp \
    synth.cpp \
    frequencybands.cpp \
    lorisanalysis.cpp \
    Loris/LorisExceptions.C \
    Loris/AssociateBandwidth.C \
    Loris/Notifier.C \
    Loris/Breakpoint.C \
    Loris/BreakpointUtils.C \
    Loris/Envelope.C \
    Loris/LinearEnvelope.C \
    Loris/F0Estimate.C \
    Loris/FourierTransform.C \
    Loris/ReassignedSpectrum.C \
    Loris/KaiserWindow.C \
    Loris/SpectralPeakSelector.C \
    Loris/fftsg.c \ # trajectorygenerator.cpp \
    rtpartial.cpp \
    rtpartialbuilder.cpp \
    frequencyplot.cpp \
    plotpoint.cpp \
    Loris/Filter.C \
    plotline.cpp \
    modulatormatrix.cpp \
    mainwindow_sprokit.cpp \
    progressdialog.cpp \
    aboutdialog.cpp \
    configdialog.cpp \
    sprokitparameters.cpp \
    main_sprokit.cpp \
    processdialog.cpp \
    sprokitpresets.cpp
HEADERS = \
    oscillator.h \
    randomspline.h \
    sdifsynth.h \
    filesynth.h \
    modulators.h \
    topology.h \
    synth.h \
    frequencybands.h \
    lorisanalysis.h \
    Loris/LorisExceptions.h \
    Loris/AssociateBandwidth.h \
    Loris/Notifier.h \
    Loris/Breakpoint.h \
    Loris/BreakpointUtils.h \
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
    Loris/BreakpointEnvelope.h \ # Loris/phasefix.h # trajectorygenerator.h \
    rtpartial.h \
    rtpartialbuilder.h \
    testsynth.h \
    frequencyplot.h \
    plotpoint.h \
    Loris/Filter.h \
    plotline.h \
    modulatormatrix.h \
    mainwindow_sprokit.h \
    configdialog.h \
    aboutdialog.h \
    progressdialog.h \
    sprokitparameters.h \
    processdialog.h \
    sprokitpresets.h
FORMS = \
    mainwindow_sprokit.ui \
    progressdialog.ui \
    configdialog.ui \
    aboutdialog.ui \
    processdialog.ui \
    sprokitpresets.ui
SP_USE_JACK { 
	LIBS += -ljack
    SOURCES += rtsynth.cpp
    HEADERS += rtsynth.h
    DEFINES += SP_USE_JACK
}

OTHER_FILES += \
    qml/desktop/SpeakerCanvas.qml \
    qml/desktop/Speaker.qml \
    qml/desktop/ModulatorStream.qml

RESOURCES += \
    res.qrc



































