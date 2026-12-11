//------------------------------------------------------------
//  abtracker.h
//  Alpha-Beta tracker code adapted from Pascal code provided by
//  Peter Withler of Pacific Eumetrics Ltd.
//------------------------------------------------------------

#ifndef ABTRACKER_H
#define ABTRACKER_H

#include "tracedetector.h"
#include "abfilter.h"
#include "echo.h"
#include "associator.h"
#include <QDebug>

class ABTracker : public TraceDetector
{
protected:
    float pingRate,samplesPerMeter,timeOut;
    ABParameters parameters;
    std::vector<ABFilter*> activeList;
    Associator assoc;

    void calculatePositionsAndTimes();
    void forceTermination();
    void join(int trackNumber,Echo *echo);
    void newTrack(Echo *echo);
    void removeSmallTracks();
    void retireExpiredTracks(double currentTime);
    double squaredPredictionError(int trackNumber,Echo *echo);
    void track();
    void updateTracks(int pingNumber);

public:
    //ABTracker();
    ABTracker(float rate,float smpRate,ABParameters params);
    void detectTraces(unsigned char* image,float * angles,int columns,int rows,float threshold,int minimumSize) override;
};

#endif // ABTRACKER_H
