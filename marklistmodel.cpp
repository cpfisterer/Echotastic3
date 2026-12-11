#include "marklistmodel.h"

//---------------------------------------------------------------
//  MarkListModel()
//  Constructor.
//---------------------------------------------------------------
MarkListModel::MarkListModel(QObject *parent):
        QAbstractTableModel(parent)
{
    marks = nullptr;
}

//---------------------------------------------------------------
//  columnCount()
//  Returns the number of columns in the marks list.  Currently
//  hard coded at 11.  Would probably be better to query the mark
//  list.
//---------------------------------------------------------------
int MarkListModel::columnCount(__attribute__((unused)) const QModelIndex &parent) const{
    return 11;
}

//---------------------------------------------------------------
// count()
// Returns the number of marks.
//---------------------------------------------------------------
int MarkListModel::count(){
    if(marks) return marks->count();
    else return 0;
}

int MarkListModel::downstream(){
    int down=0;
    for(int i=0; i<marks->count();i++){
        if(marks->get(i)->direction<0){
            down++;
        }
    }
    return down;
}

int MarkListModel::upstream(){
    int up=0;
    for(int i=0; i<marks->count();i++){
        if(marks->get(i)->direction>=0){
            up++;
        }
    }
    return up;
}

//---------------------------------------------------------------
//  data()
//  Returns the value in the mark list at the coordinates given
//  by index.
//---------------------------------------------------------------
QVariant MarkListModel::data(const QModelIndex &index, int role) const{
    Mark *mark;

    if(!index.isValid()) return QVariant(0);

    if(role == Qt::DisplayRole){
        if(marks && (marks->count()>0)){
            if((index.row() >= 0) && (index.row() < (marks->count()))){
                mark = marks->get(index.row());
                switch(index.column()){
                case(0):
                    return QVariant(mark->sample);
                case(1):
                    return QVariant(mark->pingNumber);
                case(2):
                    return QVariant(mark->time);
                case(3):
                    return QVariant(mark->range);
                case(4):
                    return QVariant(mark->amplitude);
                case(5):
                    return QVariant(mark->xangle);
                case(6):
                    return QVariant(mark->yangle);
                case(7):
                    return QVariant(mark->direction);
                case(8):
                    return QVariant(mark->length);
                case(9):
                    return QVariant(mark->area);
                case(10):
                    return QVariant(QString(mark->op));
                default:
                    return QVariant(0);
                }
            }
        }
    }
    return QVariant();
}

//---------------------------------------------------------------
//  headerData()
//  Returns the header descriptions.
//---------------------------------------------------------------
QVariant MarkListModel::headerData(int section, Qt::Orientation orientation, int role) const
{
    if (role != Qt::DisplayRole)
        return QVariant();

    if (orientation == Qt::Horizontal){
        switch(section){
            case(0):
                return QString("Sample");
            case(1):
                return QString("Ping Num");
            case(2):
                return QString("Time");
            case(3):
                return QString("Range");
            case(4):
                return QString("Amplitude");
            case(5):
                return QString("X Angle");
            case(6):
                return QString("Y Angle");
            case(7):
                return QString("Direction");
            case(8):
                return QString("Length");
            case(9):
                return QString("Area");
            case(10):
                return QString("Operator");
            default:
                return QString("Empty");
        }
    }
    else
        return QString("Mark %1").arg(section);
}

//---------------------------------------------------------------
//  rowCount()
//  Returns the number of rows in the marks list
//---------------------------------------------------------------
int MarkListModel::rowCount(__attribute__((unused)) const QModelIndex &parent) const{
    if(marks)
        return marks->count();
    else
        return 0;
}

//---------------------------------------------------------------
//  setData()
//  Sets the mark list to the new data.
//---------------------------------------------------------------
void MarkListModel::setData(MarkList *newData){
    marks = newData;
}

//---------------------------------------------------------------
//  sort()
//  Overrides the virtual function to sort the data by the specified
//  column.
//---------------------------------------------------------------
void MarkListModel::sort(int column, Qt::SortOrder order){
    bool ascending = false;
    //qDebug() << "Sorting data by column:" << column;

    if(order==Qt::AscendingOrder){
        ascending = true;
    }
    if(marks){
        marks->sort(column,ascending);
    }
    updateData();
}

//Trying to cause the dataview to update but not working so great.
void MarkListModel::updateData(){
    emit layoutChanged();
}
