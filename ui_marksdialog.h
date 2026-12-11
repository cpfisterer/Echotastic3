/********************************************************************************
** Form generated from reading UI file 'marksdialog.ui'
**
** Created by: Qt User Interface Compiler version 6.8.0
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_MARKSDIALOG_H
#define UI_MARKSDIALOG_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QDialog>
#include <QtWidgets/QGridLayout>
#include <QtWidgets/QHeaderView>
#include <QtWidgets/QLabel>
#include <QtWidgets/QTableView>
#include <QtWidgets/QVBoxLayout>

QT_BEGIN_NAMESPACE

class Ui_MarksDialog
{
public:
    QVBoxLayout *verticalLayout_2;
    QGridLayout *gridLayout;
    QLabel *label;
    QLabel *label_2;
    QLabel *label_3;
    QLabel *label_4;
    QLabel *numberLabel;
    QLabel *totalTimeLabel;
    QLabel *dateLabel;
    QLabel *startTimeLabel;
    QVBoxLayout *verticalLayout;
    QTableView *markList;

    void setupUi(QDialog *MarksDialog)
    {
        if (MarksDialog->objectName().isEmpty())
            MarksDialog->setObjectName("MarksDialog");
        MarksDialog->resize(870, 384);
        verticalLayout_2 = new QVBoxLayout(MarksDialog);
        verticalLayout_2->setObjectName("verticalLayout_2");
        gridLayout = new QGridLayout();
        gridLayout->setObjectName("gridLayout");
        label = new QLabel(MarksDialog);
        label->setObjectName("label");

        gridLayout->addWidget(label, 0, 0, 1, 1);

        label_2 = new QLabel(MarksDialog);
        label_2->setObjectName("label_2");
        label_2->setMaximumSize(QSize(120, 16777215));

        gridLayout->addWidget(label_2, 2, 0, 1, 1);

        label_3 = new QLabel(MarksDialog);
        label_3->setObjectName("label_3");
        label_3->setLayoutDirection(Qt::LayoutDirection::RightToLeft);

        gridLayout->addWidget(label_3, 0, 2, 1, 1);

        label_4 = new QLabel(MarksDialog);
        label_4->setObjectName("label_4");
        label_4->setLayoutDirection(Qt::LayoutDirection::RightToLeft);

        gridLayout->addWidget(label_4, 2, 2, 1, 1);

        numberLabel = new QLabel(MarksDialog);
        numberLabel->setObjectName("numberLabel");

        gridLayout->addWidget(numberLabel, 0, 1, 1, 1);

        totalTimeLabel = new QLabel(MarksDialog);
        totalTimeLabel->setObjectName("totalTimeLabel");

        gridLayout->addWidget(totalTimeLabel, 2, 1, 1, 1);

        dateLabel = new QLabel(MarksDialog);
        dateLabel->setObjectName("dateLabel");

        gridLayout->addWidget(dateLabel, 0, 3, 1, 1);

        startTimeLabel = new QLabel(MarksDialog);
        startTimeLabel->setObjectName("startTimeLabel");

        gridLayout->addWidget(startTimeLabel, 2, 3, 1, 1);


        verticalLayout_2->addLayout(gridLayout);

        verticalLayout = new QVBoxLayout();
        verticalLayout->setObjectName("verticalLayout");
        markList = new QTableView(MarksDialog);
        markList->setObjectName("markList");
        QFont font;
        font.setPointSize(12);
        markList->setFont(font);
        markList->setContextMenuPolicy(Qt::ContextMenuPolicy::DefaultContextMenu);
        markList->setProperty("showDropIndicator", QVariant(false));
        markList->setAlternatingRowColors(true);
        markList->setSelectionMode(QAbstractItemView::SelectionMode::ExtendedSelection);
        markList->setSelectionBehavior(QAbstractItemView::SelectionBehavior::SelectRows);
        markList->setShowGrid(false);
        markList->setGridStyle(Qt::PenStyle::SolidLine);
        markList->setSortingEnabled(true);
        markList->setWordWrap(false);
        markList->setCornerButtonEnabled(true);
        markList->horizontalHeader()->setDefaultSectionSize(70);
        markList->verticalHeader()->setVisible(false);
        markList->verticalHeader()->setMinimumSectionSize(16);
        markList->verticalHeader()->setDefaultSectionSize(16);

        verticalLayout->addWidget(markList);


        verticalLayout_2->addLayout(verticalLayout);


        retranslateUi(MarksDialog);

        QMetaObject::connectSlotsByName(MarksDialog);
    } // setupUi

    void retranslateUi(QDialog *MarksDialog)
    {
        MarksDialog->setWindowTitle(QCoreApplication::translate("MarksDialog", "Marks", nullptr));
        label->setText(QCoreApplication::translate("MarksDialog", "Number Of Tracks", nullptr));
        label_2->setText(QCoreApplication::translate("MarksDialog", "Total Time", nullptr));
        label_3->setText(QCoreApplication::translate("MarksDialog", "Date ", nullptr));
        label_4->setText(QCoreApplication::translate("MarksDialog", "Start Time", nullptr));
        numberLabel->setText(QCoreApplication::translate("MarksDialog", "Number", nullptr));
        totalTimeLabel->setText(QCoreApplication::translate("MarksDialog", "Time", nullptr));
        dateLabel->setText(QCoreApplication::translate("MarksDialog", "Date", nullptr));
        startTimeLabel->setText(QCoreApplication::translate("MarksDialog", "Time", nullptr));
    } // retranslateUi

};

namespace Ui {
    class MarksDialog: public Ui_MarksDialog {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_MARKSDIALOG_H
