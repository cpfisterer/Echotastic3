#include <QApplication>
#include <QSettings>
#include <QStyleFactory>
#include <QOperatingSystemVersion>
#include "mainwindow.h"

int main(int argc, char *argv[])
{
    //QApplication::setGraphicsSystem(QString("opengl"));       //Improves graphics speed but has glitches
    QApplication a(argc, argv);
    //The block in the ifdef is used to set dark mode for Windows 10 when the dark theme is used

    // Get the current Windows version
    QOperatingSystemVersion currentOS = QOperatingSystemVersion::current();

    // Check if the OS is Windows and compare versions.  If Windows less than 11, set the theme based on system dark mode.
    // For Windows 11, Qt will set the version appropriately
    if (currentOS.type() == QOperatingSystemVersion::Windows) {
        if (currentOS < QOperatingSystemVersion(QOperatingSystemVersion::Windows, 10, 0, 22000)) {
            QSettings settings("HKEY_CURRENT_USER\\Software\\Microsoft\\Windows\\CurrentVersion\\Themes\\Personalize",QSettings::NativeFormat);
            if(settings.value("AppsUseLightTheme")==0){
                QPalette orig = qApp->palette();
                qApp->setStyle(QStyleFactory::create("Fusion"));
                QPalette darkPalette;
                QColor darkColor = QColor(43,43,43);
                QColor disabledColor = QColor(127,127,127);
                darkPalette.setColor(QPalette::Window, darkColor);
                darkPalette.setColor(QPalette::WindowText, Qt::white);
                darkPalette.setColor(QPalette::Base, darkColor.darker(150));
                darkPalette.setColor(QPalette::AlternateBase, darkColor);
                darkPalette.setColor(QPalette::ToolTipBase, Qt::white);
                darkPalette.setColor(QPalette::ToolTipText, Qt::white);
                darkPalette.setColor(QPalette::Text, Qt::white);
                darkPalette.setColor(QPalette::Disabled, QPalette::Text, disabledColor);
                darkPalette.setColor(QPalette::Button, darkColor.lighter(135));
                darkPalette.setColor(QPalette::ButtonText, Qt::white);
                darkPalette.setColor(QPalette::Disabled, QPalette::ButtonText, disabledColor);
                darkPalette.setColor(QPalette::BrightText, Qt::red);
                darkPalette.setColor(QPalette::Link, QColor(42, 130, 218));
                darkPalette.setColor(QPalette::Highlight, orig.highlight().color());
                darkPalette.setColor(QPalette::HighlightedText, Qt::black);
                darkPalette.setColor(QPalette::Disabled, QPalette::HighlightedText, disabledColor);
                qApp->setPalette(darkPalette);

                qApp->setStyleSheet("QToolTip { color: #ffffff; background-color: #2a82da; border: 1px solid white; }");
            }
        } else {
            qDebug() << "The Windows version is Windows 11 or later.";
        }
    } else {
        qDebug() << "The operating system is not Windows.";
    }

    MainWindow w;
    w.show();
    return a.exec();
}
