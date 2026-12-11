#ifndef SIMRADDATA_H
#define SIMRADDATA_H

/*
 *  SimradData.h
 *  iSonar
 *
 *  Created by Carl Pfisterer on 6/27/09.
 *  Copyright 2009 Alaska Deptartment of Fish and Game. All rights reserved.
 *
 */

#include "sonardata.h"
#include <QDateTime>
#include <QDebug>
#include <QtGlobal>
#include <QObject>
#include <QProgressDialog>
#include <QMessageBox>
#include <QXmlStreamReader>
#include <QXmlStreamAttributes>

class SimradData : public SonarData {
    Q_OBJECT
    //Class members
protected:
    long long dateTime;
    float xAngleSensitivity,yAngleSensitivity;
    float xAngleOffset,yAngleOffset;
    float pwTable[5],gainTable[5],saCorrectionTable[5];
    float pulseLength,bandWidth;
    float sampleInterval;
    bool isEK80;

    //Class functions
public:
    SimradData();
    void exportHeader(FILE *saveFile,int number) override;

protected:
    void clearData() override;
    PingList* indexFile(FILE *filename) override;
    void parseConfigXML(QString string);
    void parseInitialXML(QString string);
    void readConfiguration(FILE *filename) override;
    void readEK60Configuration(FILE *filename);
    void readEK80Configuration(FILE *filename,int length);
    void readEK80InitialParameters(FILE *filename,int length);
    void readData(FILE *filename) override;
    void readTimes(FILE *filename);
};

#endif // SIMRADDATA_H
