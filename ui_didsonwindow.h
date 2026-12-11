/********************************************************************************
** Form generated from reading UI file 'didsonwindow.ui'
**
** Created by: Qt User Interface Compiler version 6.8.0
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_DIDSONWINDOW_H
#define UI_DIDSONWINDOW_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QDoubleSpinBox>
#include <QtWidgets/QGridLayout>
#include <QtWidgets/QGroupBox>
#include <QtWidgets/QLabel>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QSlider>
#include <QtWidgets/QSpinBox>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>
#include <vwidget.h>

QT_BEGIN_NAMESPACE

class Ui_DIDSONWindow
{
public:
    QVBoxLayout *verticalLayout_2;
    VWidget *video;
    QGridLayout *gridLayout;
    QGroupBox *groupBox;
    QGridLayout *gridLayout_2;
    QPushButton *playButton;
    QSlider *fileLocation;
    QLabel *label_2;
    QLabel *timeLabel;
    QLabel *label_4;
    QDoubleSpinBox *lowerThreshold;
    QLabel *label_3;
    QSpinBox *frameRate;
    QDoubleSpinBox *upperThreshold;

    void setupUi(QWidget *DIDSONWindow)
    {
        if (DIDSONWindow->objectName().isEmpty())
            DIDSONWindow->setObjectName("DIDSONWindow");
        DIDSONWindow->setEnabled(true);
        DIDSONWindow->resize(543, 700);
        DIDSONWindow->setMinimumSize(QSize(0, 0));
        verticalLayout_2 = new QVBoxLayout(DIDSONWindow);
        verticalLayout_2->setObjectName("verticalLayout_2");
        verticalLayout_2->setContentsMargins(6, 6, 6, 12);
        video = new VWidget(DIDSONWindow);
        video->setObjectName("video");
        video->setMinimumSize(QSize(348, 256));

        verticalLayout_2->addWidget(video);

        gridLayout = new QGridLayout();
        gridLayout->setObjectName("gridLayout");
        groupBox = new QGroupBox(DIDSONWindow);
        groupBox->setObjectName("groupBox");
        QSizePolicy sizePolicy(QSizePolicy::Policy::Preferred, QSizePolicy::Policy::Minimum);
        sizePolicy.setHorizontalStretch(0);
        sizePolicy.setVerticalStretch(0);
        sizePolicy.setHeightForWidth(groupBox->sizePolicy().hasHeightForWidth());
        groupBox->setSizePolicy(sizePolicy);
        groupBox->setMinimumSize(QSize(401, 90));
        groupBox->setMaximumSize(QSize(500, 120));
        gridLayout_2 = new QGridLayout(groupBox);
#ifndef Q_OS_MAC
        gridLayout_2->setSpacing(-1);
#endif
        gridLayout_2->setObjectName("gridLayout_2");
        gridLayout_2->setSizeConstraint(QLayout::SizeConstraint::SetDefaultConstraint);
        gridLayout_2->setContentsMargins(6, 6, 6, 6);
        playButton = new QPushButton(groupBox);
        playButton->setObjectName("playButton");
        playButton->setFocusPolicy(Qt::FocusPolicy::ClickFocus);

        gridLayout_2->addWidget(playButton, 1, 0, 2, 1);

        fileLocation = new QSlider(groupBox);
        fileLocation->setObjectName("fileLocation");
        fileLocation->setFocusPolicy(Qt::FocusPolicy::ClickFocus);
        fileLocation->setMaximum(100);
        fileLocation->setOrientation(Qt::Orientation::Horizontal);

        gridLayout_2->addWidget(fileLocation, 0, 0, 1, 2);

        label_2 = new QLabel(groupBox);
        label_2->setObjectName("label_2");

        gridLayout_2->addWidget(label_2, 3, 0, 1, 1);

        timeLabel = new QLabel(groupBox);
        timeLabel->setObjectName("timeLabel");
        timeLabel->setLayoutDirection(Qt::LayoutDirection::RightToLeft);

        gridLayout_2->addWidget(timeLabel, 0, 2, 1, 2);

        label_4 = new QLabel(groupBox);
        label_4->setObjectName("label_4");

        gridLayout_2->addWidget(label_4, 1, 2, 1, 1);

        lowerThreshold = new QDoubleSpinBox(groupBox);
        lowerThreshold->setObjectName("lowerThreshold");
        lowerThreshold->setEnabled(true);
        lowerThreshold->setFocusPolicy(Qt::FocusPolicy::ClickFocus);
        lowerThreshold->setDecimals(1);
        lowerThreshold->setMinimum(-200.000000000000000);
        lowerThreshold->setMaximum(0.000000000000000);
        lowerThreshold->setValue(-40.000000000000000);

        gridLayout_2->addWidget(lowerThreshold, 3, 1, 1, 1);

        label_3 = new QLabel(groupBox);
        label_3->setObjectName("label_3");

        gridLayout_2->addWidget(label_3, 3, 2, 1, 1);

        frameRate = new QSpinBox(groupBox);
        frameRate->setObjectName("frameRate");
        frameRate->setFocusPolicy(Qt::FocusPolicy::ClickFocus);
        frameRate->setValue(4);

        gridLayout_2->addWidget(frameRate, 1, 3, 1, 1);

        upperThreshold = new QDoubleSpinBox(groupBox);
        upperThreshold->setObjectName("upperThreshold");
        upperThreshold->setFocusPolicy(Qt::FocusPolicy::ClickFocus);
        upperThreshold->setLayoutDirection(Qt::LayoutDirection::LeftToRight);
        upperThreshold->setDecimals(1);
        upperThreshold->setMinimum(-200.000000000000000);
        upperThreshold->setMaximum(0.000000000000000);

        gridLayout_2->addWidget(upperThreshold, 3, 3, 1, 1);


        gridLayout->addWidget(groupBox, 0, 0, 1, 1);


        verticalLayout_2->addLayout(gridLayout);


        retranslateUi(DIDSONWindow);

        QMetaObject::connectSlotsByName(DIDSONWindow);
    } // setupUi

    void retranslateUi(QWidget *DIDSONWindow)
    {
        DIDSONWindow->setWindowTitle(QCoreApplication::translate("DIDSONWindow", "Form", nullptr));
        groupBox->setTitle(QString());
        playButton->setText(QCoreApplication::translate("DIDSONWindow", "Play", nullptr));
        label_2->setText(QCoreApplication::translate("DIDSONWindow", "Lower Threshold", nullptr));
        timeLabel->setText(QCoreApplication::translate("DIDSONWindow", "Date/Time", nullptr));
        label_4->setText(QCoreApplication::translate("DIDSONWindow", "Frame Rate", nullptr));
        label_3->setText(QCoreApplication::translate("DIDSONWindow", "Upper Threshold", nullptr));
    } // retranslateUi

};

namespace Ui {
    class DIDSONWindow: public Ui_DIDSONWindow {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_DIDSONWINDOW_H
