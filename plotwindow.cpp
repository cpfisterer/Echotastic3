#include "plotwindow.h"
#include "ui_plotwindow.h"

PlotWindow::PlotWindow(QWidget *parent) :
    QWidget(parent),
    m_ui(new Ui::PlotWindow)
{
    m_ui->setupUi(this);
}

PlotWindow::~PlotWindow()
{
    delete m_ui;
}

void PlotWindow::changeEvent(QEvent *e)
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

void PlotWindow::redraw(){
    m_ui->plotWidget->redraw();
    update();
}

void PlotWindow::resizeEvent (__attribute__((unused)) QResizeEvent * event ){
}

void PlotWindow::setAngles(float x, float y){
    m_ui->plotWidget->setAngles(x,y);
}

void PlotWindow::setData(float *x, float *y, float *a){
    m_ui->plotWidget->setData(x,y,a);
}

void PlotWindow::setDrawBeam(bool value){
    m_ui->plotWidget->setDrawBeam(value);
}

void PlotWindow::setDrawLine(bool value){
    m_ui->plotWidget->setDrawLine(value);
}

void PlotWindow::setDrawPoints(bool value){
    m_ui->plotWidget->setDrawPoints(value);
}

void PlotWindow::setLabels(__attribute__((unused)) QString xLabel,__attribute__((unused)) QString yLabel){

}

void PlotWindow::setNumberOfPoints(int value){
    m_ui->plotWidget->setNumberOfPoints(value);
}

void PlotWindow::setReverseXAxis(__attribute__((unused)) bool value){

}

void PlotWindow::setReverseYAxis(__attribute__((unused)) bool value){

}

void PlotWindow::setThreshold(float value){
    m_ui->plotWidget->setThreshold(value);
}

void PlotWindow::setXLimits(float min, float max){

    m_ui->plotWidget->setXLimits(min,max);
}

void PlotWindow::setYLimits(float min, float max){
    m_ui->plotWidget->setYLimits(min,max);
}
