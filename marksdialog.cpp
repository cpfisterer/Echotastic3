#include "marksdialog.h"
#include "ui_marksdialog.h"

//---------------------------------------------------------------
//  MarksDialog()
//  Constructor.  Sets the data model for the marks list and
//  connects the list with the model when changes occur.
//---------------------------------------------------------------
MarksDialog::MarksDialog(QWidget *parent) :
    QDialog(parent),
    m_ui(new Ui::MarksDialog)
{
    m_ui->setupUi(this);
    dataModel = new MarkListModel(this);
    m_ui->markList->setModel(dataModel);
    m_ui->markList->setContextMenuPolicy(Qt::CustomContextMenu);
    connect(m_ui->markList,SIGNAL(customContextMenuRequested(QPoint)),this,SLOT(showContextMenu(QPoint)));

    selectionFlag = false;
    connect(dataModel, SIGNAL(dataChanged(QModelIndex,QModelIndex)), m_ui->markList, SLOT(dataChanged(QModelIndex,QModelIndex)));
    connect(dataModel, SIGNAL(layoutChanged()),m_ui->markList, SLOT(reset()));
    connect(m_ui->markList->selectionModel(), SIGNAL(selectionChanged(QItemSelection,QItemSelection)), this, SLOT(changeSelection(QItemSelection,QItemSelection)));

    m_ui->markList->selectColumn(10);
    m_ui->markList->sortByColumn(10,Qt::DescendingOrder);
}

MarksDialog::~MarksDialog()
{
    delete m_ui;
}

//---------------------------------------------------------------
//  changeEvent()
//  Default change event
//---------------------------------------------------------------
void MarksDialog::changeEvent(QEvent *e)
{
    QWidget::changeEvent(e);
    switch (e->type()) {
    case QEvent::LanguageChange:
        m_ui->retranslateUi(this);
        break;
    default:
        break;
    }
}

//---------------------------------------------------------------
//  setData()
//  Calls the setData function of the data model and passes the
//  new data.
//---------------------------------------------------------------
void MarksDialog::setData(MarkList *newData){
    dataModel->setData(newData);
}

//---------------------------------------------------------------
//  dataChanged()
//  When mark is added or removed, call the updateData function
//  of the data model.
//---------------------------------------------------------------
void MarksDialog::dataChanged(){
    dataModel->updateData();
    m_ui->numberLabel->setText(tr("%1 Total/%2 Up/%3 Dn").arg(dataModel->count()).arg(dataModel->upstream()).arg(dataModel->downstream()));
}

//---------------------------------------------------------------
//  setNumberLabel()
//  Sets the total number of tracks in the dialog.
//---------------------------------------------------------------
void MarksDialog::setNumberLabel(QString label){
    m_ui->numberLabel->setText(label);
}

//---------------------------------------------------------------
//  setTotalTimeLabel()
//  Sets the total file duration in the dialog.
//---------------------------------------------------------------
void MarksDialog::setTotalTimeLabel(QString label){
    m_ui->totalTimeLabel->setText(label);
}

//---------------------------------------------------------------
//  setDateLabel()
//  Sets the date in the dialog.
//---------------------------------------------------------------
void MarksDialog::setDateLabel(QString label){
    m_ui->dateLabel->setText(label);
}

//---------------------------------------------------------------
//  setStartTimeLabel()
//  Sets the file start time in the dialog.
//---------------------------------------------------------------
void MarksDialog::setStartTimeLabel(QString label){
    m_ui->startTimeLabel->setText(label);
}

//---------------------------------------------------------------
//  changeSelection()
//  Responds to selection changed events from the QTable in the
//  marks dialog window and emits a selectionChanged signal
//  with the indices of selected items.
//---------------------------------------------------------------
void MarksDialog::changeSelection(__attribute__((unused)) const QItemSelection &selected,__attribute__((unused)) const QItemSelection &deselected){
    if(!selectionFlag){
        emit selectionChanged(m_ui->markList->selectionModel()->selectedRows());
    }
}

//---------------------------------------------------------------
//  changeSelection()
//  Overridden function that changes the selected rows in the
//  table based on passed list.
//---------------------------------------------------------------
void MarksDialog::changeSelection(QList<int> selection){
    int i;
    QModelIndex index;

    selectionFlag = true;
    m_ui->markList->clearSelection();
    for(i = 0; i < selection.count(); i++){
        index = m_ui->markList->model()->index(selection.at(i),0);
        m_ui->markList->selectionModel()->select(index,QItemSelectionModel::Select | QItemSelectionModel::Rows); //0x0022 is combination of Select and Rows
    }
    selectionFlag = false;
}

//---------------------------------------------------------------
//  keyReleasedEvent()
//  Responds to key released events.  Currently only responds to
//  the backspace and delete key to remove selection.
//---------------------------------------------------------------
void MarksDialog::keyReleaseEvent(QKeyEvent *event){
    switch(event->key()){
    case Qt::Key_Backspace:
            emit deleteSelection();
            break;
    case Qt::Key_Delete:
            emit deleteSelection();
            break;
    default:
            QDialog::keyReleaseEvent(event);
            break;
    }
}

//---------------------------------------------------------------
//  showContextMenu()
//  Displays a contextual menu in the marks list with the option
//  to copy data to clipboard.  If the user selects copy, it loops
//  through the data model to build a string which is added to the
//  clipboard.
//---------------------------------------------------------------
void MarksDialog::showContextMenu(QPoint p){
    QPoint globalPos = m_ui->markList->mapToGlobal(p);
    QMenu menu;

    menu.addAction("Copy");
    QAction *selection = menu.exec(globalPos);
    if(selection){
        QItemSelectionModel *selection = m_ui->markList->selectionModel();
        QModelIndexList indexes = selection->selectedIndexes();
        if(indexes.size() < 1){return;}
        QString selectedText;
        std::sort(indexes.begin(),indexes.end());       //Must sort first, otherwise it goes by each element of the column instead of row
        QModelIndex previous = indexes.first();
        indexes.removeFirst();
        QModelIndex current;
        Q_FOREACH(current,indexes){
            QVariant data = m_ui->markList->model()->data(previous);
            QString text = data.toString();
            selectedText.append(text);
            if(current.row() != previous.row()){
                selectedText.append('\n');
            }
            else{
                selectedText.append('\t');
            }
            previous = current;
        }
        selectedText.append(m_ui->markList->model()->data(current).toString());
        selectedText.append('\n');
        qApp->clipboard()->setText(selectedText);
    }
}
