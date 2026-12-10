QT += widgets
CONFIG += c++17
TEMPLATE = app
TARGET = EventFilterDemo
msvc: CONFIG += no_moc_predefs

SOURCES += digitfilter.cpp hotkeyfilter.cpp main.cpp mainwindow.cpp
HEADERS += digitfilter.h hotkeyfilter.h mainwindow.h
