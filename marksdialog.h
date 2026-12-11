#ifndef MARKSDIALOG_H
#define MARKSDIALOG_H

#include <QDialog>
#include <QItemSelectionModel>
#include <QItemSelection>
#include <QModelIndexList>
#include <QModelIndex>
#include <QWidget>
#include <QKeyEvent>
#include <QDebug>
#include <QMenu>
#include <QApplication>
#include <QClipboard>
#include "marklistmodel.h"

namespace Ui {
    class MarksDialog;
}

class MarksDialog : public QDialog {
    Q_OBJECT
    MarkListModel *dataModel;
    bool selectionFlag;
public:
    MarksDialog(QWidget *parent = nullptr);
    ~MarksDialog() override;
    void setData(MarkList *newData);
    void setDateLabel(QString label);
    void setNumberLabel(QString label);
    void setStartTimeLabel(QString label);
    void setTotalTimeLabel(QString label); 

protected:
    void changeEvent(QEvent *e) override;
    void keyReleaseEvent(QKeyEvent *event) override;

private:
    Ui::MarksDialog *m_ui;

public slots:    
    void changeSelection(const QItemSelection &selected, const QItemSelection &deselected);
    void changeSelection(QList<int> selection);
    void dataChanged();
    void showContextMenu(QPoint p);

signals:
    void selectionChanged(QModelIndexList s);
    void deleteSelection();
};

#endif // MARKSDIALOG_H
