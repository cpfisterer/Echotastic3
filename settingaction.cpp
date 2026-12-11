#include "settingaction.h"

SettingAction::SettingAction( QObject * parent):
        QAction(parent)
{
    connect(this, SIGNAL(triggered()), this, SLOT(triggeredAction()));
    setting = new Setting();
    setText(setting->name);
    setCheckable(true);
}

SettingAction::SettingAction( QObject *parent, FILE *file):
        QAction(parent)
{
    connect(this, SIGNAL(triggered()), this, SLOT(triggeredAction()));
    setting = new Setting(file);
    setText(setting->name);
    setCheckable(true);
}

void SettingAction::triggeredAction(){
    emit triggered(this);
}

Setting* SettingAction::getSetting(){
    return setting;
}
