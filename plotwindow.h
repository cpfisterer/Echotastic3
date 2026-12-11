#ifndef PLOTWINDOW_H
#define PLOTWINDOW_H

#include <QWidget>
#include <QString>
#include "rulerwidget.h"

namespace Ui {
    class PlotWindow;
}

class PlotWindow : public QWidget {
    Q_OBJECT

public:
    PlotWindow(QWidget *parent = nullptr);
    ~PlotWindow() override;
    void setAngles(float x, float y);
    void setData(float *x, float *y, float *a);
    void setDrawBeam(bool value);
    void setDrawLine(bool value);
    void setDrawPoints(bool value);
    void setLabels(QString xLabel, QString yLabel);
    void setNumberOfPoints(int value);
    void setReverseXAxis(bool value);
    void setReverseYAxis(bool value);
    void setThreshold(float value);
    void setXLimits(float min, float max);
    void setYLimits(float min, float max);    

protected:
    void changeEvent(QEvent *e) override;
    void resizeEvent ( QResizeEvent * event ) override;

private:
    Ui::PlotWindow *m_ui;

public slots:
    void redraw();
};

#endif // PLOTWINDOW_H
