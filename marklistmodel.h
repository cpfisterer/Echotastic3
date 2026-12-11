#ifndef MARKLISTMODEL_H
#define MARKLISTMODEL_H

#include <QAbstractTableModel>
#include <QString>
#include <Qt>
#include <QMap>
#include <QDebug>
#include "marklist.h"

class MarkListModel : public QAbstractTableModel
{
    Q_OBJECT
    MarkList *marks;
public:
    MarkListModel(QObject *parent);
    int columnCount(const QModelIndex &parent) const override;
    int count();
    int downstream();
    int upstream();
    QVariant data(const QModelIndex &index, int role) const override;
    QVariant headerData(int section, Qt::Orientation orientation, int role) const override;
    void sort( int column, Qt::SortOrder order = Qt::AscendingOrder ) override;
    int rowCount(const QModelIndex &parent) const override;
    void setData(MarkList *newData);
    void updateData();

private:
    using QAbstractTableModel::setData;
};

#endif // MARKLISTMODEL_H
