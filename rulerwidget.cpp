#include "rulerwidget.h"

RulerWidget::RulerWidget(QWidget *parent):QWidget(parent)
{
    QPalette sysPalette = qApp->palette();
    textColor = sysPalette.color(QPalette::Text);//QColor(255,255,255,255);//White
    backgroundColor = sysPalette.color(QPalette::Button);//QColor(40,40,50,255);//Black
    locationColor = sysPalette.color(QPalette::Highlight);//qApp->palette().highlight().color();//QColor(50,50,255,255);//Blue
    unitLabel = tr("");
    zeroValue = 0;
    currentStart = 0;
    increment = 75;
    offset = 0;
    valuePerPixel = 0;
    location = 0;
    locationScaler = 1.0;
    reverse = false;
    displayTime = false;
    startTime = QDateTime(QDate(1970,1,1).startOfDay());
}

void RulerWidget::calculateIncrement(){
    int numberOfLabels = 3;

    if(type == vertical){
        increment = int(fmin(75,(this->height())/numberOfLabels));
    }
    else if(type == horizontal){
        increment = int(fmin(75,(this->width())/numberOfLabels));
    }
}

void RulerWidget::changeOffset(int h, int v){
    if(type == horizontal) offset = h;
    else if(type == vertical) offset = v;
    update();
}

void RulerWidget::paintEvent(__attribute__((unused)) QPaintEvent *event){
    QPainter *painter = new QPainter(this);
    QPainterPath triangle;
    float temp1;
    QString numberString;
    QFont font("Arial");
    int x,timeOffset=displayTime*17;
    QColor color = qApp->palette().color(QPalette::Highlight);
    QColor back = qApp->palette().color(QPalette::Button);
    QColor text = qApp->palette().color(QPalette::Text);

    painter->fillRect(rect(),back);
    font.setPixelSize(12);
    painter->setFont(font);
    if(type == horizontal){
        painter->setPen(text);
        painter->drawText(5,15,unitLabel);
        for(int i=increment;i<rect().width();i+=increment){
            painter->setPen(text);
            painter->drawLine(i,rect().height()-3,i,rect().height());
            temp1=(float(i+offset)*valuePerPixel+zeroValue);
            temp1=float(floor(temp1*10.0f+0.5f))/10.0f;
            if(displayTime)numberString = startTime.addSecs(qint64(temp1*60)).toString(QString("hh:mm:ss"));
            else numberString = QString(tr("%1").arg(double(temp1)));
            if(reverse) painter->drawText(this->width()-i-10-timeOffset,15,numberString);
            else painter->drawText(i-10-timeOffset,15,numberString);
        }
        painter->setPen(color);     //Draw cursor position indicator
        x = int(float(locationScaler)*float(location)-float(offset));
        painter->drawLine(x,0,x,rect().height());
        triangle.moveTo(x,rect().height());
        triangle.lineTo(x-8,rect().height()-8);
        triangle.lineTo(x+8,rect().height()-8);
        triangle.lineTo(x,rect().height());
        painter->fillPath(triangle,QBrush(color,Qt::SolidPattern));
    }
    else if(type == vertical){
        painter->save();
        painter->setPen(text);
        painter->translate(15,40);
        painter->rotate(-90.0);
        painter->drawText(0,0,unitLabel);
        painter->restore();
        for(int i=increment;i<rect().height();i+=increment){
            painter->setPen(text);
            if(reverse) painter->drawLine(this->width()-3,this->height()-i,this->width(),this->height()-i);
            else painter->drawLine(rect().width()-3,i,rect().width(),i);
            painter->save();
            temp1=float(i+offset)*valuePerPixel+zeroValue;
            temp1=float(floor(temp1*10.0f+0.5f))/10.0f;
            if(displayTime)numberString = startTime.addSecs(qint64(temp1*60)).toString(QString("hh:mm:ss"));
            else numberString = QString(tr("%1").arg(double(temp1)));
            if(reverse){
                painter->translate(15,this->height()-i+10+timeOffset);
            }
            else{
                painter->translate(15,i+7+timeOffset);
            }
            painter->rotate(-90.0);
            painter->drawText(0,0,numberString);
            painter->restore();
        }
        painter->setPen(color);     //Draw cursor position indicator
        x = int(float(locationScaler)*float(location)-float(offset));
        painter->drawLine(0,x,rect().width(),x);
        triangle.moveTo(rect().width(),x);
        triangle.lineTo(rect().width()-8,x-8);
        triangle.lineTo(rect().width()-8,x+8);
        triangle.lineTo(rect().width(),x);
        painter->fillPath(triangle,QBrush(color,Qt::SolidPattern));
    }

    delete painter;
}

void RulerWidget::recalculateValuePerPixel(){
    if(type == horizontal){
        valuePerPixel = (maximumValue - zeroValue)/float(this->width());
    }
    else if(type == vertical){
        valuePerPixel = (maximumValue - zeroValue)/float(this->height());
    }
    this->calculateIncrement();
}

void RulerWidget::setBackgroundColor(QColor value){
    backgroundColor = value;
}

void RulerWidget::setDisplayTime(bool value){
    displayTime = value;
    update();
}

void RulerWidget::setLocation(int value){
    location = value;
    update();
}

void RulerWidget::setLocationColor(QColor value){
    locationColor = value;
}

void RulerWidget::setLocationScaler(float value){
    locationScaler = value;
    //qDebug() << "Location Scaler="<< locationScaler << " value=" << value;
}

void RulerWidget::setMaximumValue(float value){
    maximumValue = value;
    this->recalculateValuePerPixel();
}

void RulerWidget::setReverse(bool value){
    reverse = value;
}

void RulerWidget::setStartTime(QDateTime value){
    startTime = value;
}

void RulerWidget::setTextColor(QColor value){
    textColor = value;
}

void RulerWidget::setType(Type value){
    type = value;
}

void RulerWidget::setUnitLabel(QString value){
    unitLabel = value;
}

void RulerWidget::setValuePerPixel(float value){
    valuePerPixel = value;
}

void RulerWidget::setZeroValue(float value){
    zeroValue = value;
}

