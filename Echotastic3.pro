# -------------------------------------------------
# Project created by QtCreator 2009-07-25T20:29:52
# -------------------------------------------------
QT += core gui xml widgets
TARGET = Echotastic3
TEMPLATE = app

QMAKE_CXXFLAGS += -D_FILE_OFFSET_BITS=64 -Wno-unused-variable -Wno-unused-but-set-variable

CONFIG += c++11

SOURCES += main.cpp \
    biosonicsdata.cpp \
    mainwindow.cpp \
    pinglist.cpp \
    imageprocessing.cpp \
    sonardata.cpp \
    didsondata.cpp \
    simraddata.cpp \
    ewidget.cpp \
    legendwidget.cpp \
    settingsdialog.cpp \
    marklist.cpp \
    colorbutton.cpp \
    marksdialog.cpp \
    marklistmodel.cpp \
    zoomwindow.cpp \
    didsonframe.cpp \
    didsonwindow.cpp \
    vwidget.cpp \
    rulerwidget.cpp \
    plotwindow.cpp \
    setting.cpp \
    settingaction.cpp \
    coloraction.cpp \
    pwidget.cpp \
    configuration.cpp \
    edgetechdata.cpp \
    echo.cpp \
    trace.cpp \
    tracedetector.cpp \
    aboutdialog.cpp \
    abfilter.cpp \
    abtracker.cpp \
    associator.cpp \
    exportdatadialog.cpp \
    arisdata.cpp \
    arisframe.cpp
HEADERS += mainwindow.h \
    biosonicsdata.h \
    pinglist.h \
    imageprocessing.h \
    sonardata.h \
    didsondata.h \
    simraddata.h \
    ewidget.h \
    legendwidget.h \
    settingsdialog.h \
    marklist.h \
    colorbutton.h \
    marksdialog.h \
    marklistmodel.h \
    zoomwindow.h \
    didsonframe.h \
    didsonwindow.h \
    vwidget.h \
    rulerwidget.h \
    plotwindow.h \
    setting.h \
    settingaction.h \
    coloraction.h \
    pwidget.h \
    configuration.h \
    edgetechdata.h \
    echo.h \
    trace.h \
    tracedetector.h \
    aboutdialog.h \
    abfilter.h \
    abtracker.h \
    associator.h \
    exportdatadialog.h \
    arisdata.h \
    arisframe.h
FORMS += mainwindow.ui \
    settingsDialog.ui \
    marksdialog.ui \
    zoomwindow.ui \
    didsonwindow.ui \
    plotwindow.ui \
    configuration.ui \
    aboutdialog.ui \
    exportdatadialog.ui

exists(internal_sonar.pri) {
    include(internal_sonar.pri)
}

RESOURCES += echotasticResources.qrc

DEFINES += COMPILE_DATE=\\\"12/18/2026\\\" \
    APP_VERSION=\\\"3.0.26\\\"

macx{
    ICON = EchotasticIcon.icns
    QMAKE_MAC_SDK = /Applications/Xcode.app/Contents/Developer/Platforms/MacOSX.platform/Developer/SDKs/MacOSX27.3.sdk
    QMAKE_MACOSX_DEPLOYMENT_TARGET = 27.3
    QMAKE_CXXFLAGS += -include arm_acle.h
}
win32-g++{
    RC_FILE = echotastic.rc
}
