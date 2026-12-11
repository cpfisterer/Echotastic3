#include "pwidget.h"

PWidget::PWidget(QWidget *parent) :
    QWidget(parent)
{
    QPalette sysPalette = qApp->palette();
    xData = nullptr;
    yData = nullptr;
    drawBeam = false;
    drawLine = false;
    drawPoints = false;
    //axisColor = QColor(0,0,0,255);
    backgroundColor = sysPalette.color(QPalette::Base);//QColor(0,0,0,255);    //Black
    lineColor = sysPalette.color(QPalette::Highlight);//QColor(0,255,0,255);        //Green
    textColor = sysPalette.color(QPalette::Text);
    pointColor = lineColor;//QColor(100,100,255,150);   //Blue
    pointColor.setAlpha(150);
    beamColor = lineColor;//QColor(255,125,125,255);      //Red
}

void PWidget::drawAxisPath(QPainter *p){
    int num, i;
    float value;
    QString text;

    p->setPen(textColor);
    p->drawRect(25,5,this->width()-30,this->height()-30);

    //Draw x-axis
    num = int(fmax(3,(this->width()-30)/100));
    for(i = 0; i < num; i++){
        value = float(i)*(maxX-minX)/float(num) + minX;
        text = tr("%1").arg(double(int(value*10))/10.0);
        p->drawText(25+i*(this->width()-30)/num,this->height()-7,text);
    }
    //Draw y-axis
    num = int(fmax(4,(this->height()-30)/100));
    for(i = 1; i < num; i++){
        p->save();
        p->translate(12,13+i*(this->height()-30)/num);
        value = maxY - float(i)*(maxY-minY)/float(num);
        p->rotate(-90.0);
        text = tr("%1").arg(double(int(value*10))/10);
        p->drawText(QRect(-10,0,40,12),Qt::AlignCenter,text);
        p->restore();
    }
}

void PWidget::drawBeamPath(QPainter *p){
    float degToRad = float(3.1415926/180);
    float yScaler = float(this->height()-30)/(maxY-minY);

    if(xAngle > 0 && yAngle > 0){           //draw elipse
        p->drawEllipse(25,5,this->width()-30,this->height()-30);
        p->drawLine(25,(this->rect().height()-30)/2+5,this->rect().width()-5,(this->rect().height()-30)/2+5);
        p->drawLine((this->rect().width()-25)/2+25,5,(this->rect().width()-25)/2+25,this->rect().height()-30);
    }
    else {
        float angle = fmax(xAngle,yAngle);  //Choose angle that is not zero
        p->drawLine(25,(this->height()-30)/2+5,this->width()-5,int((double(this->height())-30.0)/2.0+5.0+double(yScaler)*double(maxX)*tan(double(degToRad*angle)/2.0)));
        p->drawLine(25,(this->height()-30)/2+5,this->width()-5,int((this->height()-30)/2+5-double(yScaler*maxX)*tan(double(degToRad*angle)/2.0)));
    }
}

void PWidget::drawLinePath(QPainter *p){
    int i;
    float xScaler = float(this->rect().width()-30)/(maxX-minX);
    float yScaler = float(this->rect().height()-30)/(maxY-minY);
    float x,y,x2,y2;

    if(xData && yData){
        for(i = 1; i < numberOfPoints; i++){
            x = xScaler*(xData[i-1]-minX)+25;
            y = float(fmin(this->height()-25,float(this->height())-25-yScaler*(yData[i-1]-minY)));
            x2 = xScaler*(xData[i]-minX)+25;
            y2 = float(fmin(this->height()-25,float(this->height())-25-yScaler*(yData[i]-minY)));
            p->drawLine(int(x),int(y),int(x2),int(y2));
        }
    }
}

void PWidget::drawPointPath(QPainter *p){
    int i;
    float xScaler = float(this->rect().width()-30)/(maxX-minX);
    float yScaler = float(this->rect().height()-30)/(maxY-minY);
    float x,y;
    QColor color = qApp->palette().color(QPalette::Highlight);
    color.setAlpha(150);

    if(xData && yData){
        for(i = 0; i < numberOfPoints; i++){
            if(amplitude[i] > threshold){
                x = float(fmax(25,xScaler*(xData[i]-minX)+25));
                y = float(fmin(this->height()-25,float(this->height()-25)-yScaler*(yData[i]-minY)));
                p->fillRect(int(x-2),int(y-2),4,4,color);
            }
        }
    }
}

void PWidget::paintEvent(__attribute__((unused))QPaintEvent *event){
    QPainter *painter = new QPainter(this);
    QPalette sysPalette = qApp->palette();
    backgroundColor = sysPalette.color(QPalette::Base);//QColor(0,0,0,255);    //Black
    lineColor = sysPalette.color(QPalette::Highlight);//QColor(0,255,0,255);        //Green
    textColor = sysPalette.color(QPalette::Text);

    painter->fillRect(this->rect(),backgroundColor);
    painter->setRenderHint(QPainter::Antialiasing,true);
    if(xData && yData){
        this->drawAxisPath(painter);
        if(drawLine){
            painter->setPen(lineColor);
            this->drawLinePath(painter);
        }
        if(drawPoints){
            painter->setPen(pointColor);
            this->drawPointPath(painter);
        }
        if(drawBeam){
            painter->setPen(beamColor);
            this->drawBeamPath(painter);
        }
    }
    //qDebug() << "Is visible:" << this->isVisible();
    delete painter;
}

void PWidget::redraw(){
    this->update();
}

void PWidget::setAngles(float x, float y){
    xAngle = x;
    yAngle = y;
}

void PWidget::setData(float *x, float *y, float *a){
    amplitude = a;
    xData = x;
    yData = y;
}

void PWidget::setDrawBeam(bool value){
    drawBeam = value;
}

void PWidget::setDrawLine(bool value){
    drawLine = value;
}

void PWidget::setDrawPoints(bool value){
    drawPoints = value;
}

void PWidget::setNumberOfPoints(int value){
    numberOfPoints = value;
}

void PWidget::setThreshold(float value){
    threshold = value;
}

void PWidget::setXLimits(float min, float max){
    maxX = max;
    minX = min;
}

void PWidget::setYLimits(float min, float max){
    maxY = max;
    minY = min;
}
