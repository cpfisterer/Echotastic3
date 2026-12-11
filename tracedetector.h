#ifndef TRACEDETECTOR_H
#define TRACEDETECTOR_H

#include "echo.h"
#include "trace.h"
#include <QDebug>
#include <QProgressDialog>
#include <QApplication>
#include <vector>

class TraceDetector
{
protected:
    std::vector<Trace*> traces;
    std::vector<std::vector<Echo*>* > echoes;
    QProgressDialog *progress;

protected:
    void attachTrace(Echo* echo1,Echo* echo2);
    float calculateAngle(std::vector<float> angles);
    void combineEchoes();
    void detectEchoes(unsigned char* image,float *angles,int columns,int rows,float threshold);
    bool echoesTouch(Echo* echo1,Echo* echo2);
    std::vector<Trace*> getTraces(){return traces;}
    std::vector<std::vector<Echo*>* > getEchoes(){return echoes;}
    void intializeProgressDialog();
    void mergeTraces(Echo* echo1,Echo* echo2);
    void removeSmallTraces(int minimumSize);
    void startNewTrace(Echo* echo);
    void startNewTrace(Echo* echo1,Echo* echo2);


public:
    TraceDetector();
    virtual ~TraceDetector();
    virtual void detectTraces(unsigned char* image,float * angles,int columns,int rows,float threshold,int minimumSize);
    Echo* getEcho(int pingNumber,int echoNumber);
    Echo* getEcho(int number);
    int getNumberEchoes();
    int getNumberEchoes(int ping);
    int getNumberTraces();    
    Trace* getTrace(int traceNumber);
};

#endif // TRACEDETECTOR_H
