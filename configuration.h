#ifndef CONFIGURATION_H
#define CONFIGURATION_H

#include <QWidget>
#include <QDebug>
#include "math.h"

namespace Ui {
    class Configuration;
}

class Configuration : public QWidget {
    Q_OBJECT
public:
    Configuration(QWidget *parent = nullptr);
    ~Configuration() override;
    void clearText();
    void setCompass(float value);
    void setFocus(float value);
    void setGain(float value);
    void setHumidity(float value);
    void setPitch(float value);
    void setPower(QString value);
    void setRoll(float value);
    void setStart(float value);
    void setTemperature(float value);
    void setLength(float value);

public slots:
    void appendText(QString newText);

protected:
    void changeEvent(QEvent *e) override;

private:
    Ui::Configuration *ui;
};

#endif // CONFIGURATION_H
