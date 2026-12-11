#include "associator.h"

Associator::Associator()
{
    init(5,5);
}

void Associator::auction(){
    int e,t,bestTrack,count,echoFlag;
    double bestMargin,secondBestMargin, epsilon;
    bool conflict;
    double price[etSum];

    epsilon = 0.0005;
    echoFlag = 0;
    for(t = 0; t < etSum; t++) price[t] = 0.0;
    conflict = true;
    while(conflict){
        for(e = 0; e < echoCount; e++){
            count = 0;
            for(t = 0; t < etSum; t++) if(assoc[e][t]) count++;
            conflict = (count != 1);
            if(conflict){
                echoFlag = e;
                break;
            }
        }
        if(conflict){
            bestMargin = -1E300;
            secondBestMargin = -1E300;
            bestTrack = 0;
            e = echoFlag;
            for(t = 0; t < etSum; t++){
                if((margin[e][t] - price[t]) > bestMargin){
                    secondBestMargin = bestMargin;
                    bestMargin = margin[e][t] - price[t];
                    bestTrack = t;
                }
                else if((margin[e][t] - price[t]) > secondBestMargin){
                    secondBestMargin = margin[e][t]-price[t];
                }
            }
            for(e = 0; e < echoCount; e++){
                assoc[e][bestTrack] = false;
            }
            assoc[echoFlag][bestTrack] = true;
            price[bestTrack] = price[bestTrack] + (bestMargin-secondBestMargin) + epsilon;
        }
    }
}

void Associator::clear(){

    for(int i = 0; i < echoCount; i++){
        delete [] margin[i];
        delete [] assoc[i];
    }
    delete [] margin;
    delete [] assoc;
}

void Associator::execute(){
    auction();
}

void Associator::init(int tCount, int eCount){
    trackCount = tCount;
    echoCount = eCount;
    etSum = echoCount+trackCount;
    initMargin();
    initAssociation();
}

void Associator::initAssociation(){
    int e,t;

    assoc = new bool*[echoCount];
    for (int i = 0; i < echoCount; i++) assoc[i] = new bool[etSum];
    for(t = 0; t < etSum; t++){
        for(e = 0; e < echoCount; e++){
            assoc[e][t] = false;
        }
    }
}

void Associator::initMargin(){
    int e,t;

    margin = new double*[echoCount];
    for(int i = 0; i < echoCount; i++) margin[i] = new double[etSum];
    for(e = 0; e < echoCount; e++){
        for(t = 0; t < etSum; t++){
            if(t < trackCount) margin[e][t] = 0.0;
            else{
                if((t-trackCount) == e) margin[e][t] = 0.0;  //populate spare tracks
                else margin[e][t] = -1E300;                     //prohibited match
            }
        }
    }
}

void Associator::loadDistance(int track, int echo, double distance){
    margin[echo][track] = distance;
}

int Associator::match(int echoIndex){
    int e,t;

    e = echoIndex;
    for(t = 0; t < trackCount; t++){
        if(assoc[e][t]){
            return t;
        }
    }
    return -1;
}
