#include "configuration.h"
#include "ui_configuration.h"

Configuration::Configuration(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::Configuration)
{
    ui->setupUi(this);
    clearText();
}

Configuration::~Configuration()
{
    delete ui;
}

void Configuration::changeEvent(QEvent *e)
{
    QWidget::changeEvent(e);
    switch (e->type()) {
    case QEvent::LanguageChange:
        ui->retranslateUi(this);
        break;
    default:
        break;
    }
}

void Configuration::clearText(){
    ui->textEdit->setText("<b>Sonar Configuration</b>\n\n");
    //ui->textEdit->append(tr("\n"));
}

void Configuration::appendText(QString newText){
    ui->textEdit->append(newText);
}

void Configuration::setCompass(float value){
    value = float(round(value));
    ui->compass->setText(tr("%1\u00B0").arg(double(value)));
}

void Configuration::setFocus(float value){
    value = float(int(value*100))/100;
    ui->focus->setText(tr("%1 m").arg(double(value)));
}

void Configuration::setGain(float value){
    ui->gain->setText(tr("%1 dB").arg(int(value)));
}

void Configuration::setHumidity(float value){
    value = float(int(value*10))/10;
    ui->humidity->setText(tr("%1 %").arg(double(value)));
}

void Configuration::setLength(float value){
    value = float(int(value*100))/100;
    ui->length->setText(tr("%1 m").arg(double(value)));
}

void Configuration::setPitch(float value){
    value = float(int(value*10))/10;
    ui->pitch->setText(tr("%1\u00B0").arg(double(value)));
}

void Configuration::setPower(QString value){
    ui->power->setText(value);
}

void Configuration::setRoll(float value){
    value = float(int(value*10))/10;
    ui->roll->setText(tr("%1\u00B0").arg(double(value)));
}

void Configuration::setStart(float value){
    value = float(int(value*100))/100;
    ui->start->setText(tr("%1 m").arg(double(value)));
}

void Configuration::setTemperature(float value){
    value = float(int(value*10))/10;
    ui->temperature->setText(tr("%1\u00B0 C").arg(double(value)));
}
