#ifndef VWIDGET_H
#define VWIDGET_H

#include <QObject>
#include <QWidget>
#include <QPainter>
#include <QPaintEvent>
#include <QtGlobal>
#include <QImage>
#include <QString>
#include <QTimer>
#include <QDebug>
#include <QColor>
#include <QMouseEvent>
#include <QPixmap>
#include "imageprocessing.h"
#include "didsonframe.h"
#include "didsondata.h"
#include "arisdata.h"
#include "arisframe.h"
#include "marklist.h"

class VWidget : public QWidget
{
    Q_OBJECT
    DIDSONFrame *frame;
    DIDSONData *didsonData;
    Color *colorMap;
    int *imageMap;
    bool flip,reverse,measuring,backgroundRemove;
    int widthExpansion;
    float lowerThreshold,upperThreshold;
    float location;
    float backgroundCutoff;
    QColor gridColor,locationColor;
    QPoint mouseLocation;
    QList<QPoint> measurementPath;
    QImage *zoomImage;
    int zoomSize;
    bool usePerspective;

public:
    VWidget(QWidget *parent);
    float fileLocation();
    QString getCurrentTime();
    int getFrameNumber();
    Mark *getMark();
    void resetMark();
    int getNumberOfFrames();
    void setColorMap(Color *map);
    void setData(DIDSONData *data);
    void setLocation(float value);
    void setLocationColor(QColor color);
    bool averageFrames;

protected:
    void drawGrid(QPainter *painter);
    void drawLocation(QPainter *painter);
    void drawMeasurementLine(QPainter *painter);
    void drawRangeLabels(QPainter *painter);
    void exportMap();
    unsigned char* expandImage(unsigned char* data, int w, int h);
    void flipHorizontally();
    void flipVertically();
    float *getAverageImage();
    QImage *getImage();
    QColor getTextColor();
    QColor getLineColor();
    float *getMedianImage();
    void initializeMap();
    void initializePerspectiveMap();
    void initializeSquareMap();
    void mapColorsPerspective(QImage *image, unsigned char* data);
    float measurementLength();
    void mouseMoveEvent(QMouseEvent *event) override;
    void mousePressEvent(QMouseEvent *event) override;
    void mouseReleaseEvent(QMouseEvent *event) override;
    void paintEvent(QPaintEvent *event) override;
    void resizeEvent (QResizeEvent *event ) override;
    void updateZoomWindow();

public slots:
    void goToFileLocation(int value);
    void goToFrame(int value);
    void nextFrame();
    void setAverageFrames(bool value);
    void setBackgroundCutoff(float value);
    void setFlip(bool value);
    void setLowerThreshold(double value);
    void setRemoveBackground(bool value);
    void setReverse(bool value);
    void setUpperThreshold(double value);
    void toggleAverageFrames();

signals:
    void locationChanged(QImage *image);
};

#endif // VWIDGET_H
