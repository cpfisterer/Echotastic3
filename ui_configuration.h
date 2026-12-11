/********************************************************************************
** Form generated from reading UI file 'configuration.ui'
**
** Created by: Qt User Interface Compiler version 5.12.5
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_CONFIGURATION_H
#define UI_CONFIGURATION_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QGridLayout>
#include <QtWidgets/QGroupBox>
#include <QtWidgets/QLabel>
#include <QtWidgets/QTextEdit>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_Configuration
{
public:
    QVBoxLayout *verticalLayout;
    QTextEdit *textEdit;
    QGroupBox *groupBox;
    QGridLayout *gridLayout;
    QLabel *label_3;
    QLabel *power;
    QLabel *label;
    QLabel *label_2;
    QLabel *compass;
    QLabel *pitch;
    QLabel *humidity;
    QLabel *label_8;
    QLabel *label_14;
    QLabel *roll;
    QLabel *label_7;
    QLabel *start;
    QLabel *length;
    QLabel *label_11;
    QLabel *focus;
    QLabel *label_13;
    QLabel *label_4;
    QLabel *temperature;
    QLabel *label_5;
    QLabel *gain;

    void setupUi(QWidget *Configuration)
    {
        if (Configuration->objectName().isEmpty())
            Configuration->setObjectName(QString::fromUtf8("Configuration"));
        Configuration->resize(396, 386);
        verticalLayout = new QVBoxLayout(Configuration);
        verticalLayout->setObjectName(QString::fromUtf8("verticalLayout"));
        textEdit = new QTextEdit(Configuration);
        textEdit->setObjectName(QString::fromUtf8("textEdit"));
        textEdit->setFrameShadow(QFrame::Sunken);
        textEdit->setReadOnly(true);

        verticalLayout->addWidget(textEdit);

        groupBox = new QGroupBox(Configuration);
        groupBox->setObjectName(QString::fromUtf8("groupBox"));
        gridLayout = new QGridLayout(groupBox);
        gridLayout->setObjectName(QString::fromUtf8("gridLayout"));
        label_3 = new QLabel(groupBox);
        label_3->setObjectName(QString::fromUtf8("label_3"));

        gridLayout->addWidget(label_3, 2, 0, 1, 1);

        power = new QLabel(groupBox);
        power->setObjectName(QString::fromUtf8("power"));

        gridLayout->addWidget(power, 3, 3, 1, 1);

        label = new QLabel(groupBox);
        label->setObjectName(QString::fromUtf8("label"));

        gridLayout->addWidget(label, 0, 0, 1, 1);

        label_2 = new QLabel(groupBox);
        label_2->setObjectName(QString::fromUtf8("label_2"));

        gridLayout->addWidget(label_2, 1, 0, 1, 1);

        compass = new QLabel(groupBox);
        compass->setObjectName(QString::fromUtf8("compass"));

        gridLayout->addWidget(compass, 0, 1, 1, 1);

        pitch = new QLabel(groupBox);
        pitch->setObjectName(QString::fromUtf8("pitch"));

        gridLayout->addWidget(pitch, 1, 1, 1, 1);

        humidity = new QLabel(groupBox);
        humidity->setObjectName(QString::fromUtf8("humidity"));

        gridLayout->addWidget(humidity, 3, 1, 1, 1);

        label_8 = new QLabel(groupBox);
        label_8->setObjectName(QString::fromUtf8("label_8"));

        gridLayout->addWidget(label_8, 3, 0, 1, 1);

        label_14 = new QLabel(groupBox);
        label_14->setObjectName(QString::fromUtf8("label_14"));

        gridLayout->addWidget(label_14, 1, 2, 1, 1);

        roll = new QLabel(groupBox);
        roll->setObjectName(QString::fromUtf8("roll"));

        gridLayout->addWidget(roll, 2, 1, 1, 1);

        label_7 = new QLabel(groupBox);
        label_7->setObjectName(QString::fromUtf8("label_7"));

        gridLayout->addWidget(label_7, 2, 2, 1, 1);

        start = new QLabel(groupBox);
        start->setObjectName(QString::fromUtf8("start"));

        gridLayout->addWidget(start, 0, 3, 1, 1);

        length = new QLabel(groupBox);
        length->setObjectName(QString::fromUtf8("length"));

        gridLayout->addWidget(length, 1, 3, 1, 1);

        label_11 = new QLabel(groupBox);
        label_11->setObjectName(QString::fromUtf8("label_11"));

        gridLayout->addWidget(label_11, 3, 2, 1, 1);

        focus = new QLabel(groupBox);
        focus->setObjectName(QString::fromUtf8("focus"));

        gridLayout->addWidget(focus, 2, 3, 1, 1);

        label_13 = new QLabel(groupBox);
        label_13->setObjectName(QString::fromUtf8("label_13"));

        gridLayout->addWidget(label_13, 0, 2, 1, 1);

        label_4 = new QLabel(groupBox);
        label_4->setObjectName(QString::fromUtf8("label_4"));

        gridLayout->addWidget(label_4, 4, 0, 1, 1);

        temperature = new QLabel(groupBox);
        temperature->setObjectName(QString::fromUtf8("temperature"));

        gridLayout->addWidget(temperature, 4, 1, 1, 1);

        label_5 = new QLabel(groupBox);
        label_5->setObjectName(QString::fromUtf8("label_5"));

        gridLayout->addWidget(label_5, 4, 2, 1, 1);

        gain = new QLabel(groupBox);
        gain->setObjectName(QString::fromUtf8("gain"));

        gridLayout->addWidget(gain, 4, 3, 1, 1);


        verticalLayout->addWidget(groupBox);


        retranslateUi(Configuration);

        QMetaObject::connectSlotsByName(Configuration);
    } // setupUi

    void retranslateUi(QWidget *Configuration)
    {
        Configuration->setWindowTitle(QApplication::translate("Configuration", "Collection Settings", nullptr));
        groupBox->setTitle(QApplication::translate("Configuration", "Ping/Frame Values", nullptr));
        label_3->setText(QApplication::translate("Configuration", "Roll:", nullptr));
        power->setText(QApplication::translate("Configuration", "NA", nullptr));
        label->setText(QApplication::translate("Configuration", "Compass:", nullptr));
        label_2->setText(QApplication::translate("Configuration", "Pitch:", nullptr));
        compass->setText(QApplication::translate("Configuration", "0.0\302\260", nullptr));
        pitch->setText(QApplication::translate("Configuration", "0.0\302\260", nullptr));
        humidity->setText(QApplication::translate("Configuration", "0 %", nullptr));
        label_8->setText(QApplication::translate("Configuration", "Humidity:", nullptr));
        label_14->setText(QApplication::translate("Configuration", "Win Length:", nullptr));
        roll->setText(QApplication::translate("Configuration", "0.0\302\260", nullptr));
        label_7->setText(QApplication::translate("Configuration", "Focus:", nullptr));
        start->setText(QApplication::translate("Configuration", "0.0 m", nullptr));
        length->setText(QApplication::translate("Configuration", "0.0 m", nullptr));
        label_11->setText(QApplication::translate("Configuration", "Power:", nullptr));
        focus->setText(QApplication::translate("Configuration", "NA", nullptr));
        label_13->setText(QApplication::translate("Configuration", "Win Start:", nullptr));
        label_4->setText(QApplication::translate("Configuration", "Temperature:", nullptr));
        temperature->setText(QApplication::translate("Configuration", "0\302\260 C", nullptr));
        label_5->setText(QApplication::translate("Configuration", "Gain:", nullptr));
        gain->setText(QApplication::translate("Configuration", "0 dB", nullptr));
    } // retranslateUi

};

namespace Ui {
    class Configuration: public Ui_Configuration {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_CONFIGURATION_H
