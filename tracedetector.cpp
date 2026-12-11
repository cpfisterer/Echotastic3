#include "tracedetector.h"

TraceDetector::TraceDetector(){
    progress=nullptr;
    this->intializeProgressDialog();
}

TraceDetector::~TraceDetector(){
    int i,j;

    //Clear vector of all echoes
    for(i = int(echoes.size()-1); i >=0; i--){
        std::vector<Echo*> *echoRow = echoes.at(ulong(i));
        for(j = int(echoRow->size()-1); j >=0; j--){
            Echo* echo = echoRow->at(ulong(j));
            delete echo;                                //First delete each echo in the row
            echoRow->erase(echoRow->begin()+j);
        }
        delete echoRow;                                 //Then delete the row
        echoes.erase(echoes.begin()+i);
    }

    //Clear vector of traces
    for(i = int(traces.size()-1); i>=0; i--){
        Trace* trace = traces.at(ulong(i));
        delete trace;
        traces.erase(traces.begin()+i);
    }
    if(progress != nullptr) delete progress;
}

//---------------------------------------------------------------
//  attachTrace()
//  If two echos touch and the second echo belongs to a trace,
//  add echo1 to the trace.
//---------------------------------------------------------------
void TraceDetector::attachTrace(Echo* echo1,Echo* echo2){
    Trace *trace = traces.at(ulong(echo2->getTraceID()));
    echo1->setTraceID(echo2->getTraceID());
    echo1->setAttached(true);
    trace->addEcho(echo1);
}

//---------------------------------------------------------------
//  caluclateAngle()
//  Returns the average angle value over each sample in the echo.
//---------------------------------------------------------------
float TraceDetector::calculateAngle(std::vector<float> angles){
    float total = 0;
    int count = 0;
    if(angles.size() > 0){
        for(int i = 0; i < int(angles.size()); i++){
            total = total + angles.at(ulong(i));
            count++;
        }
        if(count==0) total = 0;
        else total = total/float(count);
    }
    return total;
}

//---------------------------------------------------------------
//  combineEchoes()
//  Loops through each echo in each row and determines whether
//  the echoes overlap with any in the previous row.  If two echoes
//  touch but there is no trace associated with either, start a new
//  trace.  If the echo in the previous row is associated with a trace
//  but the current one is not, add the current echo to the existing
//  trace.  If both echoes are already assocated with traces, merge
//  the two traces into one.
//---------------------------------------------------------------
void TraceDetector::combineEchoes(){
    int i,j,k;

    for(i = 1; i < int(echoes.size()); i++){         //Loop through each row
        std::vector<Echo*>* currentRow = echoes.at(ulong(i));
        std::vector<Echo*>* previousRow = echoes.at(ulong(i-1));
        for(j = 0; j < int(currentRow->size()); j++){ //Loop through each echo within the row
            Echo* echo = currentRow->at(ulong(j));
            for(k = 0; k < int(previousRow->size()); k++){    //Then loop through each echo in the previous row to look for overlap
                Echo* compareEcho = previousRow->at(ulong(k));
                if(echoesTouch(echo,compareEcho)){
                    if(!echo->getAttached() && !compareEcho->getAttached()){
                        startNewTrace(echo, compareEcho);
                    }
                    else if(!echo->getAttached() && compareEcho->getAttached()){
                        attachTrace(echo,compareEcho);
                    }
                    else if(echo->getAttached() && compareEcho->getAttached()){
                        mergeTraces(echo,compareEcho);
                    }
                }
            }
            if(!echo->getAttached()){           //If the echo does not get attached to a trace, start a new one
                startNewTrace(echo);
            }
        }
    }
}

//---------------------------------------------------------------
//  detectEchoes()
//  Loops through each column within each row, checks if the value
//  exceeds the threshold and if it does, it starts a new echo.
//  The new echo is added to a vector of echoes for the row, which
//  in turn is added to a vector containing all rows of echoes.
//---------------------------------------------------------------
void TraceDetector::detectEchoes(unsigned char* image,float *angles,int columns,int rows,float threshold){
    int i,j,start=0,end=0;

    progress->setLabelText(QString("Converting Digital Samples To Echoes"));
    progress->setMaximum(columns);
    for(i = 0; i < rows; i++){
        progress->setValue(i);
        std::vector<Echo*> *newEchoes = new std::vector<Echo*>;
        for(j = 0; j < columns; j++){
            if(image[i*columns+j] > threshold){                         //Check to see if value exceeds threhold
                int amp=0;
                float ang=0;
                start = j;
                while(j < columns && image[i*columns+j] > threshold){   //Loop until no longer breaks threshold to find end of echo
                    if(angles){
                        ang=ang+angles[i*columns+j];
                    }
                    amp=amp+image[i*columns+j];
                    end = ++j;
                }
                newEchoes->push_back(new Echo(start,end,i,ang/float(end-start),0.0,amp/(end-start)));    //Add new echo to vector of echoes in the row.
            }
        }
        echoes.push_back(newEchoes);            //Add vector of echos (row) to the vector of rows
    }
}

//---------------------------------------------------------------
//  detectTraces()
//  Call detectEchoes to create two dimentional vector of echoes,
//  then combines echoes, and finally filters out small traces.
//---------------------------------------------------------------
void TraceDetector::detectTraces(unsigned char* image,float * angles,int columns,int rows,float threshold,int minimumSize){
    progress->show();
    detectEchoes(image,angles,columns,rows,threshold);
    combineEchoes();
    removeSmallTraces(minimumSize);
    progress->reset();
}

//---------------------------------------------------------------
//  echoesTouch()
//  Returns false if extents of the echoes do no overlap.
//---------------------------------------------------------------
bool TraceDetector::echoesTouch(Echo* echo1,Echo* echo2){
    if((echo1->getMax() < echo2->getMin())||(echo1->getMin() > echo2->getMax())){
        return false;
    }
    return true;
}

//---------------------------------------------------------------
//  getEcho()
//  Returns the echo at the specified ping number and echo number
//---------------------------------------------------------------
Echo* TraceDetector::getEcho(int pingNumber,int echoNumber){
    std::vector<Echo*>* row = echoes.at(ulong(pingNumber));
    return row->at(ulong(echoNumber));
}

//---------------------------------------------------------------
//  getEcho()
//  returns the echo as they are numbered sequentially in the
//  vector.
//---------------------------------------------------------------
Echo* TraceDetector::getEcho(int number){
    int count = 0;
    int total = getNumberEchoes();
    Echo* echo = nullptr;

    for(int i = 0; (count < total) && (i < int(echoes.size())); i++){
       std::vector<Echo*>* row = echoes.at(ulong(i));
       for(int j = 0; (count < total) && (j < int(row->size())); j++){
           echo = row->at(ulong(j));
           if(count == number) return echo;
           count++;
       }
    }

    qDebug() << "Didn't find echo";
    return echo;
}

//---------------------------------------------------------------
//  getNumberEchoes()
//  Returns the number of echoes from the vector of total echoes.
//---------------------------------------------------------------
int TraceDetector::getNumberEchoes(){
    int count=0;

    for(int i = 0; i < int(echoes.size()); i++){
        std::vector<Echo*>* row = echoes.at(ulong(i));
        count = count+int(row->size());
    }
    return count;
}

//---------------------------------------------------------------
//  getNumberEchoes()
//  Overloaded to get the number of echoes in the specified ping
//  from the vector of total echoes.
//---------------------------------------------------------------
int TraceDetector::getNumberEchoes(int ping){
    std::vector<Echo*>* row = echoes.at(ulong(ping));
    return int(row->size());
}

//---------------------------------------------------------------
//  getNumberTraces()
//  Returns the number of traces.
//---------------------------------------------------------------
int TraceDetector::getNumberTraces(){
    return int(traces.size());

}

//---------------------------------------------------------------
//  getTrace()
//  Returns the trace at the specified index number.
//---------------------------------------------------------------
Trace* TraceDetector::getTrace(int traceNumber){
    return traces.at(ulong(traceNumber));
}

//---------------------------------------------------------------
//  intilaizeProgressDialog()
//  Initializes the progress dialog.
//---------------------------------------------------------------
void TraceDetector::intializeProgressDialog(){
    if(progress != nullptr) delete progress;
    progress = new QProgressDialog("Loading Echogram Into Memory",QString(),0,0,nullptr);
    progress->setWindowModality(Qt::WindowModal);
    progress->reset();
}

//---------------------------------------------------------------
//  mergeTraces()
//  If the echoes do not touch and belong to seperate traces, loop
//  through all the echoes in the second trace and set the traceIDs
//  to the first trace, add the echoes to the first trace, then
//  clear the second trace.  This merges all the echoes from both
//  traces into the first trace.
//---------------------------------------------------------------
void TraceDetector::mergeTraces(Echo* echo1,Echo* echo2){
    int echoNumber1 = echo1->getTraceID();
    int echoNumber2 = echo2->getTraceID();

    if(echoNumber1!=echoNumber2){
        Trace* trace1 = traces.at(ulong(echoNumber1));
        Trace* trace2 = traces.at(ulong(echoNumber2));
        for(int i = 0; i < trace2->getNumberOfEchos(); i++){
            trace2->echoAtIndex(i)->setTraceID(echoNumber1);
            trace1->addEcho(trace2->echoAtIndex(i));
        }
        trace2->disassociateEchoes();
    }
}

//---------------------------------------------------------------
//  removeSmallTraces()
//  Removes all traces less than the minimum size.  First deallocates
//  the memory, then erases.
//  *********  NOTE **********
//  The traceIDs associated with each echo no longer correspond
//  to the trace!!!
//---------------------------------------------------------------
void TraceDetector::removeSmallTraces(int minimumSize){
    for(int i = int(traces.size()-1); i>=0; i--){
        Trace *trace = traces.at(ulong(i));
        if(trace->getNumberOfPixels() < minimumSize){
            delete trace;
            traces.erase(traces.begin()+i);
        }
    }
}

//---------------------------------------------------------------
//  startNewTrace()
//  Starts a new trace with a single echo.
//---------------------------------------------------------------
void TraceDetector::startNewTrace(Echo* echo){
    Trace *trace = new Trace();
    trace->addEcho(echo);
    traces.push_back(trace);
    echo->setTraceID(int(traces.size()-1));
    echo->setAttached(true);
}

//---------------------------------------------------------------
//  startNewTrace()
//  Overloaded to start a new trace with two echoes.
//---------------------------------------------------------------
void TraceDetector::startNewTrace(Echo* echo1,Echo* echo2){
    Trace *trace = new Trace();
    trace->addEcho(echo1);
    trace->addEcho(echo2);
    traces.push_back(trace);
    echo1->setTraceID(int(traces.size()-1));
    echo1->setAttached(true);
    echo2->setTraceID(int(traces.size()-1));
    echo2->setAttached(true);
}
