#ifndef ECHO_H
#define ECHO_H

#include <math.h>

class Coordinate{
public:
    int x,y,z;
    Coordinate(){}
    Coordinate(int v1, int v2){x=v1;y=v2;}
    Coordinate(int v1, int v2, int v3){x=v1;y=v2;z=v3;}
    void setCoordinates(int v1, int v2){x=v1;y=v2;}
    void setCoordinates(int v1, int v2, int v3){x=v1;y=v2;z=v3;}
};

class FCoordinate{
public:
    float x,y,z;
    FCoordinate(){}
    FCoordinate(float v1, float v2){x=v1;y=v2;}
    FCoordinate(float v1, float v2, float v3){x=v1;y=v2;z=v3;}
    void setCoordinates(float v1, float v2){x=v1;y=v2;}
    void setCoordinates(float v1, float v2, float v3){x=v1;y=v2;z=v3;}
};

class Echo
{
private:
    int min,max,traceID,rowNumber,amplitude;    //Note that amplitude is the amplitude of the processed image, not volt or TS
    float length,width,area,aspect;             //DIDSON specific values
    int fish;
    float xAngle,yAngle;
    float time;
    FCoordinate position;    //  Coordinates of the center of the echo
    bool attached;

public:
    Echo();
    Echo(int start, int end, int row);
    Echo(int start, int end, int row, float xAng, float yAng);
    Echo(int start, int end, int row, float xAang, float yAng, int amp);

    void calculatePosition(float samplesPerMeter);
    float getXAngle(){return xAngle;}
    float getYAngle(){return yAngle;}
    bool getAttached(){return attached;}
    int getTraceID(){return traceID;}
    int getMin(){return min;}
    int getMax(){return max;}
    int getPulseWidth(){return max-min;}        //Returns the pulse width in number of samples
    int getRowNumber(){return rowNumber;}
    FCoordinate getPosition(){return position;}
    float getTime(){return time;}

    void setXAngle(float value){xAngle = value;}
    void setYAngle(float value){yAngle = value;}
    void setAttached(bool value){attached = value;}
    void setTraceID(int value){traceID = value;}
    void setMin(int value){min = value;}
    void setMax(int value){max = value;}
    void setRowNumber(int value){rowNumber = value;}
    void setPosition(FCoordinate value){position = value;}
    void setTime(float value){time = value;}
};

#endif // ECHO_H
