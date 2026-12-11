/********************************************************************************
** Form generated from reading UI file 'zoomwindow.ui'
**
** Created by: Qt User Interface Compiler version 5.12.5
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_ZOOMWINDOW_H
#define UI_ZOOMWINDOW_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_ZoomWindow
{
public:

    void setupUi(QWidget *ZoomWindow)
    {
        if (ZoomWindow->objectName().isEmpty())
            ZoomWindow->setObjectName(QString::fromUtf8("ZoomWindow"));
        ZoomWindow->resize(300, 300);

        retranslateUi(ZoomWindow);

        QMetaObject::connectSlotsByName(ZoomWindow);
    } // setupUi

    void retranslateUi(QWidget *ZoomWindow)
    {
        ZoomWindow->setWindowTitle(QApplication::translate("ZoomWindow", "Zoom Window", nullptr));
    } // retranslateUi

};

namespace Ui {
    class ZoomWindow: public Ui_ZoomWindow {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_ZOOMWINDOW_H
