#ifndef EWIDGET_H
#define EWIDGET_H

#include <QWidget>
#include <QPainter>
#include <QPaintEvent>
#include <QObject>
#include <QtGlobal>
#include <QImage>
#include <QModelIndexList>
#include <QString>
#include <QList>
#include <QPixmap>
#include <QMessageBox>
#include <QScrollArea>
#include <QScrollBar>
#include <stdio.h>
#include <stdlib.h>
#include <vector>
#include <QGuiApplication>
#include <QScreen>
#include "sonardata.h"
#include "simraddata.h"
#include "htidata.h"
#include "didsondata.h"
#include "imageprocessing.h"
#include "marklist.h"
#include "trace.h"
#include "tracedetector.h"
#include "abtracker.h"

class EWidget : public QWidget
{
    Q_OBJECT
    SonarData *sonarData;
    Color *colorMap;
    QColor backgroundColor,downstreamColor,upstreamColor,traceColors[10];
    bool rotate,flip,displayAngles,displayVoltages,displayHorizontal;
    bool displayTransparency,filterBackground,drawing;
    bool displayMarks,displayTraces,displayNumberOfTracePixels,displayLengths;
    bool doLowpass, doMedian, doConvolve, hasChanged;
    float timeScaler,rangeScaler;
    float lowerThreshold,upperThreshold,gammaValue,contrastValue,maxVoltage,minVoltage;
    float minMarkRange,maxMarkRange;
    QRect selectionRect,previousRect;
    QPoint clickStart,clickEnd;
    bool selecting;
    MarkList *marks;
    QImage *zoomImage;
    int zoomSize;
    char op[4];
    float backgroundCutoff;
    QList<int> selectedMarks;
    QList<ImageFilter*> filters;
    RemoveBackground *backgroundFilter;
    MapDecibelToChar *decibelToCharFilter;
    MapVoltageToChar *voltageToCharFilter;
    MapAngleToChar *angleToCharFilter;
    ContrastGammaFilter *contrastGammaFilter;
    MedianFilter *medianFilter;
    ConvolveFilter *convolveFilter;
    LowPassFilter *lowpassFilter;
    TraceDetector *traces;
    int numberEchoesPerTrace;
    ABParameters abparameters;
    bool useABTracker;
    bool reverseAngle;
    bool updateEntireScreen;

public:
    EWidget(QWidget *parent);
    bool getHasChanged();
    void setABParameters(ABParameters params);
    void setBackgroundCutoff(float value);
    void setColorMap(Color *newMap);
    std::vector<std::vector<Echo*>* > getEchoes();
    void setColors(QColor c1, QColor c2, QColor c3);
    void setData(SonarData *newData);
    void setDisplayAngles(bool display);
    void setDisplayTransparency(bool value);
    void setDisplayVertical(bool value);
    void setFlip(bool doFlip);
    void setHasChanged(bool value);
    void setGammaContrast(float g, float c);
    MarkList* getMarkList();
    void setMaxRange(float value);
    void setMaxVoltage(float value);
    void setMinRange(float value);
    void setMinVoltage(float value);
    void setOperator(QString name);
    void setReverseAngle(bool value);
    void setRotate(bool rotation);
    void setScalers(float rs, float ts);
    void setThresholds(float lower, float upper);
    void setUpdateEntireScreen(bool value);
    void setUseABTracker(bool value);
    void setUseVoltage(bool value);

public slots:
    void addMark(Mark *mark);
    void autoMark();
    void deleteMarks();
    void setDisplayLengths(bool value);
    void setDisplayMarks(bool value);
    void setDisplayTraces(bool value);
    void setDoConvolve(bool value);
    void setDoLowpass(bool value);
    void setDoMedian(bool value);
    void setFilterBackground(bool value);
    void setNumberEchoesPerTrace(int value);
    void setSelection(QModelIndexList selection);

protected:
    void addMark(QPoint p,int dir);
    void addAutoMarks();
    void clearSelection();
    void createFilters();
    std::vector<std::vector<Echo*>* > detectEchoes(unsigned char* image,float *angles,int columns,int rows,float threshold);
    QRect desktop();
    void drawMarks(QRect r, QPainter *painter);
    void drawSelection(QPainter *painter);
    void drawTraces(QRect r,QPainter *painter);
    void exportEchoes();
    void fillFilterArray();
    QImage* getImage(QRect rect);
    QRect getVisibleRect();
    void initializeColorMaps();
    bool inMarks(QPoint p);
    void mapColors(QImage *image,unsigned char* data,Rectangle rect);
    void mapAngleColorsWithAlpha(QImage *image, unsigned char *angleData, unsigned char *data, Rectangle rect);
    void mouseMoveEvent(QMouseEvent *event) override;
    void mousePressEvent(QMouseEvent *event) override;
    void mouseReleaseEvent(QMouseEvent *event) override;
    void paintEvent(QPaintEvent *event) override;
    void setSize();    

signals:
    void locationChanged(float s, float p);
    void locationChanged(QImage *image);
    void markDataChanged();
    void marksSelected(QList<int> s);
    void updateGeometry(int h, int v);  

};

#endif // EWIDGET_H
