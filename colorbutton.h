#ifndef COLORBUTTON_H
#define COLORBUTTON_H

//---------------------------------------------------------------
//  ColorButton is a subclass of QToolButton that displays a
//  color and when clicked presents the user with a color
//  selection dialog box.  The color can be retrieved by calling
//  getColor().
//---------------------------------------------------------------

#include <QToolButton>
#include <QWidget>
#include <QPainter>
#include <QPaintEvent>
#include <QObject>
#include <QColorDialog>
#include <QtGlobal>

class ColorButton : public QToolButton
{
    Q_OBJECT
    QColor color;

public:
    QPixmap pixmap;
    ColorButton(QWidget *parent);
    QColor getColor();
    void setColor(QColor newColor);   

protected:

public slots:
    void changeColor();
};

#endif // COLORBUTTON_H
