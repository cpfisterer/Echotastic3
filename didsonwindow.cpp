#include "didsonwindow.h"
#include "ui_didsonwindow.h"

DIDSONWindow::DIDSONWindow(QWidget *parent) :
    QWidget(parent),
    m_ui(new Ui::DIDSONWindow)
{
    m_ui->setupUi(this);
    timer = new QTimer(this);
    playing = false;
    freeze = false;
    frameRate = m_ui->frameRate->value();
    m_ui->fileLocation->setToolTip(tr("%1").arg(0));
    connect(m_ui->playButton,SIGNAL(clicked()), this, SLOT(play()));        //Connect the play button
    connect(m_ui->frameRate, SIGNAL(valueChanged(int)),SLOT(changeFrameRate(int)));
    connect(m_ui->lowerThreshold, SIGNAL(valueChanged(double)), m_ui->video, SLOT(setLowerThreshold(double)));
    connect(m_ui->upperThreshold, SIGNAL(valueChanged(double)), m_ui->video, SLOT(setUpperThreshold(double)));
    connect(m_ui->fileLocation, SIGNAL(sliderMoved(int)), this, SLOT(goToFrame(int)));
    connect(m_ui->lowerThreshold, SIGNAL(valueChanged(double)), this, SLOT(changeLowerThreshold(double)));
    connect(m_ui->upperThreshold, SIGNAL(valueChanged(double)), this, SLOT(changeUpperThreshold(double)));
    connect(m_ui->video, SIGNAL(locationChanged(QImage*)), this, SLOT(changeMouseLocation(QImage*)));
    connect(timer, SIGNAL(timeout()), this, SLOT(nextFrame()));
    setWindowTitle(tr("Video"));
}

DIDSONWindow::~DIDSONWindow()
{
    delete m_ui;
}

void DIDSONWindow::averageFrames(bool value){
    m_ui->video->setAverageFrames(value);
}

void DIDSONWindow::changeEvent(QEvent *e)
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

void DIDSONWindow::changeFrameRate(int value){
    frameRate = value;
    if(playing){
        timer->stop();
        timer->start(int(1.0/double(frameRate)*1000.0));
    }
    //Change timer interval if appropriate
}

void DIDSONWindow::changeMouseLocation(QImage *image){
    emit locationChanged(image);
}

void DIDSONWindow::changeLowerThreshold(double value){
    lowerThreshold = float(value);
    m_ui->lowerThreshold->setValue(value);
    emit lowerThresholdChanged(int(value));
    update();
}

void DIDSONWindow::changeUpperThreshold(double value){
    upperThreshold = float(value);
    m_ui->upperThreshold->setValue(value);
    emit upperThresholdChanged(int(value));
    update();
}

void DIDSONWindow::echogramLocation(float s, float p){
    if(!freeze){    //Only change frames based on echogram location if video is not frozen
        m_ui->video->setLocation(s);
        m_ui->video->goToFrame(int(p));
        //m_ui->fileLocation->setValue(int(m_ui->video->fileLocation()));
        m_ui->fileLocation->setValue(int(p/float(m_ui->video->getNumberOfFrames())*100));
        m_ui->fileLocation->setToolTip(tr("Frame %1").arg(m_ui->video->getFrameNumber()));
        m_ui->timeLabel->setText(m_ui->video->getCurrentTime());
    }
}

float DIDSONWindow::getLowerThreshold(){
    return float(m_ui->lowerThreshold->value());
}

float DIDSONWindow::getUpperThreshold(){
    return float(m_ui->upperThreshold->value());
}

void DIDSONWindow::goToFrame(int value){
    m_ui->video->goToFileLocation(value);
    m_ui->timeLabel->setText(m_ui->video->getCurrentTime());
    m_ui->fileLocation->setToolTip(tr("Frame %1").arg(m_ui->video->getFrameNumber()));
    emit changeLocation(m_ui->video->getFrameNumber());
}

void DIDSONWindow::keyPressEvent(QKeyEvent *event){
    switch(event->key()){
    case Qt::Key_Up:
        m_ui->frameRate->setValue(frameRate+1);
        break;
    case Qt::Key_Down:
        m_ui->frameRate->setValue(frameRate-1);
        break;
    case Qt::Key_Right:
        this->nextFrame();
        break;
    case Qt::Key_Left:
        m_ui->video->goToFrame(m_ui->video->getFrameNumber()-1);
        m_ui->fileLocation->setValue(int(m_ui->video->fileLocation()));
        m_ui->fileLocation->setToolTip(tr("Frame %1").arg(m_ui->video->getFrameNumber()));
        m_ui->timeLabel->setText(m_ui->video->getCurrentTime());
        emit changeLocation(m_ui->video->getFrameNumber());
        break;
    case Qt::Key_Space:
        this->play();
        break;
    case Qt::Key_Escape:
        this->setFocus();
        break;
    case Qt::Key_M:
        emit newMark(m_ui->video->getMark());
        m_ui->video->resetMark();
        break;
    case Qt::Key_Enter:
        emit newMark(m_ui->video->getMark());
        m_ui->video->resetMark();
        break;
    case Qt::Key_Return:
        emit newMark(m_ui->video->getMark());
        m_ui->video->resetMark();
        break;
    case Qt::Key_A:
        if(event->modifiers() == (Qt::ControlModifier|Qt::AltModifier)){
            m_ui->video->toggleAverageFrames();
        }
    break; default:
        QWidget::keyPressEvent(event);
    }

}

void DIDSONWindow::nextFrame(){
    m_ui->video->nextFrame();
    m_ui->fileLocation->setValue(int(m_ui->video->fileLocation()));
    m_ui->fileLocation->setToolTip(tr("Frame %1").arg(m_ui->video->getFrameNumber()));
    m_ui->timeLabel->setText(m_ui->video->getCurrentTime());
    emit changeLocation(m_ui->video->getFrameNumber());
}

void DIDSONWindow::play(){
    if(!playing){
        timer->start(int(1.0/double(frameRate)*1000.0));
        playing = true;
    }
    else{
        timer->stop();
        playing = false;
    }
}

void DIDSONWindow::setBackgroundCutoff(float value){
    m_ui->video->setBackgroundCutoff(value);
}

void DIDSONWindow::setColorMap(Color *map){
    m_ui->video->setColorMap(map);
}

void DIDSONWindow::setData(DIDSONData *data){
    if(playing){
        timer->stop();
        playing = false;
    }
    m_ui->video->setData(data);
    if(data){
        m_ui->frameRate->setValue(int(data->getPingRate()));
        m_ui->timeLabel->setText(m_ui->video->getCurrentTime());
        m_ui->video->update();
    }
}

void DIDSONWindow::setFlip(bool value){
    m_ui->video->setFlip(value);
}

void DIDSONWindow::setFreeze(bool value){
    freeze = value;
}

void DIDSONWindow::setLocationColor(QColor color){
    m_ui->video->setLocationColor(color);
}

void DIDSONWindow::setRemoveBackground(bool value){
    m_ui->video->setRemoveBackground(value);
}

void DIDSONWindow::setReverse(bool value){
    m_ui->video->setReverse(value);
}
