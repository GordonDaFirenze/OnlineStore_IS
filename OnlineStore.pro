#-------------------------------------------------
#
# Project created by QtCreator 2026-12-04T12:03:45
#
#-------------------------------------------------

QT       += core gui widgets

TARGET = OnlineStore
TEMPLATE = app

SOURCES += main.cpp \
           mainwindow.cpp \
           csvstorage.cpp

HEADERS += mainwindow.h \
           models.h \
           csvstorage.h

FORMS   += mainwindow.ui

QMAKE_CXXFLAGS += -finput-charset=Windows-1251 -fexec-charset=UTF-8
