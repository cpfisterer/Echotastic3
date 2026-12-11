#include "abtracker.h"

/*ABTracker::ABTracker()
{
    timeOut = 0;
    pingRate = 0;
    samplesPerMeter = 0;
}*/

ABTracker::ABTracker(float rate,float smpRate,ABParameters params){
    pingRate = rate;
    samplesPerMeter = smpRate;
    parameters = params;
    timeOut = float((params.maxPingGap+0.1)/double(pingRate));
    TraceDetector();
}

//---------------------------------------------------------------
//  calculatePositionsAndTimes()
//  Loops through each echo and sets the x,y,z position in meters
//  and the elapsed time in seconds.
//---------------------------------------------------------------
void ABTracker::calculatePositionsAndTimes(){
    int i,j;

    progress->setLabelText("Computing Positions And Times");
    progress->setMaximum(int(echoes.size()));
    for(i = 1; i < int(echoes.size()); i++){         //Loop through each ping
        progress->setValue(i);
        std::vector<Echo*>* currentRow = echoes.at(ulong(i));
        for(j = 0;j < int(currentRow->size());j++){ //loop through each echo
            Echo *echo = currentRow->at(ulong(j));
            echo->calculatePosition(samplesPerMeter);
            echo->setTime(float(i)/pingRate);
        }
    }
}

//---------------------------------------------------------------
//  detectTraces()
//  Call detectEchoes to create two dimentional vector of echoes,
//  then combines echoes, and finally filters out small traces.
//---------------------------------------------------------------
void ABTracker::detectTraces(unsigned char* image,float * angles,int columns,int rows,float threshold,__attribute__((unused)) int minimumSize){
    progress->show();
    detectEchoes(image,angles,columns,rows,threshold);
    calculatePositionsAndTimes();
    track();
    progress->reset();
}

//---------------------------------------------------------------
//  forceTermination()
//
//---------------------------------------------------------------
void ABTracker::forceTermination(){
    unsigned int i = 0;

    while(i < activeList.size()){
        ABFilter *track = activeList.at(i);
        traces.push_back(track);
        activeList.erase(activeList.begin()+i);
    }
    activeList.clear();
}

//---------------------------------------------------------------
//  join()
//
//---------------------------------------------------------------
void ABTracker::join(int trackNumber, Echo *echo){
    ABFilter *track = reinterpret_cast<ABFilter*>(activeList.at(ulong(trackNumber)));
    track->update(echo);
}

//---------------------------------------------------------------
//  newTrack()
//  Creates a new instance of ABFilter and adds it to the traces
//  vector.
//---------------------------------------------------------------
void ABTracker::newTrack(Echo *echo){
    ABFilter *newTrack = new ABFilter();

    newTrack->initalizeFilter(echo,double(echo->getTime()),&parameters,echo->getPosition());
    activeList.push_back(newTrack);
}

//---------------------------------------------------------------
//  removeSmallTracks()
//  Deletes tracks that don't exceed the minimum number of echos
//  from the traces vector.
//---------------------------------------------------------------
void ABTracker::removeSmallTracks(){
    progress->setLabelText(QString("Removing Small Tracks"));
    progress->setMaximum(int(traces.size()));
    for(int i = int(traces.size())-1; i>=0; i--){
        progress->setValue(int(traces.size())-i);
        ABFilter *track = reinterpret_cast<ABFilter*>(traces.at(ulong(i)));
        if(track->getTrackLength() < parameters.minEchoes){
            delete track;
            traces.erase(traces.begin()+i);
        }
    }
    qDebug() << "Number of tracks at end =" << traces.size();
}

//---------------------------------------------------------------
//  retireExpiredTracks()
//  Checks whether the last time each track was updated exceeds
//  the timeout.  If it does, add it to the traces vector and remove
//  it from the active vector.
//---------------------------------------------------------------
void ABTracker::retireExpiredTracks(double currentTime){
    unsigned int i = 0;

    while(i < activeList.size()){
        ABFilter *track = activeList.at(i);
        if(track->expired(currentTime,double(timeOut))){
            traces.push_back(track);
            activeList.erase(activeList.begin()+i);
        }
        else i++;
    }
}

//---------------------------------------------------------------
//  squaredPredictionError()
//
//---------------------------------------------------------------
double ABTracker::squaredPredictionError(int trackNumber, Echo *echo){
    double delta,deltaT;
    double predicted,observed;
    double sd,sumsq=0;
    ABFilter *track = activeList.at(ulong(trackNumber));

    deltaT = double(echo->getTime())-track->getLastUpdate();
    if(parameters.trackX){
        predicted = track->predict(0,deltaT);
        observed = double(echo->getPosition().x);
        sd = parameters.wtOffX+parameters.wtSlpX*double(echo->getPosition().x);
        if(abs(sd) < 1E-4) sd = 1E-4;
        delta = (predicted-observed)/sd;
        sumsq = sumsq+delta*delta;
    }
    if(parameters.trackY){
        predicted = track->predict(1,deltaT);
        observed = double(echo->getPosition().y);
        sd = parameters.wtOffY+parameters.wtSlpY*double(echo->getPosition().y);
        if(abs(sd) < 1E-4) sd = 1E-4;
        delta = (predicted-observed)/sd;
        sumsq = sumsq+delta*delta;
    }
    if(parameters.trackZ){
        predicted = track->predict(2,deltaT);
        observed = double(echo->getPosition().z);
        sd = parameters.wtOffZ+parameters.wtSlpZ*double(echo->getPosition().z);
        if(abs(sd) < 1E-4) sd = 1E-4;
        delta = (predicted-observed)/sd;
        sumsq = sumsq+delta*delta;
    }
    return sumsq;
}

//---------------------------------------------------------------
//  track()
//---------------------------------------------------------------
void ABTracker::track(){
    progress->setLabelText("Tracking");
    progress->setMaximum(int(echoes.size()));
    for(unsigned int i=0; i<echoes.size();i++){      //loop through each ping
        progress->setValue(int(i));
        updateTracks(int(i));
    }
    forceTermination();
    removeSmallTracks();
}

//---------------------------------------------------------------
//updateTracks()
//
//---------------------------------------------------------------
void ABTracker::updateTracks(int pingNumber){
    std::vector<Echo*> *ping = echoes.at(ulong(pingNumber));
    Echo* echo;
    double currentTime;
    int track;

    if(ping->size()<1) return;
    echo = ping->at(0);
    currentTime = double(echo->getTime());
    retireExpiredTracks(currentTime);

    assoc.clear();
    assoc.init(int(activeList.size()),int(ping->size()));
    for(unsigned int i = 0; i < activeList.size(); i++){
        for(unsigned int j = 0; j < ping->size(); j++){
            assoc.loadDistance(int(i),int(j),parameters.gate-this->squaredPredictionError(int(i),ping->at(j)));
        }
    }
    assoc.execute();
    for(unsigned int i = 0; i < ping->size(); i++){
        track = assoc.match(int(i));
        if (track >= 0) join(track,ping->at(i));
        else newTrack(ping->at(i));
    }
}
