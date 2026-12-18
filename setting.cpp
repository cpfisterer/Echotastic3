#include "setting.h"

//---------------------------------------------------------------
//  Set the default values for the setting in the constructor
//---------------------------------------------------------------
Setting::Setting()
{
    int i;
    bool ok = false;

    //Obtain a setting description from the user when creating new setting
    QString strata=QInputDialog::getText(nullptr,QObject::tr("Enter Setting Description"),QObject::tr("Enter Description for New Setting (25 characters maximum)"),QLineEdit::Normal,QObject::tr("Strata"),&ok);
    if(!ok || strata.trimmed().isEmpty()){
        strata = QString("Default Strata");
    }
    for(i = 0; i<(strata.size()<25 ? strata.size():25); i++){
        name[i] = strata.toLocal8Bit().at(i);
    }
    name[i] = '\0';

    echoRotate = false;
    echoFlip = false;
    removeBackground = false;
    showAngles = false;
    videoReverse = false;
    videoFlip = true;
    videoRemoveBackground = false;
    vidLowerThreshold = -40;
    vidUpperThreshold = 0;
    echoLowerThreshold = -40;
    echoUpperThreshold = 0;
    alpha = 0.0;
    tvg = 40.0;
    rScaler = 1.0;
    tScaler = 1.0;
    gamma = 1.0;
    contrast = 1.0;
    numberToAverage = 250;
    cutoff = 1.9f;
    videoCutoff = 10.0;
    angleBackgroundRed = 255;angleBackgroundGreen = 255; angleBackgroundBlue = 255;
    upstreamRed = 255; upstreamGreen = 0; upstreamBlue = 255;
    downstreamRed = 0; downstreamGreen = 0; downstreamBlue = 255;
    backgroundRed = 0; backgroundGreen = 0; backgroundBlue = 0;
    lowerRed = 0; lowerGreen = 0; lowerBlue = 50;
    midRed = 50; midGreen = 50; midBlue = 150;
    upperRed = 255; upperGreen = 255; upperBlue = 255;
    positionRed=255; positionGreen = 255; positionBlue = 255;
    useTransparency = true;
    useVertical = false;
    useMaximum = false;
    numberOfCenterBeams = 4;
    sonarEqnAdjustment = -100;
    colorIndex = 0;
    smoothZoom = true;
    averageFrames = false;
    starboardShore = true;
    displayHighFrequency = true;
    displayLowFrequency = true;
    rangeOffset = 0.0;
    sideScanCorrection = -100;
    useVoltage = false;
    maxVoltage = 0.1f;
    minVoltage = .003f;
    minRange = 0.0;
    maxRange = 1000.0;
    convolveFilter = false;
    medianFilter = false;
    lowpassFilter = false;
    minimumNumberPixels = 20;
    userDefinedColor = false;
    displayLengths = false;
    reverseAngle = false;
    useABTracker = true;
}

Setting::Setting(FILE *file){
    readSetting(file);
    //printSetting();
}

//---------------------------------------------------------------
//  readSetting()
//  Reads the lines containing setting values starting at the
//  current file location.
//---------------------------------------------------------------
void Setting::readSetting(FILE *file){
    float alpha1,beta,wto,wts,intVel,rad;

    fscanf(file,"Name:%25[^\n]\n",name);            //Read in strata name, max 25 characters, stop at new line.
    fscanf(file,"Color Index:%i\n",&colorIndex);
    fscanf(file,"Rotate Echogram:%i\n",&echoRotate);
    fscanf(file,"Flip Echogram:%i\n",&echoFlip);
    fscanf(file,"Remove Background:%i\n",&removeBackground);
    fscanf(file,"Color Using Angles:%i\n",&showAngles);
    fscanf(file,"Reverse Video:%i\n",&videoReverse);
    fscanf(file,"Flip Video:%i\n",&videoFlip);
    fscanf(file,"Remove Video Background:%i\n",&videoRemoveBackground);
    fscanf(file,"Video Lower Threshold:%i\n",&vidLowerThreshold);
    fscanf(file,"Video Upper Threshold:%i\n",&vidUpperThreshold);
    fscanf(file,"Echogram Lower Threshold:%i\n",&echoLowerThreshold);
    fscanf(file,"Echogram Upper Threshold:%i\n",&echoUpperThreshold);
    fscanf(file,"Alpha:%f\n",&alpha);
    fscanf(file,"TVG:%f\n",&tvg);
    fscanf(file,"Range Scaler:%f\n",&rScaler);
    fscanf(file,"Time Scaler:%f\n",&tScaler);
    fscanf(file,"Gamma:%f\n",&gamma);
    fscanf(file,"Contrast:%f\n",&contrast);
    fscanf(file,"Number of Pings to Average for Background Removal:%i\n",&numberToAverage);
    fscanf(file,"Cutoff Value for Background Removal:%f\n",&cutoff);
    fscanf(file,"Cutoff Value for Video Background Removal:%f\n",&videoCutoff);
    fscanf(file,"Minimum Mark Range:%f\n",&minRange);
    fscanf(file,"Maximum Mark Range:%f\n",&maxRange);
    fscanf(file,"Background Color Red:%i Green:%i Blue:%i\n",&angleBackgroundRed,&angleBackgroundGreen,&angleBackgroundBlue);
    fscanf(file,"Upstream Color Red:%i Green:%i Blue:%i\n",&upstreamRed,&upstreamGreen,&upstreamBlue);
    fscanf(file,"Downstream Color Red:%i Green:%i Blue:%i\n",&downstreamRed,&downstreamGreen,&downstreamBlue);
    fscanf(file,"Background Red:%i Green:%i Blue:%i\n",&backgroundRed,&backgroundGreen,&backgroundBlue);
    fscanf(file,"Lower Red:%i Green:%i Blue:%i\n",&lowerRed,&lowerGreen,&lowerBlue);
    fscanf(file,"Mid Red:%i Green:%i Blue:%i\n",&midRed,&midGreen,&midBlue);
    fscanf(file,"Upper Red:%i Green:%i Blue:%i\n",&upperRed,&upperGreen,&upperBlue);
    fscanf(file,"Position Red:%i Green:%i Blue:%i\n",&positionRed,&positionGreen,&positionBlue);
    fscanf(file,"Use Transparency for Angle Echogram:%i\n",&useTransparency);
    fscanf(file,"Use Vertical Angle:%i\n",&useVertical);
    fscanf(file,"Use Maximum Amplitude for Echogram:%i\n",&useMaximum);
    fscanf(file,"Number of Center Beams to Use:%i\n",&numberOfCenterBeams);
    fscanf(file,"Sonar Eqn Adjustment for DIDSON:%i\n",&sonarEqnAdjustment);
    fscanf(file,"Smooth Zoom Image:%i\n",&smoothZoom);
    fscanf(file,"Average Video Frames:%i\n",&averageFrames);
    fscanf(file,"Side Scan Correction:%i\n",&sideScanCorrection);
    fscanf(file,"Range Offset:%f\n",&rangeOffset);
    fscanf(file,"Starboard Toward Shore:%i\n",&starboardShore);
    fscanf(file,"Display High Frequency:%i\n",&displayHighFrequency);
    fscanf(file,"Display Low Frequency:%i\n",&displayLowFrequency);
    fscanf(file,"Use Voltage:%i\n",&useVoltage);
    fscanf(file,"Maximum Voltage:%f\n",&maxVoltage);
    fscanf(file,"Minimum Voltage:%f\n",&minVoltage);
    fscanf(file,"Use Convolve Filter:%i\n",&convolveFilter);
    fscanf(file,"Use Median Filter:%i\n",&medianFilter);
    fscanf(file,"Use Lowpass Filter:%i\n",&lowpassFilter);
    fscanf(file,"Minimum Number of Pixels Per Trace:%i\n",&minimumNumberPixels);
    fscanf(file,"Use ABTracker:%i\n",&useABTracker);
    fscanf(file,"The following are alpha beta tracker parameters\n");
    fscanf(file,"TrackX:%i AlphaX:%f BetaX:%f WeightOffsetX:%f WeightSlopeX:%f InitialVelocityX:%f\n",reinterpret_cast<int*>(&abparameters.trackX),&alpha1,&beta,&wto,&wts,&intVel);
    abparameters.alphaX=double(alpha1);abparameters.betaX=double(beta);abparameters.wtOffX=double(wto);abparameters.wtSlpX=double(wts);abparameters.initVX=double(intVel);
    fscanf(file,"TrackY:%i AlphaY:%f BetaY:%f WeightOffsetY:%f WeightSlopeY:%f InitialVelocityY:%f\n",reinterpret_cast<int*>(&abparameters.trackY),&alpha1,&beta,&wto,&wts,&intVel);
    abparameters.alphaY=double(alpha1);abparameters.betaY=double(beta);abparameters.wtOffY=double(wto);abparameters.wtSlpY=double(wts);abparameters.initVY=double(intVel);
    fscanf(file,"TrackZ:%i AlphaZ:%f BetaZ:%f WeightOffsetZ:%f WeightSlopeZ:%f InitialVelocityZ:%f\n",reinterpret_cast<int*>(&abparameters.trackZ),&alpha1,&beta,&wto,&wts,&intVel);
    abparameters.alphaZ=double(alpha1);abparameters.betaZ=double(beta);abparameters.wtOffZ=double(wto);abparameters.wtSlpZ=double(wts);abparameters.initVZ=double(intVel);
    fscanf(file,"Minimum Echoes Per Track:%i\n",&abparameters.minEchoes);
    fscanf(file,"Maximum Gap Between Pings:%i\n",&abparameters.maxPingGap);
    fscanf(file,"Search Radius:%f\n",&rad);
    abparameters.gate = double(rad);
    abparameters.filterSize = abparameters.trackX+abparameters.trackY+abparameters.trackZ;
    fscanf(file,"Use User Defined Colors:%i\n",&userDefinedColor);
    fscanf(file,"Display Lengths On Echogram:%i\n",&displayLengths);
    fscanf(file,"Reverse Color Angles:%i\n",&reverseAngle);
}

void Setting::writeSetting(FILE *file){
    fprintf(file,"Name:%s\n",name);
    fprintf(file,"ColorIndex:%i\n",colorIndex);
    fprintf(file,"Rotate Echogram:%i\n",echoRotate);
    fprintf(file,"Flip Echogram:%i\n",echoFlip);
    fprintf(file,"Remove Background:%i\n",removeBackground);
    fprintf(file,"Color Using Angles:%i\n",showAngles);
    fprintf(file,"Reverse Video:%i\n",videoReverse);
    fprintf(file,"Flip Video:%i\n",videoFlip);
    fprintf(file,"Remove Video Background:%i\n",videoRemoveBackground);
    fprintf(file,"Video Lower Threshold:%i\n",vidLowerThreshold);
    fprintf(file,"Video Upper Threshold:%i\n",vidUpperThreshold);
    fprintf(file,"Echogram Lower Threshold:%i\n",echoLowerThreshold);
    fprintf(file,"Echogram Upper Threshold:%i\n",echoUpperThreshold);
    fprintf(file,"Alpha:%f\n",double(alpha));
    fprintf(file,"TVG:%f\n",double(tvg));
    fprintf(file,"Range Scaler:%f\n",double(rScaler));
    fprintf(file,"Time Scaler:%f\n",double(tScaler));
    fprintf(file,"Gamma:%f\n",double(gamma));
    fprintf(file,"Contrast:%f\n",double(contrast));
    fprintf(file,"Number of Pings to Average for Background Removal:%i\n",numberToAverage);
    fprintf(file,"Cutoff Value for Background Removal:%f\n",double(cutoff));
    fprintf(file,"Cutoff Value for Video Background Removal:%f\n",double(videoCutoff));
    fprintf(file,"Minimum Mark Range:%f\n",double(minRange));
    fprintf(file,"Maximum Mark Range:%f\n",double(maxRange));
    fprintf(file,"Background Color Red:%i Green:%i Blue:%i\n",angleBackgroundRed,angleBackgroundGreen,angleBackgroundBlue);
    fprintf(file,"Upstream Color Red:%i Green:%i Blue:%i\n",upstreamRed,upstreamGreen,upstreamBlue);
    fprintf(file,"Downstream Color Red:%i Green:%i Blue:%i\n",downstreamRed,downstreamGreen,downstreamBlue);
    fprintf(file,"Background Red:%i Green:%i Blue:%i\n",backgroundRed,backgroundGreen,backgroundBlue);
    fprintf(file,"Lower Red:%i Green:%i Blue:%i\n",lowerRed,lowerGreen,lowerBlue);
    fprintf(file,"Mid Red:%i Green:%i Blue:%i\n",midRed,midGreen,midBlue);
    fprintf(file,"Upper Red:%i Green:%i Blue:%i\n",upperRed,upperGreen,upperBlue);
    fprintf(file,"Position Red:%i Green:%i Blue:%i\n",positionRed,positionGreen,positionBlue);
    fprintf(file,"Use Transparency for Angle Echogram:%i\n",useTransparency);
    fprintf(file,"Use Vertical Angle:%i\n",useVertical);
    fprintf(file,"Use Maximum Amplitude for Echogram:%i\n",useMaximum);
    fprintf(file,"Number of Center Beams to Use:%i\n",numberOfCenterBeams);
    fprintf(file,"Sonar Eqn Adjustment for DIDSON:%i\n",sonarEqnAdjustment);
    fprintf(file,"Smooth Zoom Image:%i\n",smoothZoom);
    fprintf(file,"Average Video Frames:%i\n",averageFrames);
    fprintf(file,"Side Scan Correction:%i\n",sideScanCorrection);
    fprintf(file,"Range Offset:%f\n",double(rangeOffset));
    fprintf(file,"Starboard Toward Shore:%i\n",starboardShore);
    fprintf(file,"Display High Frequency:%i\n",displayHighFrequency);
    fprintf(file,"Display Low Frequency:%i\n",displayLowFrequency);
    fprintf(file,"Use Voltage:%i\n",useVoltage);
    fprintf(file,"Maximum Voltage:%f\n",double(maxVoltage));
    fprintf(file,"Minimum Voltage:%f\n",double(minVoltage));
    fprintf(file,"Use Convolve Filter:%i\n",convolveFilter);
    fprintf(file,"Use Median Filter:%i\n",medianFilter);
    fprintf(file,"Use Lowpass Filter:%i\n",lowpassFilter);
    fprintf(file,"Minimum Number of Pixels Per Trace:%i\n",minimumNumberPixels);
    fprintf(file,"Use ABTracker:%i\n",useABTracker);
    fprintf(file,"The following are alpha beta tracker parameters\n");
    fprintf(file,"TrackX:%i AlphaX:%f BetaX:%f WeightOffsetX:%f WeightSlopeX:%f InitialVelocityX:%f\n",abparameters.trackX,
            abparameters.alphaX,abparameters.betaX,abparameters.wtOffX,abparameters.wtSlpX,abparameters.initVX);
    fprintf(file,"TrackY:%i AlphaY:%f BetaY:%f WeightOffsetY:%f WeightSlopeY:%f InitialVelocityY:%f\n",abparameters.trackY,
            abparameters.alphaY,abparameters.betaY,abparameters.wtOffY,abparameters.wtSlpY,abparameters.initVY);
    fprintf(file,"TrackZ:%i AlphaZ:%f BetaZ:%f WeightOffsetZ:%f WeightSlopeZ:%f InitialVelocityZ:%f\n",abparameters.trackZ,
            abparameters.alphaZ,abparameters.betaZ,abparameters.wtOffZ,abparameters.wtSlpZ,abparameters.initVZ);
    fprintf(file,"Minimum Echoes Per Track:%i\n",abparameters.minEchoes);
    fprintf(file,"Maximum Gap Between Pings:%i\n",abparameters.maxPingGap);
    fprintf(file,"Search Radius:%f\n",abparameters.gate);
    fprintf(file,"Use User Defined Colors:%i\n",userDefinedColor);
    fprintf(file,"Display Lengths On Echogram:%i\n",displayLengths);
    fprintf(file,"Reverse Color Angles:%i\n",reverseAngle);
}

void Setting::printSetting(){
    printf("Name:%s\n",name);
    printf("Color Index:%i\n",colorIndex);
    printf("Rotate Echogram:%i\n",echoRotate);
    printf("Flip Echogram:%i\n",echoFlip);
    printf("Remove Background:%i\n",removeBackground);
    printf("Color Using Angles:%i\n",showAngles);
    printf("Reverse Video:%i\n",videoReverse);
    printf("Flip Video:%i\n",videoFlip);
    printf("Remove Video Background:%i\n",videoRemoveBackground);
    printf("Video Lower Threshold:%i\n",vidLowerThreshold);
    printf("Video Upper Threshold:%i\n",vidUpperThreshold);
    printf("Echogram Lower Threshold:%i\n",echoLowerThreshold);
    printf("Echogram Upper Threshold:%i\n",echoUpperThreshold);
    printf("Alpha:%f\n",double(alpha));
    printf("TVG:%f\n",double(tvg));
    printf("Range Scaler:%f\n",double(rScaler));
    printf("Time Scaler:%f\n",double(tScaler));
    printf("Gamma:%f\n",double(gamma));
    printf("Contrast:%f\n",double(contrast));
    printf("Number of Pings to Average for Background Removal:%i\n",numberToAverage);
    printf("Cutoff Value for Background Removal:%f\n",double(cutoff));
    printf("Cutoff Value for Video Background Removal:%f\n",double(videoCutoff));
    printf("Background Color Red:%i Green:%i Blue:%i\n",angleBackgroundRed,angleBackgroundGreen,angleBackgroundBlue);
    printf("Upstream Color Red:%i Green:%i Blue:%i\n",upstreamRed,upstreamGreen,upstreamBlue);
    printf("Downstream Color Red:%i Green:%i Blue:%i\n",downstreamRed,downstreamGreen,downstreamBlue);
    printf("Background Red:%i Green:%i Blue:%i\n",backgroundRed,backgroundGreen,backgroundBlue);
    printf("Lower Red:%i Green:%i Blue:%i\n",lowerRed,lowerGreen,lowerBlue);
    printf("Mid Red:%i Green:%i Blue:%i\n",midRed,midGreen,midBlue);
    printf("Upper Red:%i Green:%i Blue:%i\n",upperRed,upperGreen,upperBlue);
    printf("Position Red:%i Green:%i Blue:%i\n",positionRed,positionGreen,positionBlue);
    printf("Use Transparency for Angle Echogram:%i\n",useTransparency);
    printf("Use Vertical Angle:%i\n",useVertical);
    printf("Use Maximum Amplitude for Echogram:%i\n",useMaximum);
    printf("Number of Center Beams to Use:%i\n",numberOfCenterBeams);
    printf("Sonar Eqn Adjustment for DIDSON:%i\n",sonarEqnAdjustment);
    printf("Smooth Zoom Image:%i\n",smoothZoom);
    printf("Average Video Frames:%i\n",averageFrames);
    printf("Side Scan Correction:%i\n",sideScanCorrection);
    printf("Range Offset:%f\n",double(rangeOffset));
    printf("Starboard Toward Shore:%i\n",starboardShore);
    printf("Display High Frequency:%i\n",displayHighFrequency);
    printf("Display Low Frequency:%i\n",displayLowFrequency);
    printf("Use Voltage:%i\n",useVoltage);
    printf("Maximum Voltage:%f\n",double(maxVoltage));
    printf("Minimum Voltage:%f\n",double(minVoltage));
    printf("Use Convolve Filter:%i\n",convolveFilter);
    printf("Use Median Filter:%i\n",medianFilter);
    printf("Use Lowpass Filter:%i\n",lowpassFilter);
    printf("Minimum Number of Pixels Per Trace:%i\n",minimumNumberPixels);
    printf("Use ABTracker:%i\n",useABTracker);
    printf("The following are alpha beta tracker parameters\n");
    printf("TrackX:%i AlphaX:%f BetaX:%f WeightOffsetX:%f WeightSlopeX:%f InitialVelocityX:%f\n",abparameters.trackX,
            abparameters.alphaX,abparameters.betaX,abparameters.wtOffX,abparameters.wtSlpX,abparameters.initVX);
    printf("TrackY:%i AlphaY:%f BetaY:%f WeightOffsetY:%f WeightSlopeY:%f InitialVelocityY:%f\n",abparameters.trackY,
            abparameters.alphaY,abparameters.betaY,abparameters.wtOffY,abparameters.wtSlpY,abparameters.initVY);
    printf("TrackZ:%i AlphaZ:%f BetaZ:%f WeightOffsetZ:%f WeightSlopeZ:%f InitialVelocityZ:%f\n",abparameters.trackZ,
            abparameters.alphaZ,abparameters.betaZ,abparameters.wtOffZ,abparameters.wtSlpZ,abparameters.initVZ);
    printf("Minimum Echoes Per Track:%i\n",abparameters.minEchoes);
    printf("Maximum Gap Between Pings:%i\n",abparameters.maxPingGap);
    printf("Search Radius:%f\n",abparameters.gate);
    printf("Use User Defined Colors:%i\n",userDefinedColor);
    printf("Display Lengths On Echogram:%i\n",displayLengths);
    printf("Reverse Color Angles:%i\n",reverseAngle);
}

void Setting::duplicateSetting(Setting *newSetting){
    strcpy(name,newSetting->name);
    echoRotate = newSetting->echoRotate;
    echoFlip = newSetting->echoFlip;
    removeBackground = newSetting->removeBackground;
    showAngles = newSetting->showAngles;
    videoReverse = newSetting->videoReverse;
    videoFlip = newSetting->videoFlip;
    videoRemoveBackground = newSetting->videoRemoveBackground;
    vidLowerThreshold = newSetting->vidLowerThreshold;
    vidUpperThreshold = newSetting->vidUpperThreshold;
    echoLowerThreshold = newSetting->echoLowerThreshold;
    echoUpperThreshold = newSetting->echoUpperThreshold;
    alpha = newSetting->alpha;
    tvg = newSetting->tvg;
    rScaler = newSetting->rScaler;
    tScaler = newSetting->tScaler;
    gamma = newSetting->gamma;
    contrast = newSetting->contrast;
    numberToAverage = newSetting->numberToAverage;
    cutoff = newSetting->cutoff;
    videoCutoff = newSetting->videoCutoff;
    angleBackgroundRed = newSetting->angleBackgroundRed;angleBackgroundGreen = newSetting->angleBackgroundGreen; angleBackgroundBlue = newSetting->angleBackgroundBlue;
    upstreamRed = newSetting->upstreamRed; upstreamGreen = newSetting->upstreamGreen; upstreamBlue = newSetting->upstreamBlue;
    downstreamRed = newSetting->downstreamRed; downstreamGreen = newSetting->downstreamGreen; downstreamBlue = newSetting->downstreamBlue;
    backgroundRed = newSetting->backgroundRed; backgroundGreen = newSetting->backgroundGreen; backgroundBlue = newSetting->backgroundBlue;
    lowerRed = newSetting->lowerRed; lowerGreen = newSetting->lowerGreen; lowerBlue = newSetting->lowerBlue;
    midRed = newSetting->midRed; midGreen = newSetting->midGreen; midBlue = newSetting->midBlue;
    upperRed = newSetting->upperRed; upperGreen = newSetting->upperGreen; upperBlue = newSetting->upperBlue;
    positionRed=newSetting->positionRed; positionGreen = newSetting->positionGreen; positionBlue = newSetting->positionBlue;
    useTransparency = newSetting->useTransparency;
    useVertical = newSetting->useVertical;
    useMaximum = newSetting->useMaximum;
    numberOfCenterBeams = newSetting->numberOfCenterBeams;
    sonarEqnAdjustment = newSetting->sonarEqnAdjustment;
    colorIndex = newSetting->colorIndex;
    smoothZoom = newSetting->smoothZoom;
    averageFrames = newSetting->averageFrames;
    starboardShore = newSetting->starboardShore;
    displayHighFrequency = newSetting->displayHighFrequency;
    displayLowFrequency = newSetting->displayLowFrequency;
    rangeOffset = newSetting->rangeOffset;
    sideScanCorrection = newSetting->sideScanCorrection;
    useVoltage = newSetting->useVoltage;
    maxVoltage = newSetting->maxVoltage;
    minVoltage = newSetting->minVoltage;
    convolveFilter = newSetting->convolveFilter;
    medianFilter = newSetting->medianFilter;
    lowpassFilter = newSetting->lowpassFilter;
    minimumNumberPixels = newSetting->minimumNumberPixels;
    userDefinedColor = newSetting->userDefinedColor;
    displayLengths = newSetting->displayLengths;
    minRange = newSetting->minRange;
    maxRange = newSetting->maxRange;
    reverseAngle = newSetting->reverseAngle;
}
