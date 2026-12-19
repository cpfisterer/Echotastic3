#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QByteArray>
#include <QDialog>
#include <QFileDialog>
#include <QFileInfo>
#include <QMainWindow>
#include <QInputDialog>
#include <QLabel>
#include <QList>
#include <QMessageBox>
#include <QProgressBar>
#include <QStatusBar>
#include <QString>
#include <QTimer>
#include <QScrollBar>
#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <sstream>

#include "coloraction.h"
#include "didsondata.h"
#include "didsonframe.h"
#include "didsonwindow.h"
#include "ewidget.h"
#ifdef INCLUDE_HTI
    #include "htidata.h"
#endif
#include "marksdialog.h"
#include "rulerwidget.h"
#include "setting.h"
#include "settingsdialog.h"
#include "settingaction.h"
#include "simraddata.h"
#include "sonardata.h"
#include "zoomwindow.h"
#include "configuration.h"
#include "plotwindow.h"
#include "edgetechdata.h"
#include "aboutdialog.h"
#include "exportdatadialog.h"
#include "imageprocessing.h"
#include "arisdata.h"
#include "arisframe.h"
#include "biosonicsdata.h"

namespace Ui
{
    class MainWindow;
}

class MainWindow : public QMainWindow
{
    Q_OBJECT

    Color amberColorMap[256],BioSonicsColorMap[256],blueColorMap[256],blueGreenRedColorMap[256],bwColorMap[256],brownColorMap[256],brownWhiteColorMap[256];
    Color greenColorMap[256],HTIColorMap[256],SimradColorMap[256],wbColorMap[256],userMap[256];
    Configuration *configWindow;
    DIDSONWindow *didsonWindow;
    MarksDialog *marksDialog;
    QString fileName, currentDirectory,configName;
    QStringList fileList;
    int fileIndex;
    QLabel *rangeTimeLabel;
    QList<ColorAction*> colors;
    QList<SettingAction*> settings;
    SettingsDialog *settingsDialog;
    SonarData *sonarData;
    EWidget *viewer;
    ZoomWindow *zoomWindow;
    PlotWindow *oScopeWindow, *yRangeWindow, *xRangeWindow, *XYWindow;
    float *amplitude, *range, *xAngle, *xPosition, *yAngle, *yPosition;

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow() override;

public slots:
    void setRangeTime(float r,float t);
    void autoMark();
    void loadFisheye();

protected:
    void addColor(ColorAction *newColor);
    void closeEvent(QCloseEvent *event) override;
    QRect desktop();
    bool eventFilter(QObject *obj, QEvent *event) override;
    void initializeColorList();
    void initializeColorMaps();
    void initializeUserColorMap();
    void initializePlotWindows();
    ColorAction *getCurrentColor();
    int getCurrentColorIndex();
    SettingAction *getCurrentSetting();
    void loadMarks();
    void loadSettings();
    void loadSettings(char *name);
    bool mayLeave();
    void openFile(char *fileName,QString type);
    void openFileAtIndex(int index);    
    int promptOverwrite();
    int promptSave();
    void removeColorCheckMarks();
    void removeSettingCheckMarks();
    void retrieveOperatorInitials();
    void setupActions();
    void setColorMaps();
    void setSettings();
    void setWindowLocation(QWidget *window,QRect location);
    void writeSettings();

private:
    Ui::MainWindow *ui;

private slots:
    void about();
    void addSetting();
    void applySettings();
    void batchTrack();
    void changeLocation(int p);
    void changeLocation(float s, float p);
    void changePingStats();
    void changeSettings();
    void changeVideoLowerThreshold(int value);
    void changeVideoUpperThreshold(int value);
    void exportData();
    void exportEchogram();
    void exportSamples();
    void nextFile();
    void open();
    void openSetting();
    void previousFile();
    void quit();
    void removeSetting();  
    bool save();
    void saveSettings();
    void saveSettingsAs();
    void scrollToSelection(QModelIndexList selection);
    void selectColor(ColorAction *c);
    void selectSetting(SettingAction *s);
    void setColorByAngle();
    void setDisplayLengths();
    void setAverageFrames(bool value);
    void setFlip();
    void setRemoveBackground(bool value);
    void setRemoveVideoBackground(bool value);
    void setRotate();
    void setSmoothZoom(bool value);
    void setVideoFlip(bool value);
    void setVideoReverse(bool value);
    void showConfiguration();
    void showMarks();
    void showOScope();
    void showVideo();
    void showXRange();
    void showXY();
    void showYRange();
    void showZoomWindow();
    void setUpdateEntireScreen(bool value);
};

#endif // MAINWINDOW_H
