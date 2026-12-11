#ifndef PINGSTATSDIALOG_H
#define PINGSTATSDIALOG_H

#include <QDialog>

namespace Ui {
class PingStatsDialog;
}

class PingStatsDialog : public QDialog
{
    Q_OBJECT

public:
    explicit PingStatsDialog(QWidget *parent = 0);
    ~PingStatsDialog();
    void setSerialNumber(QString value);
    void setBeams(int value);
    void setSamples(int value);
    void setGain(float value);
    void setFocus(float value);
    void setHumidity(float value);
    void setCompass(float value);
    void setPitch(float value);
    void setRoll(float value);
    void setStart(float value);
    void setLength(float value);

private:
    Ui::PingStatsDialog *ui;
};

#endif // PINGSTATSDIALOG_H
