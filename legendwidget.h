#ifndef LEGENDWIDGET_H
#define LEGENDWIDGET_H

#include <QWidget>
#include <QPainter>
#include <QPaintEvent>
#include <QString>
#include "imageprocessing.h"

class LegendWidget : public QWidget
{
    Color *colorMap;
    float maximum,minimum;
    bool reverse;
    QString unit;
public:
    LegendWidget(QWidget *parent);
    void setColorMap(Color *newMap);
    void setRangeValues(float lower, float upper);
    void setUnits(QString string);
    void setReverse(bool value);
protected:
    void paintEvent(QPaintEvent *event) override;
};

#endif // LEGENDWIDGET_H
