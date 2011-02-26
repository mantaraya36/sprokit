#-------------------------------------------------
#
# Project created by QtCreator 2011-02-07T18:36:40
#
#-------------------------------------------------

QT       -= core gui

TARGET = MakeTestSdifs
CONFIG   += console
CONFIG   -= app_bundle

TEMPLATE = app

LIBSDIFPATH = /usr/local/lib
SDIFHEADERPATH = /usr/local/include
macx {
    CONFIG += x86

    # CONFIG += x86_64 ppc64
    LIBS += $${LIBSDIFPATH}/libsdif.dylib
    LIBS += -lsndfile
    INCLUDEPATH += $${SDIFHEADERPATH}
    message(Building for OS X.)
}
else {
    unix {
        LIBS += $${LIBSDIFPATH}/libsdif.so
        LIBS += -lsndfile
        INCLUDEPATH += $${SDIFHEADERPATH}
    }
    win32 {
        LIBS += $${LIBSDIFPATH}/libsdif.dll
        LIBS += sndfile.dll
        INCLUDEPATH += $${SDIFHEADERPATH}
    }
}

SOURCES += main.cpp
