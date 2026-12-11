#ifndef RULERWIDGET_H
#define RULERWIDGET_H

#include <QApplication>
#include <QPalette>
#include <QWidget>
#include <QObject>
#include <QPainter>
#include <QColor>
#include <QPaintEvent>
#include <QPainterPath>
#include <QBrush>
#include <QDateTime>
#include <QString>
#include <QDebug>
#include "math.h"

class RulerWidget : public QWidget
{
    Q_OBJECT
    QColor backgroundColor, textColor, locationColor;
    QString unitLabel;
    QDateTime startTime;
    float zeroValue, currentStart, valuePerPixel, maximumValue, locationScaler;
    int increment;//Pixels between values
    int offset, location;
    bool reverse;
    bool displayTime;

public:
    RulerWidget(QWidget *parent);
    enum Type{
        corner,
        horizontal,
        vertical
    };

    void recalculateValuePerPixel();
    void setBackgroundColor(QColor value);
    void setDisplayTime(bool value);
    void setLocationColor(QColor value);
    void setLocationScaler(float value);
    void setMaximumValue(float value);
    void setReverse(bool value);
    void setStartTime(QDateTime value);
    void setTextColor(QColor value);
    void setType(Type value);
    void setUnitLabel(QString value);
    void setValuePerPixel(float value);
    void setZeroValue(float value);

protected:
    Type type;
    void calculateIncrement();
    void paintEvent(QPaintEvent *event) override;

public slots:
    void changeOffset(int h, int v);
    void setLocation(int value);

};

#endif // RULERWIDGET_H
