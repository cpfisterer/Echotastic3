/********************************************************************************
** Form generated from reading UI file 'aboutdialog.ui'
**
** Created by: Qt User Interface Compiler version 5.12.5
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_ABOUTDIALOG_H
#define UI_ABOUTDIALOG_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QDialog>
#include <QtWidgets/QDialogButtonBox>
#include <QtWidgets/QLabel>
#include <QtWidgets/QTabWidget>
#include <QtWidgets/QTextBrowser>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_AboutDialog
{
public:
    QDialogButtonBox *buttonBox;
    QLabel *label;
    QLabel *versionLabel;
    QLabel *dateLabel;
    QTabWidget *tabWidget;
    QWidget *tab;
    QTextBrowser *credits;
    QWidget *tab_2;
    QTextBrowser *versionHistory;

    void setupUi(QDialog *AboutDialog)
    {
        if (AboutDialog->objectName().isEmpty())
            AboutDialog->setObjectName(QString::fromUtf8("AboutDialog"));
        AboutDialog->resize(516, 365);
        QSizePolicy sizePolicy(QSizePolicy::Preferred, QSizePolicy::Preferred);
        sizePolicy.setHorizontalStretch(0);
        sizePolicy.setVerticalStretch(0);
        sizePolicy.setHeightForWidth(AboutDialog->sizePolicy().hasHeightForWidth());
        AboutDialog->setSizePolicy(sizePolicy);
        AboutDialog->setMinimumSize(QSize(516, 365));
        AboutDialog->setMaximumSize(QSize(516, 365));
        AboutDialog->setWindowOpacity(1.000000000000000);
        AboutDialog->setSizeGripEnabled(false);
        buttonBox = new QDialogButtonBox(AboutDialog);
        buttonBox->setObjectName(QString::fromUtf8("buttonBox"));
        buttonBox->setGeometry(QRect(390, 330, 121, 32));
        buttonBox->setOrientation(Qt::Horizontal);
        buttonBox->setStandardButtons(QDialogButtonBox::Close);
        label = new QLabel(AboutDialog);
        label->setObjectName(QString::fromUtf8("label"));
        label->setGeometry(QRect(1, 4, 111, 111));
        label->setPixmap(QPixmap(QString::fromUtf8(":/images/EchotasticIcon256.png")));
        label->setScaledContents(true);
        versionLabel = new QLabel(AboutDialog);
        versionLabel->setObjectName(QString::fromUtf8("versionLabel"));
        versionLabel->setGeometry(QRect(120, 10, 381, 31));
        QFont font;
        font.setPointSize(20);
        font.setBold(true);
        font.setWeight(QFont::Bold);
        versionLabel->setFont(font);
        versionLabel->setLayoutDirection(Qt::LeftToRight);
        versionLabel->setAlignment(Qt::AlignCenter);
        dateLabel = new QLabel(AboutDialog);
        dateLabel->setObjectName(QString::fromUtf8("dateLabel"));
        dateLabel->setGeometry(QRect(120, 40, 381, 20));
        dateLabel->setAlignment(Qt::AlignCenter);
        tabWidget = new QTabWidget(AboutDialog);
        tabWidget->setObjectName(QString::fromUtf8("tabWidget"));
        tabWidget->setGeometry(QRect(120, 70, 384, 251));
        tab = new QWidget();
        tab->setObjectName(QString::fromUtf8("tab"));
        credits = new QTextBrowser(tab);
        credits->setObjectName(QString::fromUtf8("credits"));
        credits->setEnabled(true);
        credits->setGeometry(QRect(0, 0, 378, 222));
        QFont font1;
        font1.setFamily(QString::fromUtf8("Arial"));
        credits->setFont(font1);
        credits->setSource(QUrl(QString::fromUtf8("qrc:/text/About.html")));
        credits->setOpenExternalLinks(true);
        tabWidget->addTab(tab, QString());
        tab_2 = new QWidget();
        tab_2->setObjectName(QString::fromUtf8("tab_2"));
        versionHistory = new QTextBrowser(tab_2);
        versionHistory->setObjectName(QString::fromUtf8("versionHistory"));
        versionHistory->setGeometry(QRect(0, 0, 378, 222));
        versionHistory->setSource(QUrl(QString::fromUtf8("qrc:/text/VersionHistory.html")));
        versionHistory->setOpenExternalLinks(false);
        tabWidget->addTab(tab_2, QString());

        retranslateUi(AboutDialog);
        QObject::connect(buttonBox, SIGNAL(accepted()), AboutDialog, SLOT(accept()));
        QObject::connect(buttonBox, SIGNAL(rejected()), AboutDialog, SLOT(reject()));

        tabWidget->setCurrentIndex(0);


        QMetaObject::connectSlotsByName(AboutDialog);
    } // setupUi

    void retranslateUi(QDialog *AboutDialog)
    {
        AboutDialog->setWindowTitle(QApplication::translate("AboutDialog", "About Echotastic", nullptr));
        label->setText(QString());
        versionLabel->setText(QApplication::translate("AboutDialog", "Echotastic 2.5", nullptr));
        dateLabel->setText(QApplication::translate("AboutDialog", "Release Date: 11/19/2010", nullptr));
        credits->setHtml(QApplication::translate("AboutDialog", "<!DOCTYPE HTML PUBLIC \"-//W3C//DTD HTML 4.0//EN\" \"http://www.w3.org/TR/REC-html40/strict.dtd\">\n"
"<html><head><meta name=\"qrichtext\" content=\"1\" /><style type=\"text/css\">\n"
"p, li { white-space: pre-wrap; }\n"
"</style></head><body style=\" font-family:'Arial'; font-size:13pt; font-weight:400; font-style:normal;\">\n"
"<p style=\"-qt-paragraph-type:empty; margin-top:0px; margin-bottom:0px; margin-left:0px; margin-right:0px; -qt-block-indent:0; text-indent:0px;\"><br /></p></body></html>", nullptr));
        tabWidget->setTabText(tabWidget->indexOf(tab), QApplication::translate("AboutDialog", "Credits", nullptr));
        versionHistory->setHtml(QApplication::translate("AboutDialog", "<!DOCTYPE HTML PUBLIC \"-//W3C//DTD HTML 4.0//EN\" \"http://www.w3.org/TR/REC-html40/strict.dtd\">\n"
"<html><head><meta name=\"qrichtext\" content=\"1\" /><style type=\"text/css\">\n"
"p, li { white-space: pre-wrap; }\n"
"</style></head><body style=\" font-family:'.Lucida Grande UI'; font-size:13pt; font-weight:400; font-style:normal;\">\n"
"<p style=\"-qt-paragraph-type:empty; margin-top:0px; margin-bottom:0px; margin-left:0px; margin-right:0px; -qt-block-indent:0; text-indent:0px;\"><br /></p></body></html>", nullptr));
        tabWidget->setTabText(tabWidget->indexOf(tab_2), QApplication::translate("AboutDialog", "Version History", nullptr));
    } // retranslateUi

};

namespace Ui {
    class AboutDialog: public Ui_AboutDialog {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_ABOUTDIALOG_H
