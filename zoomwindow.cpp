#include "zoomwindow.h"
#include "ui_zoomwindow.h"

ZoomWindow::ZoomWindow(QWidget *parent) :
    QWidget(parent),
    m_ui(new Ui::ZoomWindow)
{
    m_ui->setupUi(this);
    image = nullptr;
    smoothImage = true;
}

ZoomWindow::~ZoomWindow()
{
    delete m_ui;
}

void ZoomWindow::changeEvent(QEvent *e)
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
//  paintEvent()
//  Redraws the image and scales it to the size of the window.
//  Also draws a rectangle in the center that represents the location
//  of the cursor.
//---------------------------------------------------------------
void ZoomWindow::paintEvent(__attribute__((unused)) QPaintEvent *event){
    QPainter *painter = new QPainter(this);
    QRect source = this->rect();
    if(image){
        painter->setRenderHint(QPainter::SmoothPixmapTransform,smoothImage);
        QRect rect = image->rect();
        painter->drawImage(source,*image,rect);
    }
    else{
        painter->fillRect(source,QColor(0,0,0,255));
    }
    painter->setPen(QColor(0, 0, 255, 255));
    painter->drawRect(source.width()/2-10,source.height()/2-10,20,20);

    delete painter;
}

//---------------------------------------------------------------
//  setImage()
//  Slot that receives the image to be displayed.  Sets image
//  and calls update to redraw the window.
//---------------------------------------------------------------
void ZoomWindow::setImage(QImage *newImage){
    if(newImage){
        image = newImage;
        update();
    }
}

void ZoomWindow::setSmoothImage(bool s){
    smoothImage = s;
    update();
}
