#ifndef DIDSONDATA_H
#define DIDSONDATA_H

/*
 *  DIDSONData.h
 *  Echotastic
 *
 *  Created by Carl Pfisterer on 6/27/09.
 *  Copyright 2009 Alaska Deptartment of Fish and Game. All rights reserved.
 *
 */

#include "sonardata.h"
#include "didsonframe.h"
#include <QDateTime>
#include <QDebug>
#include <QObject>
#include <QProgressDialog>

class DIDSONData: public SonarData {
    Q_OBJECT
protected:
    int numberOfBeams,fileHeaderLength,frameHeaderLength,frameLength,serialNumber;
    int frameNumber;    //The current frame number
    //int samplesPerChannel;
    int numberOfBeamsToAverage;
    int version;
    unsigned int m_nFlags;
    bool reverse;
    bool useMaximumBeam;
    bool bigLens;
    DIDSONFrame *frame;
    float didsonCorrection;
    float *videoBackground;

public:
    DIDSONData();
    ~DIDSONData() override;
    void exportHeader(FILE *saveFile,int number) override;
    float getCompass() override;
    float *getBackgroundFrame(int number);
    float getFocus() override;
    DIDSONFrame *getFrame();
    float getGain() override;
    float getHumidity() override;
    float getIndividualBeamWidth();
    float getLength() override;
    int getNumberOfBeamsToAverage();
    float getPitch() override;
    QString getPower() override;
    bool getReverse();
    float getRoll() override;
    QString getSerialNumber() override;
    float getStartRange() override;
    float getTemperature() override;
    float *getVideoBackground();
    bool isBigLens();
    void setNumberOfBeamsToAverage(int value);
    void setUseMaximumBeam(bool value);
    void setDidsonCorrection(float value);
    void setAlpha(float value) override;
    void setTVG(float value) override;
protected:
    void clearData() override;
    PingList *indexFile(FILE *newFile) override;
    void intializeBackground();
    void readConfiguration(FILE *newFile) override;
    void readConfigurationV3(FILE *newFile);
    void readConfigurationV4(FILE *newFile);
    void readData(FILE *newFile) override;
    void readTimes();
};

#endif // DIDSONDATA_H
