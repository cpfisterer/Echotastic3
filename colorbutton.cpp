#include "colorbutton.h"

ColorButton::ColorButton(QWidget *parent)
        :QToolButton(parent)
{
    setColor(QColor(255,0,0,255));
    connect(this, SIGNAL(released()), this, SLOT(changeColor()));
}

//---------------------------------------------------------------
//  changeColor()
//  Slot that is called when user clicks button.  Presents user with
//  a color selection dialog box and if a valid color is selected,
//  changes the color of the button.
//---------------------------------------------------------------
void ColorButton::changeColor(){
    QColor newColor = QColorDialog::getColor(color,this);
    if(newColor.isValid()){
        setColor(newColor);
    }
}

//---------------------------------------------------------------
//  getColor()
//  Returns the current color for the button.
//---------------------------------------------------------------
QColor ColorButton::getColor(){
    return color;
}

//---------------------------------------------------------------
//  setColor()
//  Sets the color of the button.
//---------------------------------------------------------------
void ColorButton::setColor(QColor newColor){
    color = newColor;
    pixmap = QPixmap(QSize(this->size().width()-10,this->size().height()-10));
    pixmap.fill(color);
    this->setIcon(QIcon(pixmap));
    this->setIconSize(QSize(this->size().width()-10,this->size().height()-10));
}

