#-------------------------------------------------
#
# Project created by QtCreator 2011-09-14T13:07:31
#
#-------------------------------------------------

QT       += testlib

QT       -= gui

TARGET = tst_qteststest
CONFIG   += console
CONFIG   -= app_bundle

TEMPLATE = app


SOURCES += tst_qteststest.cpp \
    ../rtpartialbuilder.cpp \
    ../rtpartial.cpp \
    ../oscillator.cpp \
    ../Loris/Breakpoint.C
DEFINES += SRCDIR=\"$$PWD\"

HEADERS += \
    ../rtpartialbuilder.h \
    ../rtpartial.h \
    ../oscillator.h \
    ../Loris/SpectralPeaks.h \
    ../Loris/PartialList.h \
    ../Loris/Breakpoint.h








