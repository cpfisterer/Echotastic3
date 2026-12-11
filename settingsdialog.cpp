#include "settingsdialog.h"

SettingsDialog::SettingsDialog(QWidget *parent)
        :QDialog(parent)
{
    ui.setupUi(this);
    connect(ui.applyButton, SIGNAL(clicked()), this, SLOT(applyButtonClicked()));
    connect(ui.UseABTracker, SIGNAL(toggled(bool)),this,SLOT(useABTracker(bool)));
    connect(ui.UseX, SIGNAL(toggled(bool)),this,SLOT(trackX(bool)));
    connect(ui.UseY, SIGNAL(toggled(bool)),this, SLOT(trackY(bool)));
    connect(ui.UseZ, SIGNAL(toggled(bool)),this, SLOT(trackZ(bool)));
    this->useABTracker(ui.UseABTracker->isChecked());
    this->trackX(ui.UseX->isChecked());
    this->trackY(ui.UseY->isChecked());
    this->trackZ(ui.UseZ->isChecked());
    this->setWindowTitle("Settings");
}

void SettingsDialog::applyButtonClicked(){
    emit applySettings();
}

//---------------------------------------------------------------
//  Accessor functions to retrieve the values from the dialog
//  window.
//---------------------------------------------------------------

ABParameters SettingsDialog::getABParmaters(){
    ABParameters params;

    params.alphaX = ui.AlphaX->value();
    params.alphaY = ui.AlphaY->value();
    params.alphaZ = ui.AlphaZ->value();
    params.betaX = ui.BetaX->value();
    params.betaY = ui.BetaY->value();
    params.betaZ = ui.BetaZ->value();
    params.filterSize = ui.UseX->isChecked()+ui.UseY->isChecked()+ui.UseZ->isChecked();
    params.gate = ui.SearchRadius->value();
    params.initVX = ui.InitVelX->value();
    params.initVY = ui.InitVelY->value();
    params.initVZ = ui.InitVelZ->value();
    params.maxPingGap = ui.MaxMissedPings->value();
    params.minEchoes = ui.MinEchoesPerTrack->value();
    params.trackX = ui.UseX->isChecked();
    params.trackY = ui.UseY->isChecked();
    params.trackZ = ui.UseZ->isChecked();
    params.wtOffX = ui.WOX->value();
    params.wtOffY = ui.WOY->value();
    params.wtOffZ = ui.WOZ->value();
    params.wtSlpX = ui.WSX->value();
    params.wtSlpY = ui.WSY->value();
    params.wtSlpZ = ui.WSZ->value();

    return params;
}

float SettingsDialog::getAlpha(){
    return float(ui.alphaSpinBox->value());
}

QColor SettingsDialog::getBackground(){
    return ui.background->getColor();
}

QColor SettingsDialog::getBackgroundColor(){
    return ui.backgroundColorButton->getColor();
}

float SettingsDialog::getContrast(){
    return float(ui.contrastSpinBox->value());
}

float SettingsDialog::getCutoff(){
    return float(ui.cutoff->value());
}

int SettingsDialog::getDidsonCorrection(){
    return ui.amplitudeAdjustment->value();
}

bool SettingsDialog::getDisplayHighFrequency(){
    return ui.displayHighFrequency->checkState();
}

bool SettingsDialog::getDisplayLowFrequency(){
    return ui.displayLowFrequency->checkState();
}

bool SettingsDialog::getDisplayTransparency(){
    return ui.angleTransparency->checkState();
}

QColor SettingsDialog::getDownstreamColor(){
    return ui.downstreamColorButton->getColor();
}

float SettingsDialog::getGamma(){
    return float(ui.gammaSpinBox->value());
}

bool SettingsDialog::getGaussian(){
    return ui.gaussianFilter->isChecked();
}

QColor SettingsDialog::getLowColor(){
    return ui.lowerColor->getColor();
}

bool SettingsDialog::getLowpass(){
    return ui.lowPassFilter->isChecked();
}

float SettingsDialog::getLowerThreshold(){
    return float(ui.lowerThresholdSpinBox->value());
}

float SettingsDialog::getMinRange(){
    return float(ui.minRange->value());
}

float SettingsDialog::getMaxRange(){
    return float(ui.maxRange->value());
}

float SettingsDialog::getMaxVoltage(){
    return float(ui.maxVoltage->value());
}

bool SettingsDialog::getMedian(){
    return ui.medianFilter->isChecked();
}

QColor SettingsDialog::getMidColor(){
    return ui.midColor->getColor();
}

int SettingsDialog::getMinimumNumberPixels(){
    return ui.minimumNumberPixels->value();
}

float SettingsDialog::getMinVoltage(){
    return float(ui.minVoltage->value());
}

int SettingsDialog::getNumberOfCenterBeams(){
    return ui.numBeamsToAverage->value();
}

int SettingsDialog::getNumberOfPingsToAverage(){
    return ui.numPingsToAverage->value();
}

QColor SettingsDialog::getPositionColor(){
    return ui.positionColorButton->getColor();
}

float SettingsDialog::getRangeOffset(){
    return float(ui.rangeOffset->value());
}

float SettingsDialog::getRangeScaler(){
    return float(ui.rangeSpinBox->value());
}

bool SettingsDialog::getReverseAngle(){
    return ui.reverseAngle->isChecked();
}

int SettingsDialog::getSideScanCorrection(){
    return ui.amplitudeAdjustment_2->value();
}

bool SettingsDialog::getStarboard(){
    return ui.starboard->checkState();
}

float SettingsDialog::getTimeScaler(){
    return float(ui.timeSpinBox->value());
}

float SettingsDialog::getTVG(){
    return float(ui.tvgSpinBox->value());
}

QColor SettingsDialog::getUpperColor(){
    return ui.upperColor->getColor();
}

float SettingsDialog::getUpperThreshold(){
    return float(ui.upperThresholdSpinBox->value());
}

QColor SettingsDialog::getUpstreamColor(){
    return ui.upstreamColorButton->getColor();
}

bool SettingsDialog::getUseABTracker(){
    return ui.UseABTracker->isChecked();
}

bool SettingsDialog::getUseMaximumBeam(){
    return ui.useMaximum->checkState();
}

bool SettingsDialog::getUseVerticalAngle(){
    return  ui.useVertical->checkState();
}

bool SettingsDialog::getUseVoltage(){
    return ui.useVoltage->checkState();
}

float SettingsDialog::getVideoCutoff(){
    return float(ui.videoCutoff->value());
}

void SettingsDialog::setABParameters(ABParameters params){
    ui.UseX->setChecked(params.trackX);
    ui.UseY->setChecked(params.trackY);
    ui.UseZ->setChecked(params.trackZ);
    ui.AlphaX->setValue(params.alphaX);
    ui.AlphaY->setValue(params.alphaY);
    ui.AlphaZ->setValue(params.alphaZ);
    ui.BetaX->setValue(params.betaX);
    ui.BetaY->setValue(params.betaY);
    ui.BetaZ->setValue(params.betaZ);
    ui.InitVelX->setValue(params.initVX);
    ui.InitVelY->setValue(params.initVY);
    ui.InitVelZ->setValue(params.initVZ);
    ui.MaxMissedPings->setValue(params.maxPingGap);
    ui.SearchRadius->setValue(params.gate);
    ui.MinEchoesPerTrack->setValue(params.minEchoes);
    ui.WOX->setValue(params.wtOffX);
    ui.WOY->setValue(params.wtOffY);
    ui.WOZ->setValue(params.wtOffZ);
    ui.WSX->setValue(params.wtSlpX);
    ui.WSY->setValue(params.wtSlpY);
    ui.WSZ->setValue(params.wtSlpZ);
}

void SettingsDialog::setAlpha(float value){
    ui.alphaSpinBox->setValue(double(value));
}

void SettingsDialog::setBackground(QColor color){
    ui.background->setColor(color);
}

void SettingsDialog::setBackgroundColor(QColor color){
    ui.backgroundColorButton->setColor(color);
}

void SettingsDialog::setContrast(float value){
    ui.contrastSpinBox->setValue(double(value));
}

void SettingsDialog::setCutoff(float value){
    ui.cutoff->setValue(double(value));
}

void SettingsDialog::setDidsonCorrection(int value){
    ui.amplitudeAdjustment->setValue(value);
}

void SettingsDialog::setDisplayHighFrequency(bool value){
    ui.displayHighFrequency->setChecked(value);
}

void SettingsDialog::setDisplayLowFrequency(bool value){
    ui.displayLowFrequency->setChecked(value);
}

void SettingsDialog::setDisplayTransparency(bool value){
    ui.angleTransparency->setChecked(value);
}

void SettingsDialog::setDownstreamColor(QColor color){
    ui.downstreamColorButton->setColor(color);
}

void SettingsDialog::setGamma(float value){
    ui.gammaSpinBox->setValue(double(value));
}

void SettingsDialog::setGaussian(bool value){
    ui.gaussianFilter->setChecked(value);
}

void SettingsDialog::setLowColor(QColor color){
    ui.lowerColor->setColor(color);
}

void SettingsDialog::setLowpass(bool value){
    ui.lowPassFilter->setChecked(value);
}

void SettingsDialog::setLowerThreshold(float value){
    ui.lowerThresholdSpinBox->setValue(int(value));
}

void SettingsDialog::setMinRange(float value){
    ui.minRange->setValue(double(value));
}

void SettingsDialog::setMaxRange(float value){
    ui.maxRange->setValue(double(value));
}

void SettingsDialog::setMaxVoltage(float value){
    ui.maxVoltage->setValue(double(value));
}

void SettingsDialog::setMedian(bool value){
    ui.medianFilter->setChecked(value);
}

void SettingsDialog::setMidColor(QColor color){
    ui.midColor->setColor(color);
}

void SettingsDialog::setMinimumNumberPixels(int value){
    ui.minimumNumberPixels->setValue(value);
}

void SettingsDialog::setMinVoltage(float value){
    ui.minVoltage->setValue(double(value));
}

void SettingsDialog::setNoFilter(bool value){
    ui.noFilter->setChecked(value);
}

void SettingsDialog::setNumberOfCenterBeams(int value){
    ui.numBeamsToAverage->setValue(value);
}

void SettingsDialog::setNumberOfPingsToAverage(int value){
    ui.numPingsToAverage->setValue(value);
}

void SettingsDialog::setPositionColor(QColor color){
    ui.positionColorButton->setColor(color);
}

void SettingsDialog::setRangeOffset(float value){
    ui.rangeOffset->setValue(double(value));
}

void SettingsDialog::setRangeScaler(float value){
    ui.rangeSpinBox->setValue(double(value));
}

void SettingsDialog::setReverseAngle(bool value){
    ui.reverseAngle->setChecked(value);
}

void SettingsDialog::setSideScanCorrection(int value){
    ui.amplitudeAdjustment_2->setValue(value);
}

void SettingsDialog::setStarboard(bool value){
    ui.starboard->setChecked(value);
}

void SettingsDialog::setTimeScaler(float value){
    ui.timeSpinBox->setValue(double(value));
}

void SettingsDialog::setTVG(float value){
    ui.tvgSpinBox->setValue(int(value));
}

void SettingsDialog::setUpperColor(QColor color){
    ui.upperColor->setColor(color);
}

void SettingsDialog::setUpperThreshold(float value){
    ui.upperThresholdSpinBox->setValue(int(value));
}

void SettingsDialog::setUpstreamColor(QColor color){
    ui.upstreamColorButton->setColor(color);
}

void SettingsDialog::setUseABTracker(bool value){
    if(value){
        ui.UseABTracker->setChecked(value);
        ui.UseDetector->setChecked(false);
    }
    else{
        ui.UseDetector->setChecked(true);
        ui.UseABTracker->setChecked(value);
    }
}

void SettingsDialog::setUseMaximumBeam(bool value){
    ui.useMaximum->setChecked(value);
}

void SettingsDialog::setUseVerticalAngle(bool value){
    ui.useVertical->setChecked(value);
}

void SettingsDialog::setUseVoltage(bool value){
    ui.useVoltage->setChecked(value);
}

void SettingsDialog::setVideoCutoff(float value){
    ui.videoCutoff->setValue(double(value));
}

void SettingsDialog::trackX(bool value){
    ui.AlphaX->setEnabled(value);
    ui.BetaX->setEnabled(value);
    ui.WOX->setEnabled(value);
    ui.WSX->setEnabled(value);
    ui.InitVelX->setEnabled(false);
}

void SettingsDialog::trackY(bool value){
    ui.AlphaY->setEnabled(value);
    ui.BetaY->setEnabled(value);
    ui.WOY->setEnabled(value);
    ui.WSY->setEnabled(value);
    ui.InitVelY->setEnabled(false);
}

void SettingsDialog::trackZ(bool value){
    ui.AlphaZ->setEnabled(value);
    ui.BetaZ->setEnabled(value);
    ui.WOZ->setEnabled(value);
    ui.WSZ->setEnabled(value);
    ui.InitVelZ->setEnabled(false);
}

void SettingsDialog::useABTracker(bool value){
    ui.ABTrackerGroup->setEnabled(value);
    ui.detectorGroup->setEnabled(!value);
}
