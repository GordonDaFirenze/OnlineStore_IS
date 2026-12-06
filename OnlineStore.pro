#-------------------------------------------------
#
# Project created by QtCreator 2026-12-04T12:03:45
#
#-------------------------------------------------

QT       += core gui widgets

TARGET = OnlineStore
TEMPLATE = app

INCLUDEPATH += src src/models src/storage src/ui

SOURCES += src/main.cpp \
           src/ui/mainwindow.cpp \
           src/storage/csvstorage.cpp

HEADERS += src/ui/mainwindow.h \
           src/models/models.h \
           src/storage/csvstorage.h

FORMS   += src/ui/mainwindow.ui

QMAKE_CXXFLAGS += -finput-charset=Windows-1251 -fexec-charset=UTF-8
