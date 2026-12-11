#ifndef DIDSONWINDOW_H
#define DIDSONWINDOW_H

#include <QWidget>
#include <QTimer>
#include <QKeyEvent>
#include <QColor>
#include "vwidget.h"
#include "didsonframe.h"
#include "didsondata.h"
#include "imageprocessing.h"
#include "QDebug"

namespace Ui {
    class DIDSONWindow;
}

class DIDSONWindow : public QWidget {
    Q_OBJECT
    QTimer *timer;
    int frameRate;
    float lowerThreshold,upperThreshold;
    bool playing;
    bool freeze;
public:
    DIDSONWindow(QWidget *parent = nullptr);
    ~DIDSONWindow() override;
    void setData(DIDSONData *data);
    void setColorMap(Color *map);
    void setLocationColor(QColor color);
    float getLowerThreshold();
    float getUpperThreshold();
    void keyPressEvent(QKeyEvent *event) override;

public slots:
    void averageFrames(bool value);
    void changeFrameRate(int value);
    void changeMouseLocation(QImage *image);
    void changeLowerThreshold(double value);
    void changeUpperThreshold(double value);
    void goToFrame(int value);
    void nextFrame();
    void play();
    void setBackgroundCutoff(float value);
    void setFlip(bool value);
    void setFreeze(bool value);
    void setRemoveBackground(bool value);
    void setReverse(bool value);
    void echogramLocation(float s, float p);

protected:
    void changeEvent(QEvent *e) override;


private:
    Ui::DIDSONWindow *m_ui;

signals:
    void changeLocation(int p);
    void locationChanged(QImage *image);
    void lowerThresholdChanged(int value);
    void newMark(Mark *m);
    void upperThresholdChanged(int value);
};

#endif // DIDSONWINDOW_H
