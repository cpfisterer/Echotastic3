#ifndef PWIDGET_H
#define PWIDGET_H

#include <QWidget>
#include <QColor>
#include <QtDebug>
#include <QPainter>
#include <QPainterPath>
#include <QPaintEvent>
#include <QImage>
#include <QApplication>
#include <QPalette>
#include <math.h>

class PWidget : public QWidget
{
    Q_OBJECT
    int numberOfPoints;
    float *amplitude, maxX, maxY, minX, minY, threshold,xAngle, yAngle, *xData, *yData;
    QColor backgroundColor, lineColor, pointColor,beamColor,textColor;
    bool drawBeam, drawLine, drawPoints;

public:
    PWidget(QWidget *parent = nullptr);
    void paintEvent(QPaintEvent *event) override;
    void redraw();

protected:
    void drawBeamPath(QPainter *p);
    void drawAxisPath(QPainter *p);
    void drawLinePath(QPainter *p);
    void drawPointPath(QPainter *p);

signals:

public slots:
    void setAngles(float x, float y);
    void setData(float *x, float *y, float *a);
    void setDrawBeam(bool value);
    void setDrawLine(bool value);
    void setDrawPoints(bool value);
    void setNumberOfPoints(int value);
    void setThreshold(float value);
    void setXLimits(float min, float max);
    void setYLimits(float min, float max);
};

#endif // PWIDGET_H
