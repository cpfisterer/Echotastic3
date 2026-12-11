#include "exportdatadialog.h"
#include "ui_exportdatadialog.h"

ExportDataDialog::ExportDataDialog(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::ExportDataDialog)
{
    ui->setupUi(this);
}

ExportDataDialog::~ExportDataDialog()
{
    delete ui;
}

void ExportDataDialog::changeEvent(QEvent *e)
{
    QDialog::changeEvent(e);
    switch (e->type()) {
    case QEvent::LanguageChange:
        ui->retranslateUi(this);
        break;
    default:
        break;
    }
}

int ExportDataDialog::getEnd(){
    return ui->end->value();
}

int ExportDataDialog::getStart(){
    return ui->start->value();
}

void ExportDataDialog::setInitialValues(int s, int e, int m){
    ui->start->setValue(s);
    ui->start->setMaximum(m);
    ui->end->setValue(e);
    ui->end->setMaximum(m);
}
