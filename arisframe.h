#ifndef ARISFRAME_H
#define ARISFRAME_H

#include <QDateTime>
#include <QDebug>
#include "sonardata.h"
#include "didsonframe.h"

class ArisFrame: public DIDSONFrame{

    int previousNumberOfSamples,previousNumberOfBeams,pingMode,frequencyHiLo,pulseWidth,cyclePeriod;
    int samplePeriod,sampleStartDelay,largeLens,systemType,appVersion,reorderedSamples,salinity;
    float sampleRate,c,pressure;

public:
    //ArisFrame();
    ArisFrame(FILE *newFile,int numBeams,int res, int ver);
    void readFrame() override;
    void readFrameNoTVG() override;
    void goToFrame(int frameNumber) override;
    float getSpeedOfSound();
    bool getLargeLens();

protected:
    void readFrameHeader() override;
};

#endif // ARISFRAME_H
