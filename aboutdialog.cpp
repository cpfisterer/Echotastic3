#include "aboutdialog.h"
#include "ui_aboutdialog.h"

AboutDialog::AboutDialog(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::AboutDialog)
{
    QFont font;
    ui->setupUi(this);
    font.setBold(true);
    font.setPixelSize(20);
    ui->versionLabel->setFont(font);
    ui->versionLabel->setText(QString("Echotastic ").append(APP_VERSION));
    font.setBold(false);
    font.setPixelSize(12);
    ui->dateLabel->setFont(font);
    ui->credits->setFont(font);
    ui->versionHistory->setFont(font);
    ui->versionHistory->setAlignment(Qt::AlignJustify);
    ui->dateLabel->setText(QString("Release Date: ").append(COMPILE_DATE));
    ui->credits->setSource(QUrl("qrc:/text/About.html"));
    ui->versionHistory->setSource(QUrl("qrc:/text/VersionHistory.html"));
}

AboutDialog::~AboutDialog()
{
    delete ui;
}

void AboutDialog::changeEvent(QEvent *e)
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
