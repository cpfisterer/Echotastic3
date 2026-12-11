#ifndef SETTINGACTION_H
#define SETTINGACTION_H

#include <QObject>
#include <QAction>
#include "setting.h"

class SettingAction : public QAction
{
    Q_OBJECT
    Setting *setting;

public:
    SettingAction( QObject * parent);
    SettingAction( QObject *parent, FILE *file);
    Setting* getSetting();

public slots:
    void triggeredAction();

signals:
    void triggered(SettingAction* s);
};

#endif // SETTINGACTION_H
