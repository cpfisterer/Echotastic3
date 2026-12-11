#ifndef SETTINGSDIALOG_H
#define SETTINGSDIALOG_H

#include <QDialog>
#include <QPushButton>
#include "ui_settingsDialog.h"
#include "abfilter.h"

class SettingsDialog : public QDialog
{
    Q_OBJECT
public: 
    SettingsDialog(QWidget *parent);
    ABParameters getABParmaters();
    float getAlpha();
    QColor getBackground();
    QColor getBackgroundColor();
    float getContrast();
    float getCutoff();
    int getDidsonCorrection();
    bool getDisplayHighFrequency();
    bool getDisplayLowFrequency();
    bool getDisplayTransparency();
    QColor getDownstreamColor();
    float getGamma();
    bool getGaussian();
    bool getLowpass();
    QColor getLowColor();
    float getLowerThreshold();
    float getMinRange();
    float getMaxRange();
    float getMaxVoltage();
    bool getMedian();
    QColor getMidColor();
    int getMinimumNumberPixels();
    float getMinVoltage();
    int getNumberOfCenterBeams();
    int getNumberOfPingsToAverage();
    QColor getPositionColor();
    float getRangeOffset();
    float getRangeScaler();
    bool getReverseAngle();
    int getSideScanCorrection();
    bool getStarboard();
    float getTimeScaler();
    float getTVG();
    QColor getUpperColor();
    float getUpperThreshold();
    QColor getUpstreamColor();
    bool getUseABTracker();
    bool getUseMaximumBeam();
    bool getUseVerticalAngle();
    bool getUseVoltage();
    float getVideoCutoff();
    void setABParameters(ABParameters params);
    void setAlpha(float value);
    void setBackground(QColor color);
    void setBackgroundColor(QColor color);
    void setContrast(float value);
    void setCutoff(float value);
    void setDidsonCorrection(int value);
    void setDisplayHighFrequency(bool value);
    void setDisplayLowFrequency(bool value);
    void setDisplayTransparency(bool value);
    void setDownstreamColor(QColor color);
    void setGamma(float value);
    void setGaussian(bool value);
    void setLowColor(QColor color);
    void setLowpass(bool value);
    void setLowerThreshold(float value);
    void setMinRange(float value);
    void setMaxRange(float value);
    void setMaxVoltage(float value);
    void setMedian(bool value);
    void setMidColor(QColor color);
    void setMinimumNumberPixels(int value);
    void setMinVoltage(float value);
    void setNoFilter(bool value);
    void setNumberOfCenterBeams(int value);
    void setNumberOfPingsToAverage(int value);
    void setPositionColor(QColor color);
    void setRangeOffset(float value);
    void setRangeScaler(float value);
    void setReverseAngle(bool value);
    void setSideScanCorrection(int value);
    void setStarboard(bool value);
    void setTVG(float value);
    void setTimeScaler(float value);
    void setUpperColor(QColor color);
    void setUpperThreshold(float value);
    void setUpstreamColor(QColor color);
    void setUseABTracker(bool value);
    void setUseMaximumBeam(bool value);
    void setUseVerticalAngle(bool value);
    void setUseVoltage(bool value);
    void setVideoCutoff(float value);

private:
    Ui::Settings ui;

protected slots:
    void applyButtonClicked();
    void trackX(bool value);
    void trackY(bool value);
    void trackZ(bool value);
    void useABTracker(bool value);

signals:
    void applySettings();
};

#endif // SETTINGSDIALOG_H
