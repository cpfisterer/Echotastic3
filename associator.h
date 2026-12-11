//------------------------------------------------------------
//  associator.h
//  Alpha-Beta tracker code adapted from Pascal code provided by
//  Peter Withler of Pacific Eumetrics Ltd.
//------------------------------------------------------------

#ifndef ASSOCIATOR_H
#define ASSOCIATOR_H

#include "echo.h"
#include <vector>
#include <QDebug>


class Associator
{
    FCoordinate coord;
    //std::vector< std::vector<double> > margin;
    //std::vector< std::vector<bool> > assoc;
    double **margin;
    bool **assoc;
    int echoCount,trackCount, etSum;

    void auction();
    void initAssociation();
    void initMargin();

public:
    Associator();
    void clear();
    void execute();
    void init(int tCount, int eCount);
    void loadDistance(int track, int echo, double distance);
    int match(int echoIndex);
};

#endif // ASSOCIATOR_H
