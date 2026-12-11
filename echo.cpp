#include "echo.h"

Echo::Echo(){
    attached = false;
    traceID=0;
    min = 0;
    max = 0;
    rowNumber = 0;
    xAngle = 0;
    yAngle = 0;
    amplitude = 0;
    length = 0;
    width = 0;
    area = 0;
    aspect = 0;
    position.setCoordinates(0.0,0.0,0.0);
    fish = 0;
    time = 0.0;
}

Echo::Echo(int start, int end, int row){
    attached=false;
    traceID=0;
    min=start;
    max=end;
    rowNumber=row;
    xAngle = 0;
    yAngle = 0;
    amplitude = 0;
    length = 0;
    width = 0;
    area = 0;
    aspect = 0;
    position.setCoordinates(0.0,0.0,0.0);
    fish = 0;
    time = 0.0;
}

Echo::Echo(int start, int end, int row, float xAng, float yAng){
    attached=false;
    traceID=0;
    min=start;
    max=end;
    rowNumber=row;
    xAngle = xAng;
    yAngle = yAng;
    amplitude = 0;
    length = 0;
    width = 0;
    area = 0;
    aspect = 0;
    position.setCoordinates(0.0,0.0,0.0);
    fish = 0;
    time = 0.0;
}

Echo::Echo(int start, int end, int row, float xAng, float yAng, int amp){
    attached=false;
    traceID=0;
    min=start;
    max=end;
    rowNumber=row;
    xAngle = xAng;
    yAngle = yAng;
    amplitude = amp;
    length = 0;
    width = 0;
    area = 0;
    aspect = 0;
    position.setCoordinates(0.0,0.0,0.0);
    fish = 0;
    time = 0.0;
}

void Echo::calculatePosition(float samplesPerMeter){
    float x,y,z;
    float degToRad = float(3.1415926/180);

    z = float(min+(max-min)/2)/samplesPerMeter;
    x = z*sin(xAngle*degToRad);
    y = z*sin(yAngle*degToRad);
    position.setCoordinates(x,y,z);
}
