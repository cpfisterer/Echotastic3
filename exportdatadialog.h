#ifndef EXPORTDATADIALOG_H
#define EXPORTDATADIALOG_H

#include <QDialog>

namespace Ui {
    class ExportDataDialog;
}

class ExportDataDialog : public QDialog
{
    Q_OBJECT

public:
    explicit ExportDataDialog(QWidget *parent = nullptr);
    ~ExportDataDialog() override;
    int getEnd();
    int getStart();
    void setInitialValues(int s, int e, int m);

protected:
    void changeEvent(QEvent *e) override;

private:
    Ui::ExportDataDialog *ui;
};

#endif // EXPORTDATADIALOG_H
