#ifndef ZOOMWINDOW_H
#define ZOOMWINDOW_H

#include <QWidget>
#include <QtDebug>
#include <QPainter>
#include <QPaintEvent>
#include <QImage>

namespace Ui {
    class ZoomWindow;
}

class ZoomWindow : public QWidget {
    Q_OBJECT
    QImage *image;
    bool smoothImage;
public:
    ZoomWindow(QWidget *parent = nullptr);
    ~ZoomWindow() override;

protected:
    void changeEvent(QEvent *e) override;
    void paintEvent(QPaintEvent *event) override;

public slots:
    void setImage(QImage *newImage);
    void setSmoothImage(bool s);

private:
    Ui::ZoomWindow *m_ui;
};

#endif // ZOOMWINDOW_H
