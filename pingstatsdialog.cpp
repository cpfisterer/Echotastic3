#include "pingstatsdialog.h"
#include "ui_pingstatsdialog.h"

PingStatsDialog::PingStatsDialog(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::PingStatsDialog)
{
    ui->setupUi(this);
}

PingStatsDialog::~PingStatsDialog()
{
    delete ui;
}

void PingStatsDialog::setBeams(int value){
    ui->beams->setText(tr("%1").arg(value));
}

void PingStatsDialog::setCompass(float value){
    value = (float)((int)(value*10))/10;
    ui->compass->setText(tr("%1 deg").arg(value));
}

void PingStatsDialog::setFocus(float value){
    value = (float)((int)(value*100))/100;
    ui->focus->setText(tr("%1 m").arg(value));
}

void PingStatsDialog::setGain(float value){
    value = (float)((int)(value*10))/10;
    ui->gain->setText(tr("%1 dB").arg(value));
}

void PingStatsDialog::setHumidity(float value){
    value = (float)((int)(value*10))/10;
    ui->humidity->setText(tr("%1 %").arg(value));
}

void PingStatsDialog::setLength(float value){
    value = (float)((int)(value*100))/100;
    ui->length->setText(tr("%l m").arg(value));
}

void PingStatsDialog::setPitch(float value){
    value = (float)((int)(value*10))/10;
    ui->pitch->setText(tr("%1 deg").arg(value));
}

void PingStatsDialog::setRoll(float value){
    value = (float)((int)(value*10))/10;
    ui->roll->setText(tr("%1 deg").arg(value));
}

void PingStatsDialog::setSamples(int value){
    ui->samples->setText(tr("%1").arg(value));
}

void PingStatsDialog::setSerialNumber(QString value){
    ui->serialNumber->setText(value);
}

void PingStatsDialog::setStart(float value){
    value = (float)((int)(value*100))/100;
    ui->start->setText(tr("%1 m").arg(value));
}
