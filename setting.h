#ifndef SETTING_H
#define SETTING_H

#include <QObject>
#include <QString>
#include <QInputDialog>
#include <stdlib.h>
#include <stdio.h>
#include <math.h>
#include <string.h>
#include <abfilter.h>

//---------------------------------------------------------------
//  This class uses public member variables for convience.  This
//  class contains a lot of variables and writting accessors would
//  be cumbersome.
//---------------------------------------------------------------
class Setting
{
public:
    char name[26];
    int echoRotate,echoFlip,removeBackground,videoReverse,videoFlip,videoRemoveBackground,showAngles,smoothZoom,averageFrames;
    int vidLowerThreshold,vidUpperThreshold;
    int echoLowerThreshold,echoUpperThreshold;
    float alpha,tvg,rScaler,tScaler;
    float gamma,contrast,minRange,maxRange;
    int numberToAverage;
    float cutoff,videoCutoff;
    int angleBackgroundRed,angleBackgroundGreen,angleBackgroundBlue;
    int upstreamRed,upstreamGreen,upstreamBlue;
    int downstreamRed,downstreamGreen,downstreamBlue;
    int backgroundRed,backgroundGreen,backgroundBlue;
    int lowerRed,lowerGreen,lowerBlue;
    int midRed,midGreen,midBlue;
    int upperRed,upperGreen,upperBlue;
    int positionRed,positionGreen,positionBlue;
    int useTransparency,useVertical,useMaximum;
    int numberOfCenterBeams,sonarEqnAdjustment,colorIndex;
    int sideScanCorrection,starboardShore;
    int displayHighFrequency,displayLowFrequency;
    float rangeOffset;
    int useVoltage;
    float maxVoltage;
    float minVoltage;
    int convolveFilter,lowpassFilter,medianFilter;
    int minimumNumberPixels;
    int useABTracker;
    ABParameters abparameters;
    int userDefinedColor;
    int displayLengths;
    int reverseAngle;
public:
    Setting();
    Setting(FILE *file);
    void readSetting(FILE *file);
    void writeSetting(FILE *file);
    void printSetting();
    void duplicateSetting(Setting *newSetting);
};

#endif // SETTING_H
