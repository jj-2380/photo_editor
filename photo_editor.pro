QT += core gui widgets concurrent
TEMPLATE = app
TARGET = lab-17
CONFIG += c++17 
#console
#DEFINES += QT_MESSAGELOGCONTEXT
#DEFINES -= QT_NO_DEBUG_OUTPUT

# You can make your code fail to compile if you use deprecated APIs.
# In order to do so, uncomment the following line.
# Please consult the documentation of the deprecated API in order to know
# how to port your code away from it.
# You can also select to disable deprecated APIs only up to a certain version of Qt.
#DEFINES += QT_DISABLE_DEPRECATED_UP_TO=0x060000 # disables all APIs deprecated in Qt 6.0.0 and earlier

# Input
HEADERS += include/filter2d.h \
           include/imageinfowidget.h \
           include/mainwindow.h \
           include/imagewidget.h \
           include/matrixinputdialog.h \
           include/RGBToY.h  \
           include/binarizationFunction.h \
           include/tiffCompressionDialog.h
SOURCES += main.cpp \
           source/filter2d.cpp \
           source/imageinfowidget.cpp \
           source/mainwindow.cpp \
           source/imagewidget.cpp \
           source/matrixinputdialog.cpp \
           source/RGBToY.cpp \
           source/binarizationFunction.cpp \
           source/tiffCompressionDialog.cpp