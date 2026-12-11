#include "abfilter.h"

ABFilter::ABFilter()
{
}

//----------------------------------------------------------
//  expired()
//  Returns boolean value on whether the time since the last
//  update exceeds the time limit or maximum number of missed
//  pings.
//----------------------------------------------------------
bool ABFilter::expired(double time, double timeLimit){
    return (time-lastUpdate) > timeLimit;
}

//----------------------------------------------------------
//  initalizeFilter()
//  Sets the filter paramters and intializes velocities,
//  clears and intializes the history and initializes time
//  of last update.
//----------------------------------------------------------
void ABFilter::initalizeFilter(Echo *firstEcho, double time, ABParameters *value,FCoordinate position){
    parameters = value;
    predicted = position;
    velocity[0] = parameters->initVX;
    velocity[1] = parameters->initVY;
    velocity[2] = parameters->initVZ;
    echoes.clear();
    echoes.push_back(firstEcho);
    lastUpdate = time;
}

//----------------------------------------------------------
//  predict()
//
//----------------------------------------------------------
double ABFilter::predict(int index,double deltaT){
    switch(index){
    case 0: return double(predicted.x)+deltaT*velocity[0];
    case 1: return double(predicted.y)+deltaT*velocity[1];
    case 2: return double(predicted.z)+deltaT*velocity[2];
    default: return double(predicted.x)+deltaT*velocity[0];
    }
    //return predicted.x+deltaT*velocity[0];
}

//----------------------------------------------------------
//  update()
//----------------------------------------------------------
void ABFilter::update(Echo *newEcho){
    updateFilter(double(newEcho->getTime())-lastUpdate,newEcho);
    this->addEcho(newEcho);
    lastUpdate = double(newEcho->getTime());
}

//----------------------------------------------------------
//  updateFilter()
//  updates the predicted position of next echo and the velocity.
//----------------------------------------------------------
void ABFilter::updateFilter(double deltaT,Echo *echo){
    FCoordinate obs = echo->getPosition();
    double prd;

    if(parameters->trackX){
        prd = predict(0,deltaT);
        predicted.x = float(prd)+float(parameters->alphaX)*float(float(obs.x)-float(prd));
        velocity[0] = velocity[0] + (parameters->betaX/deltaT)*(double(obs.x)-prd);
    }
    if(parameters->trackY){
        prd = predict(1,deltaT);
        predicted.y = float(prd)+float(parameters->alphaY)*(float(obs.y)-float(prd));
        velocity[1] = velocity[1] + (parameters->betaY/deltaT)*(double(obs.y)-prd);
    }
    if(parameters->trackZ){
        prd = predict(2,deltaT);
        predicted.z = float(prd)+float(parameters->alphaZ)*(float(obs.z)-float(prd));
        velocity[2] = velocity[2] + (parameters->betaZ/deltaT)*(double(obs.z)-prd);
    }
}
