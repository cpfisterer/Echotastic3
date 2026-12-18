#include "legendwidget.h"

//---------------------------------------------------------------
//  LegendWidget()
//  Constructor.
//---------------------------------------------------------------
LegendWidget::LegendWidget(QWidget *parent)
    : QWidget(parent){
    colorMap = nullptr;
    minimum = -4.5;
    maximum = 4.5;
    unit = tr("dB");
    reverse = false;
}

//---------------------------------------------------------------
//  paintEvent()
//  Draws the legend with labels
//---------------------------------------------------------------
void LegendWidget::paintEvent(__attribute__((unused)) QPaintEvent *event){
    QRect r = rect(),mrect;
    QImage* image = new QImage(r.width(),r.height(),QImage::Format_ARGB32);
    QPainter *painter = new QPainter(this);
    QRgb value;
    QString message;
    QFont font("Arial");
    int i,j,num;
    float scaler = float(256.0/r.height());

    if(colorMap){
        for(i = 0; i < r.height(); i++){
            if(reverse & (QString::compare(unit,"dB",Qt::CaseInsensitive)!=0)){//If reverse and nunit not set to dB
                value = qRgb(colorMap[255-int(float(i)*scaler)].red,colorMap[255-int(float(i)*scaler)].green,colorMap[255-int(float(i)*scaler)].blue);
            }
            else{
                value = qRgb(colorMap[int(float(i)*scaler)].red,colorMap[int(float(i)*scaler)].green,colorMap[int(float(i)*scaler)].blue);
            }
            for(j = 0; j < r.width(); j++){
                image->setPixel(j,r.height()-i-1,value);
            }
        }
        painter->drawImage(r,*image);

        //This next section draws the lables, the number being determined by the legend height.
        font.setPixelSize(12);
        painter->setFont(font);     //Set font and font size
        painter->setPen(QColor(255, 255, 255, 255)); //Set color to opaque white
        num=int(fmax(3,r.height()/80));             //Adjust the number of labels based on the height of the legend.
        for(i = 0; i < num; i++){
            int temp = int(float(maximum-float(i)*(maximum-minimum)/float(num-1)))*10;
            if(fabs(temp/10)<1) message.setNum(float(temp/10.0)).append(unit);
            else message.setNum(int(temp/10)).append(unit);
            mrect.setX(0);mrect.setY(i*r.height()/(num-1)-(i>0)*10-(i==(num-1))*15);mrect.setWidth(r.width());mrect.setHeight(r.width());
            painter->drawText(mrect,Qt::AlignCenter,message);
        }
    }
    else{
        painter->fillRect(r,qRgb(0,0,0));
    }
    delete painter;
    delete image;
}

//---------------------------------------------------------------
//  setColorMap()
//  Sets the colormap and repaints the legend.
//---------------------------------------------------------------
void LegendWidget::setColorMap(Color *newMap){
    colorMap = newMap;
    repaint(rect());
}

//---------------------------------------------------------------
//  setRangeValues()
//  Sets the maximum and minimum values and repaints legend
//---------------------------------------------------------------
void LegendWidget::setRangeValues(float lower, float upper){
    minimum = lower;
    maximum = upper;
    repaint(rect());
}

void LegendWidget::setReverse(bool value){
    reverse = value;
    repaint(rect());
}

void LegendWidget::setUnits(QString string){
    unit = string;
    repaint(rect());
}

