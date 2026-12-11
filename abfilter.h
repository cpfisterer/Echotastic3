//------------------------------------------------------------
//  abfilter.h
//  Alpha-Beta tracker adapted from pascal code provided by
//  Peter Withler of Pacific Eumetrics Ltd.
//------------------------------------------------------------

#ifndef ABFILTER_H
#define ABFILTER_H

#include "trace.h"
#include "echo.h"
#include <vector>
#include <QDebug>

struct Observation{
    int ping;
    int echo;
};

struct ABParameters{
    double alphaX,alphaY,alphaZ;
    double betaX,betaY,betaZ;
    double wtOffX,wtOffY,wtOffZ;
    double wtSlpX,wtSlpY,wtSlpZ;
    double initVX,initVY,initVZ;
    double gate;
    int minEchoes,maxPingGap;
    bool trackX,trackY,trackZ;
    int filterSize;
    ABParameters(){                 //Set default values
        alphaX=alphaY=alphaZ=.5;
        betaX=betaY=betaZ=.17;
        wtOffX=wtOffY=wtOffZ=1.0;
        wtSlpX=wtSlpY=wtSlpZ=0;
        initVX=initVY=initVZ=0;
        gate=.5;
        minEchoes=20;
        maxPingGap=5;
        trackZ=true;
        trackX=trackY=false;
        filterSize = trackX+trackY+trackZ;
    }
};

class ABFilter: public Trace
{
    ABParameters *parameters;
    FCoordinate predicted;
    double velocity[3];
    double lastUpdate;      //Time of last update

    void updateFilter(double deltaT,Echo *echo);

public:
    ABFilter();
    bool expired(double time, double timeLimit);
    int getFilterSize(){return parameters->filterSize;}
    double getLastUpdate(){return lastUpdate;}
    int getTrackLength(){return this->getNumberOfEchos();}
    void initalizeFilter(Echo *firstEcho, double time, ABParameters *value,FCoordinate position);
    double predict(int index,double deltaT);
    void update(Echo *newEcho);
};

#endif // ABFILTER_H
