#include "trace.h"

Trace::Trace(){
    min.y = 0;
    min.x = 0;
    max.y = 0;
    max.x = 0;
    numberOfPixels = 0;
}

//---------------------------------------------------------------
//  addEcho()
//  Appends new echo to end of echo vector and updates the minimum
//  and maximum coordinate values and the number of pixels.
//---------------------------------------------------------------
void Trace::addEcho(Echo* newEcho){
    echoes.push_back(newEcho);
    if(echoes.size() == 1){
        min.y = newEcho->getRowNumber();
        min.x = newEcho->getMin();
    }
    else{
        if(min.y > newEcho->getRowNumber()){min.y = newEcho->getRowNumber();}
        if(min.x > newEcho->getMin()){min.x = newEcho->getMin();}
    }
    if(max.y < newEcho->getRowNumber()){max.y = newEcho->getRowNumber();}
    if(max.x < newEcho->getMax()){max.x = newEcho->getMax();}
    numberOfPixels = numberOfPixels + (newEcho->getMax() - newEcho->getMin());
}

//---------------------------------------------------------------
//  clear()
//  Deallocates and removes all echoes from vector and reinitalzes
//  variables.
//---------------------------------------------------------------
void Trace::clear(){
    int i;

    //  First deallocate the echoes
    for(i = 0; i < int(echoes.size()); i++){
        delete echoes.at(ulong(i));
    }
    echoes.clear();   // Then clear them from the vector
    min.setCoordinates(0,0);
    max.setCoordinates(0,0);
    numberOfPixels = 0;
}

//---------------------------------------------------------------
//  disassociateEchoes()
//  Removes echoes from the list but doesn't deallocate the individual
//  echoes in case they have been merged with a different trace.
//---------------------------------------------------------------
void Trace::disassociateEchoes(){
    echoes.clear();
    numberOfPixels = 0;
    min.setCoordinates(0,0);
    max.setCoordinates(0,0);
}

//---------------------------------------------------------------
//  getCenter()
//  Returns the center of the trace calculated by the halfway point
//  of the center echo.
//---------------------------------------------------------------
Coordinate Trace::getCenter(){
    Coordinate center;
    Echo *echo = echoes.at(echoes.size()/2);

    center.y = echo->getRowNumber();
    center.x = echo->getMin()+(echo->getMax()-echo->getMin())/2;

    return center;
}

//---------------------------------------------------------------
//  getDirection()
//  Computes the slope of the regression line of angle vs. ping number
//  and returns the slope as degrees per ping.  The sign gives direction.
//---------------------------------------------------------------
float Trace::getDirection(){
    float slope=0;
    float sxy=0,sx=0,sy=0,sx2=0;
    int n = int(echoes.size());

    for (int i=0;i<n;i++){
        Echo *echo = echoes.at(ulong(i));
        float x=float(echo->getRowNumber());
        float y=echo->getXAngle();
        sx=sx+x;
        sy=sy+y;
        sxy=sxy+x*y;
        sx2=sx2+x*x;
    }
    slope = (float(n)*sxy-sx*sy)/(float(n)*sx2-sx*sx);

    return slope;
}
