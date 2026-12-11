#ifndef TRACE_H
#define TRACE_H

#include"echo.h"
#include<QDebug>
#include<vector>


class Trace
{
protected:
    std::vector<Echo*> echoes;
    Coordinate min,max;
    int numberOfPixels;

public:
    Trace();
    void addEcho(Echo* newEcho);
    void disassociateEchoes();
    int getNumberOfEchos(){return int(echoes.size());}
    int getNumberOfPixels(){return numberOfPixels;}
    Echo* echoAtIndex(int index){return echoes.at(ulong(index));}
    Coordinate getCenter();
    void clear();
    float getDirection();
};

#endif // TRACE_H
