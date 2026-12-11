/********************************************************************************
** Form generated from reading UI file 'exportdatadialog.ui'
**
** Created by: Qt User Interface Compiler version 5.12.5
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_EXPORTDATADIALOG_H
#define UI_EXPORTDATADIALOG_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QDialog>
#include <QtWidgets/QDialogButtonBox>
#include <QtWidgets/QLabel>
#include <QtWidgets/QSpinBox>

QT_BEGIN_NAMESPACE

class Ui_ExportDataDialog
{
public:
    QDialogButtonBox *buttonBox;
    QSpinBox *start;
    QSpinBox *end;
    QLabel *label;
    QLabel *label_2;

    void setupUi(QDialog *ExportDataDialog)
    {
        if (ExportDataDialog->objectName().isEmpty())
            ExportDataDialog->setObjectName(QString::fromUtf8("ExportDataDialog"));
        ExportDataDialog->resize(294, 169);
        buttonBox = new QDialogButtonBox(ExportDataDialog);
        buttonBox->setObjectName(QString::fromUtf8("buttonBox"));
        buttonBox->setGeometry(QRect(70, 120, 191, 32));
        buttonBox->setOrientation(Qt::Horizontal);
        buttonBox->setStandardButtons(QDialogButtonBox::Cancel|QDialogButtonBox::Ok);
        start = new QSpinBox(ExportDataDialog);
        start->setObjectName(QString::fromUtf8("start"));
        start->setGeometry(QRect(160, 30, 101, 25));
        start->setMinimum(0);
        start->setValue(0);
        end = new QSpinBox(ExportDataDialog);
        end->setObjectName(QString::fromUtf8("end"));
        end->setGeometry(QRect(160, 70, 101, 25));
        end->setMinimum(1);
        end->setMaximum(50000);
        label = new QLabel(ExportDataDialog);
        label->setObjectName(QString::fromUtf8("label"));
        label->setGeometry(QRect(30, 32, 121, 20));
        label_2 = new QLabel(ExportDataDialog);
        label_2->setObjectName(QString::fromUtf8("label_2"));
        label_2->setGeometry(QRect(30, 73, 111, 20));

        retranslateUi(ExportDataDialog);
        QObject::connect(buttonBox, SIGNAL(accepted()), ExportDataDialog, SLOT(accept()));
        QObject::connect(buttonBox, SIGNAL(rejected()), ExportDataDialog, SLOT(reject()));

        QMetaObject::connectSlotsByName(ExportDataDialog);
    } // setupUi

    void retranslateUi(QDialog *ExportDataDialog)
    {
        ExportDataDialog->setWindowTitle(QApplication::translate("ExportDataDialog", "Export Data", nullptr));
        label->setText(QApplication::translate("ExportDataDialog", "Start Ping/Frame", nullptr));
        label_2->setText(QApplication::translate("ExportDataDialog", "End Ping/Frame", nullptr));
    } // retranslateUi

};

namespace Ui {
    class ExportDataDialog: public Ui_ExportDataDialog {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_EXPORTDATADIALOG_H
