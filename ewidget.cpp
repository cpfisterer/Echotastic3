#include "ewidget.h"
#include "QtWidgets/qscrollbar.h"

//---------------------------------------------------------------
//  Constructor
//---------------------------------------------------------------
EWidget::EWidget(QWidget *parent)
        :QWidget(parent)
{
    sonarData = nullptr;
    zoomSize=70;
    zoomImage = new QImage(zoomSize,zoomSize,QImage::Format_ARGB32);
    zoomImage->fill(0);
    rotate = true;
    flip = false;
    displayAngles = false;
    displayVoltages = true;
    displayHorizontal = true;
    displayTransparency = true;
    filterBackground = false;
    drawing = false;
    displayMarks = true;
    displayTraces = false;
    displayNumberOfTracePixels = true;
    doLowpass = false;
    doMedian = true;
    doConvolve = false;
    hasChanged = false;
    backgroundColor = qRgb(255,255,255);
    upstreamColor = QColor(255,0,255,255);
    downstreamColor = QColor(0,0,255,255);
    timeScaler = 1.0;
    rangeScaler = float(0.7);
    lowerThreshold = -40.0;
    upperThreshold = 0.0;
    gammaValue = 1.0;
    contrastValue = 0.0;
    setMouseTracking(true);
    selecting = false;
    marks = new MarkList();
    backgroundCutoff = float(1.9);
    op[0] = 'x';op[1]='x';op[2]='x';op[3]='\0';
    selectedMarks.clear();
    maxVoltage = float(0.1);
    createFilters();
    traces = nullptr;
    numberEchoesPerTrace = 100;
    useABTracker = true;
    displayLengths = true;
    reverseAngle = false;
    updateEntireScreen = false;
}

//---------------------------------------------------------------
//  addAutoMarks()
//  Clears the current list of marks, then adds the automated
//  marks to the list of marks.
//---------------------------------------------------------------
void EWidget::addAutoMarks(){
    marks->clear();
    for(int i = 0; i < traces->getNumberTraces(); i++){
        Mark *mark = new Mark();
        Trace *trace = traces->getTrace(i);

        mark->pingNumber = trace->getCenter().y;
        mark->sample = trace->getCenter().x;
        mark->range = sonarData->getRange(mark->sample);
        mark->time = sonarData->getTime(mark->pingNumber);
        mark->amplitude = sonarData->getDecibel(mark->sample,mark->pingNumber);
        mark->xangle = sonarData->getHorizontalAngle(mark->sample,mark->pingNumber);
        mark->yangle = sonarData->getVerticalAngle(mark->sample,mark->pingNumber);
        mark->direction = trace->getDirection();
        strcpy(mark->op,"AUT");
        marks->add(mark);
    }
    emit markDataChanged();
    hasChanged = true;
    this->update();
}

//---------------------------------------------------------------
//  addMark()
//  Creates a new mark and adds it to the list of marks.
//---------------------------------------------------------------
void EWidget::addMark(QPoint p,int dir){
    float range;
    if(rotate) {range = sonarData->getRange(int(float(p.y())/rangeScaler));}
    else {range = sonarData->getRange(int(float(p.x())/rangeScaler));}
    if((range>=minMarkRange) && (range<=maxMarkRange)){
        Mark *mark = new Mark();
        if(rotate){
            mark->pingNumber = int(float(p.x())/timeScaler);
            mark->sample = int(float(p.y())/rangeScaler);
        }
        else{
            mark->pingNumber = int(float(p.y())/timeScaler);
            mark->sample = int(float(p.x())/rangeScaler);
        }
        mark->range = sonarData->getRange(mark->sample);
        mark->time = sonarData->getTime(mark->pingNumber);
        mark->amplitude = sonarData->getDecibel(mark->sample,mark->pingNumber);
        mark->xangle = sonarData->getHorizontalAngle(mark->sample,mark->pingNumber);
        mark->yangle = sonarData->getVerticalAngle(mark->sample,mark->pingNumber);
        mark->direction = float(dir);
        strcpy(mark->op,op);
        marks->add(mark);
        emit markDataChanged();
        hasChanged = true;
        this->update(QRect(p.x()-5,p.y()-5,10,10));
    }
    else{
        QMessageBox msgBox;
        int result;

        msgBox.setText(tr("Clicked Outside Range"));
        msgBox.setInformativeText(tr("Cannot mark fish outside of range, please retry."));
        msgBox.setStandardButtons(QMessageBox::Ok);
        msgBox.setDefaultButton(QMessageBox::Ok);
        msgBox.setIcon(QMessageBox::Critical);
        result = msgBox.exec();
    }
}


//---------------------------------------------------------------
//  autoMark()
//  Detects traces in the echogram and creates marks
//---------------------------------------------------------------
void EWidget::autoMark(){
    float *data,*data2,*angleData;
    Rectangle r;
    bool temp = filterBackground;

    filterBackground = true;            //Make sure background remove and echogram not rotated
    backgroundFilter->setRotate(false);
    sonarData->setRotate(false);
    this->fillFilterArray();
    if(traces != nullptr) delete traces;
    if(! useABTracker) traces = new TraceDetector();
    else traces = new ABTracker(sonarData->getPingRate(),sonarData->getSamplesPerMeter(),abparameters);
    r.x = 0;r.y = 0;r.w = sonarData->getNumberOfSamples();r.h = sonarData->getNumberOfPings();
    data = sonarData->getDecibels(r,minMarkRange,maxMarkRange);
    for(int i = 0; i < filters.count(); i++){
        ImageFilter *filter = filters.at(i);
        if(filter == backgroundFilter){
            data2 = backgroundFilter->process(data,sonarData->getBackground(),sonarData->getStdDevValues(),r,r);
        }
        else{
            data2 = filter->process(data,r);
        }
        delete [] data;
        data = data2;
    }
    angleData = sonarData->getHorizontal(r);
    traces->detectTraces(reinterpret_cast<unsigned char*>(data),angleData,r.w,r.h,0.0,numberEchoesPerTrace);
    this->addAutoMarks();
    filterBackground = temp;                //reset the filters and rotate flags
    backgroundFilter->setRotate(rotate);
    sonarData->setRotate(rotate);
    this->fillFilterArray();

    delete [] data;
    delete [] angleData;
}

//---------------------------------------------------------------
//  addMark()
//  Overrides add mark to allow marks from the video to be added.
//---------------------------------------------------------------
void EWidget::addMark(Mark *mark){
    if(mark != nullptr){
        strcpy(mark->op,op);
        marks->add(mark);
        hasChanged = true;
        emit markDataChanged();
        this->update();
    }
}

//---------------------------------------------------------------
//  clearSelection()
//  Resets the selecting flag and clears selected mark indices
//  from the selected marks list.
//---------------------------------------------------------------
void EWidget::clearSelection(){
    selecting=false;
    if(selectedMarks.count()>0){
        selectedMarks.clear();
        emit marksSelected(selectedMarks);
    }
    this->update();
}

//---------------------------------------------------------------
//  createFilters()
//  Initializes the image processing filters
//---------------------------------------------------------------
void EWidget::createFilters(){
    float *tempKernel = new float[9];

    //intialize a gausian kernel
    tempKernel[0] = tempKernel[2] = tempKernel[6] = tempKernel[8] = 1.0/16.0;
    tempKernel[1] = tempKernel[3] = tempKernel[5] = tempKernel[7] = 2.0/16.0;
    tempKernel[4] = 4.0/16.0;

    backgroundFilter = new RemoveBackground();
    decibelToCharFilter = new MapDecibelToChar();
    voltageToCharFilter = new MapVoltageToChar();
    angleToCharFilter = new MapAngleToChar();
    contrastGammaFilter = new ContrastGammaFilter();
    convolveFilter = new ConvolveFilter();
    medianFilter = new MedianFilter();
    lowpassFilter = new LowPassFilter();

    backgroundFilter->setCutoff(backgroundCutoff);
    backgroundFilter->setRotate(rotate);
    decibelToCharFilter->setLower(lowerThreshold);
    decibelToCharFilter->setUpper(upperThreshold);
    voltageToCharFilter->setLower(0.0);
    voltageToCharFilter->setUpper(maxVoltage);
    angleToCharFilter->setLimit(0.0);
    contrastGammaFilter->setContrast(contrastValue);
    contrastGammaFilter->setGamma(gammaValue);
    convolveFilter->setKernel(tempKernel);
}

//---------------------------------------------------------------
//  deleteMarks()
//  Removes the currently selected marks.
//---------------------------------------------------------------
void EWidget::deleteMarks(){
    int i;

    std::sort(selectedMarks.begin(),selectedMarks.end());
    for(i = int(selectedMarks.count()-1); i >= 0; i=i-1){                   // *** Note: This assumes 11 fields of data in the dialog
        marks->remove(selectedMarks.at(i));
    }
    clearSelection();
    emit markDataChanged();
    hasChanged = true;
    this->update();
}

//---------------------------------------------------------------
//  desktop()
//  Loops through all the available screens and returns the maximum bound
//---------------------------------------------------------------
QRect EWidget::desktop(){
    int x=0,y=0,width=0,height=0;

    for (QScreen *screen : QGuiApplication::screens()) {
        QRect screenGeometry = screen->geometry();
        if(screenGeometry.x() < x){
            x = screenGeometry.x();
        }
        if(screenGeometry.y() < y) {
            y = screenGeometry.y();
        }
        if(screenGeometry.width() > width){
            width = screenGeometry.width();
        }
        if(screenGeometry.height() > height){
            height = screenGeometry.height();
        }
    }
    return QRect(x,y,width,height);
}

//---------------------------------------------------------------
//  detectEchoes()
//  Loops through each column within each row, checks if the value
//  exceeds the threshold and if it does, it starts a new echo.
//  The new echo is added to a vector of echoes for the row, which
//  in turn is added to a vector containing all rows of echoes.
//---------------------------------------------------------------
std::vector<std::vector<Echo*>* > EWidget::detectEchoes(unsigned char* image,float *angles,int columns,int rows,float threshold){
    int i,j,start=0,end=0;
    std::vector<std::vector<Echo*>* > echoes;

    for(i = 0; i < rows; i++){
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
    return echoes;      //Note, this vector contains pointers to echoes that will need to be deleted in a calling function.
}

//---------------------------------------------------------------
//  drawMarks()
//  Draws the marks contained in the rectangle passed onto the
//  painting device passed.
//---------------------------------------------------------------
void EWidget::drawMarks(QRect r, QPainter *painter){
    int i;
    QPen pen;
    QFont font("Arial");
    int pixelSize=11;

    pen.setWidth(2);
    pen.setColor(upstreamColor);
    painter->setPen(pen);
    painter->setRenderHint(QPainter::Antialiasing,true);
    font.setPixelSize(pixelSize);
    painter->setFont(font);
    if(marks && sonarData){
        for(i=0; i < marks->count(); i++){
            Mark *m = marks->get(i);
            if(m->direction > 0) pen.setColor(upstreamColor);
            else if(m->direction < 0) pen.setColor(downstreamColor);
            painter->setPen(pen);
            if(rotate){
                if(float(m->sample)*rangeScaler >= float(r.y()-12) && float(m->sample)*rangeScaler <= float(r.y()+r.height()+12) &&
                    float(m->pingNumber)*timeScaler >= float(r.x()-12) && float(m->pingNumber)*timeScaler <= float(r.x()+r.width()+12)){
                    painter->drawRect(int(float(m->pingNumber)*timeScaler)-3,int(float(m->sample)*rangeScaler)-3,6,6);
                    if(displayLengths){
                        QString length = QString(tr("%1").arg(int(m->length*1000)));
                        painter->setPen(QColor(255,255,255,255));
                        painter->drawText(int(float(m->pingNumber)*timeScaler-float(length.size()/2*6)),int(float(m->sample)*rangeScaler+float(pixelSize)),length);
                    }
                }
            }
            else{
                if(float(m->pingNumber)*timeScaler >= float(r.y()-12) && float(m->pingNumber)*timeScaler <= float(r.y()+r.height()+12) &&
                    float(m->sample)*rangeScaler >= float(r.x()-12) && float(m->sample)*rangeScaler <= float(r.x()+r.width()+12)){
                    painter->drawRect(int(float(m->sample)*rangeScaler)-3,int(float(m->pingNumber)*timeScaler)-3,6,6);
                    if(displayLengths){
                        QString length = QString(tr("%1").arg(int(m->length*1000)));
                        painter->setPen(QColor(255,255,255,255));
                        painter->drawText(int(float(m->sample)*rangeScaler-float(length.size()/2*6)),int(float(m->pingNumber)*timeScaler+float(pixelSize)),length);
                    }
                }
            }
        }
    }
}

//---------------------------------------------------------------
//  drawSelecion()
//  Draws selection rectangle and marks
//---------------------------------------------------------------
void EWidget::drawSelection(QPainter *painter){
    int i;
    QPen pen;
    if(selecting) painter->fillRect(selectionRect,QColor(128,128,128,128));     //Draw transparent grey selection box

    if(sonarData){
        pen.setWidth(2);
        pen.setColor(QColor(255,255,0,255));                        //Yellow
        painter->setPen(pen);
        painter->setRenderHint(QPainter::Antialiasing,true);
        std::sort(selectedMarks.begin(),selectedMarks.end());               //Sort marks first to be sure the fields for each mark are in order
        for(i = 0; i < selectedMarks.count(); i++){//i=i+11){              //*** Note: This assumes 11 fields in the marks dialog table
            Mark *m = marks->get(selectedMarks.at(i));
            if(rotate){
                painter->drawRect(int(float(m->pingNumber)*timeScaler)-3,int(float(m->sample)*rangeScaler)-3,6,6);
            }
            else{
                painter->drawRect(int(float(m->sample)*rangeScaler)-3,int(float(m->pingNumber)*timeScaler)-3,6,6);
            }
        }
    }
}

//---------------------------------------------------------------
//  drawTraces()
//  Draws each echo for each trace.  Mostly useful for trouble
//  shooting the automated marking.
//---------------------------------------------------------------
void EWidget::drawTraces(QRect r, QPainter *painter){
    int startPing = int(float(r.x()*rotate+r.y()*(!rotate))/timeScaler);
    int endPing = int(float((r.x()+r.width())*rotate+(r.y()+r.height())*(!rotate))/timeScaler);

    if(traces){
        for(int i = 0; i < traces->getNumberTraces(); i++){         //Loop through each trace
            Trace *trace = traces->getTrace(i);
            Echo *firstEcho = trace->echoAtIndex(0);
            Echo *lastEcho = trace->echoAtIndex(trace->getNumberOfEchos()-1);
            if((firstEcho->getRowNumber()>startPing && firstEcho->getRowNumber()<endPing) || (lastEcho->getRowNumber()>startPing && lastEcho->getRowNumber()<endPing)){
                for(int j = 0; j < trace->getNumberOfEchos(); j++){     //Then loop through each echo
                    Echo* echo = trace->echoAtIndex(j);
                    QColor fillColor = QColor(Qt::GlobalColor((floor(i%13)+6)));
                    fillColor.setAlpha(150);
                    if(rotate){
                        painter->fillRect(int(float(echo->getRowNumber())*timeScaler),int(float(echo->getMin())*rangeScaler),int(1*timeScaler),int(float(echo->getMax()-echo->getMin())*rangeScaler),fillColor);
                    }
                    else{
                        painter->fillRect(int(float(echo->getMin())*rangeScaler),int(float(echo->getRowNumber())*timeScaler),int(float(echo->getMax()-echo->getMin())*rangeScaler),int(1*timeScaler),fillColor);
                    }
                }
                if(displayNumberOfTracePixels){
                    QFont font("Arial");
                    int numberPixels;

                    font.setPixelSize(9);
                    painter->setFont(font);
                    if(useABTracker) numberPixels = trace->getNumberOfEchos();
                    else numberPixels = trace->getNumberOfPixels();
                    if(rotate){
                        painter->setPen(QColor(255,255,255,255));
                        painter->drawText(int(float(trace->getCenter().y)*timeScaler)+8,int(float(trace->getCenter().x)*rangeScaler),QString(tr("%1").arg(numberPixels)));
                    }
                    else{
                        painter->setPen(QColor(255,255,255,255));
                        painter->drawText(int(float(trace->getCenter().x)*rangeScaler)+8,int(float(trace->getCenter().y)*timeScaler),QString(tr("%1").arg(numberPixels)));
                    }
                }
            }
        }
    }
}

//---------------------------------------------------------------
//  exportEchoes()
//  Used to debug the automated tracker.  Exports both all the echoes
//  and just the echoes associated with tracks.
//---------------------------------------------------------------
void EWidget::exportEchoes(){
    Trace *trace;
    Echo *echo;
    FILE *file;

    //Export all echoes
    /*qDebug() << "Exporting All Echoes";
    if(file = fopen("All Echoes.txt", "w")){
        fprintf(file,"EchoNum\tPingNum\tTime\tX\tY\tZ\tXAngle\tYAngle\n");
        for(int i = 0; i < traces->getNumberEchoes(); i++){
            echo = traces->getEcho(i);
            fprintf(file,"%i\t%i\t%f\t%f\t%f\t%f\t%f\t%f\n",i,echo->getRowNumber(),echo->getTime(),echo->getPosition().x,
                    echo->getPosition().y,echo->getPosition().z,echo->getXAngle(),echo->getYAngle());
        }
        fclose(file);
    }*/

    //Export echoes associated with traces
    qDebug() << "Exporting Echoes From Tracks";
    if((file = fopen("Track Echoes.txt", "w"))){
        fprintf(file,"TrackNum\tPingNum\tTime\tX\tY\tZ\tXAngle\tYAngle\n");
        for(int i = 0; i < traces->getNumberTraces(); i++){
            trace = traces->getTrace(i);
            for(int j = 0; j < trace->getNumberOfEchos(); j++){
                echo = trace->echoAtIndex(j);
                fprintf(file,"%i\t%i\t%f\t%f\t%f\t%f\t%f\t%f\n",j,echo->getRowNumber(),double(echo->getTime()),
                        double(echo->getPosition().x),double(echo->getPosition().y),
                        double(echo->getPosition().z),double(echo->getXAngle()),double(echo->getYAngle()));
            }
        }
        fclose(file);
    }
}


//---------------------------------------------------------------
//  fillFilterArray()
//  Fills the list of image processing filters based on which are
//  selected.  The order is currently hard coded.
//---------------------------------------------------------------
void EWidget::fillFilterArray(){
    filters.clear();
    if(filterBackground){
        filters.append(backgroundFilter);
    }
    if(displayVoltages){
        filters.append(voltageToCharFilter);
    }
    else{
        filters.append(decibelToCharFilter);
    }
    //filters.append(contrastGammaFilter);
    if(doMedian) filters.append(medianFilter);
    if(doLowpass) filters.append(lowpassFilter);
    if(doConvolve) filters.append(convolveFilter);

}

//---------------------------------------------------------------
//  getHasChanged()
//  Returns the hasChanged flag to determine whether to prompt the
//  user to save changes.
//---------------------------------------------------------------
bool EWidget::getHasChanged(){
    return hasChanged;
}

//---------------------------------------------------------------
//  getEchoes()
//  Applies image processing filters, removes background, detects
//  echoes and return array of echoes.
//---------------------------------------------------------------
std::vector<std::vector<Echo*>* > EWidget::getEchoes(){
    float *data,*data2,*angleData;
    Rectangle r;
    bool temp = filterBackground;
    std::vector<std::vector<Echo*>* > echoes;

    filterBackground = true;            //Make sure background remove and echogram not rotated
    backgroundFilter->setRotate(false);
    sonarData->setRotate(false);
    this->fillFilterArray();
    r.x = 0;r.y = 0;r.w = sonarData->getNumberOfSamples();r.h = sonarData->getNumberOfPings();
    data = sonarData->getDecibels(r,minMarkRange,maxMarkRange);
    for(int i = 0; i < filters.count(); i++){
        ImageFilter *filter = filters.at(i);
        if(filter == backgroundFilter){
            data2 = backgroundFilter->process(data,sonarData->getBackground(),sonarData->getStdDevValues(),r,r);
        }
        else{
            data2 = filter->process(data,r);
        }
        delete [] data;
        data = data2;
    }
    angleData = sonarData->getHorizontal(r);
    traces->detectTraces(reinterpret_cast<unsigned char*>(data),angleData,r.w,r.h,0.0,numberEchoesPerTrace);
    filterBackground = temp;                //reset the filters and rotate flags
    backgroundFilter->setRotate(rotate);
    sonarData->setRotate(rotate);
    this->fillFilterArray();

    delete [] data;
    delete [] angleData;

    return echoes;      //Note, this vector contains pointers to echoes that will need to be deleted in a calling function.
}

//---------------------------------------------------------------
//  getImage()
//  Retrieves the rectangular portion of the data to be drawn,
//  call the image processing functions.
//---------------------------------------------------------------
QImage* EWidget::getImage(QRect rect){
    Rectangle r,r2;
    QImage* image;
    float *data, *data2;
    unsigned char* angleData = nullptr;
    int i;

    if(rotate){
        r.x = bracket(int(float(rect.x())/timeScaler),0,sonarData->getNumberOfPings()-1);
        r.y = bracket(int(float(rect.y())/rangeScaler),0,sonarData->getNumberOfSamples()-1);
        r.w = bracket(int(float(rect.width())/timeScaler),1,sonarData->getNumberOfPings()-r.x);
        r.h = bracket(int(float(rect.height())/rangeScaler),1,sonarData->getNumberOfSamples()-r.y);
    }
    else{
        r.x = bracket(int(float(rect.x())/rangeScaler),0,sonarData->getNumberOfSamples()-1);
        r.y = bracket(int(float(rect.y())/timeScaler),0,sonarData->getNumberOfPings()-1);
        r.w = bracket(int(float(rect.width())/rangeScaler),1,sonarData->getNumberOfSamples()-r.x);
        r.h = bracket(int(float(rect.height())/timeScaler),1,sonarData->getNumberOfPings()-1);
    }
    image = new QImage(r.w,r.h,QImage::Format_ARGB32);
    data = sonarData->getDecibels(r,minMarkRange,maxMarkRange);
    //  Loop through each of the image processing filters
    for(i = 0; i < filters.count(); i++){
        ImageFilter *filter = filters.at(i);
        if(filter == backgroundFilter){
            r2.x = 0;r2.y = 0;r2.w=sonarData->getNumberOfSamples();r2.h = sonarData->getNumberOfPings();
            data2 = backgroundFilter->process(data,sonarData->getBackground(),sonarData->getStdDevValues(),r,r2);
        }
        else{
            data2 = filter->process(data,r);
        }
        delete [] data;
        data = data2;
    }
    //  Process angle data if necessary
    if(displayAngles && displayHorizontal){
        data2 = sonarData->getHorizontal(r);
        if(!strcmp(sonarData->getManufacturer(),"DIDSON")){
            DIDSONData *dData = reinterpret_cast<DIDSONData*>(sonarData);
            angleData = mapAngleToChar(data2, r.w, r.h, dData->getIndividualBeamWidth()*float(dData->getNumberOfBeamsToAverage()),reverseAngle);
        }
        else angleData = mapAngleToChar(data2, r.w, r.h, sonarData->getHorizontalBeamWidth()/2,reverseAngle);
        delete [] data2;
    }
    else if(displayAngles && !displayHorizontal){
        data2 = sonarData->getVertical(r);
        angleData = mapAngleToChar(data2, r.w, r.h, sonarData->getVerticalBeamWidth()/2,reverseAngle);
        delete [] data2;
    }
    //  Colorize image
    if(!displayAngles){
        mapColors(image,reinterpret_cast<unsigned char*>(data),r);
    }
    else{
        mapAngleColorsWithAlpha(image,angleData,reinterpret_cast<unsigned char*>(data),r);
        delete [] angleData;
    }
    delete [] data;

    return image;
}

//---------------------------------------------------------------
//  getMarkList()
//  Returns the list of marks.
//---------------------------------------------------------------
MarkList* EWidget::getMarkList(){
    return marks;
}

//---------------------------------------------------------------
//  getVisibleRect()
//  Returns the entire visible area of the scroll view
//---------------------------------------------------------------
QRect EWidget::getVisibleRect(){
    QWidget *p = parentWidget();
    while (p && !qobject_cast<QScrollArea *>(p)) {
        p = p->parentWidget();
    }

    QScrollArea *scrollArea = qobject_cast<QScrollArea *>(p);
    if (scrollArea) {
        QWidget *viewport = scrollArea->viewport();
        QRect viewportRect = viewport->rect();

        // Get the scroll positions
        int horizontalScrollValue = scrollArea->horizontalScrollBar()->value();
        int verticalScrollValue = scrollArea->verticalScrollBar()->value();

        // Adjust the top-left and bottom-right points by the scroll values
        QPoint topLeft = QWidget::mapTo(this, QPoint(0, 0) + QPoint(horizontalScrollValue, verticalScrollValue));
        QPoint bottomRight = QWidget::mapTo(this, QPoint(viewportRect.width(), viewportRect.height()) + QPoint(horizontalScrollValue, verticalScrollValue));

        // Create a QRect from the mapped points
        QRect visibleRect(topLeft, bottomRight);

        // Intersect with the widget's rectangle to get the visible part
        QRect intersectedRect = rect().intersected(visibleRect);

        return intersectedRect;
    } else {
        // If not in a scroll area, return an empty rectangle
        return QRect(0, 0, 0, 0);
    }
}


//---------------------------------------------------------------
//  inMarks()
//  Check to see if click is in an existing mark, if it is
//  delete the existing mark and return true, otherwise
//  return false.
//---------------------------------------------------------------
bool EWidget::inMarks(QPoint p){
    int i;

    for(i = 0; i < marks->count(); i++){
        if(!rotate){
            if(float(p.x()) > float(marks->get(i)->sample)*rangeScaler-4 && float(p.x()) < float(marks->get(i)->sample)*rangeScaler+4 &&
               float(p.y()) > float(marks->get(i)->pingNumber)*timeScaler-4 && float(p.y()) < float(marks->get(i)->pingNumber)*timeScaler+4){
                marks->remove(i);
                this->update(QRect(p.x()-10,p.y()-10,20,20));
                emit markDataChanged();
                hasChanged = true;
                return true;
            }
        }
        else{
            if(float(p.y()) > float(marks->get(i)->sample)*rangeScaler-4 && float(p.y()) < float(marks->get(i)->sample)*rangeScaler+4 &&
               float(p.x()) > float(marks->get(i)->pingNumber)*timeScaler-4 && float(p.x()) < float(marks->get(i)->pingNumber)*timeScaler+4){
                marks->remove(i);
                this->update(QRect(p.x()-10,p.y()-10,20,20));
                emit markDataChanged();
                hasChanged = true;
                return true;
            }
        }
    }
    return false;
}

//---------------------------------------------------------------
//  mapAngleColorsWithAlpha()
//  Sets the RGB color values of the passed QImage based on the
//  unsigned char values in the passed angle data.  Sets the alpha
//  to be the amplitude data passed with weaker values being more
//  transparent.
//---------------------------------------------------------------
void EWidget::mapAngleColorsWithAlpha(QImage *image, unsigned char *angleData, unsigned char *data, Rectangle rect){
    int i,j,index,index2;
    QRgb value;
    Color *map = colorMap;
    QRgb *line;

    for(i =0; i < rect.h; i++){
        line = reinterpret_cast<QRgb*>(image->scanLine(i));
        for(j = 0; j < rect.w; j++){
            index = min(rect.w*rect.h-1,i*rect.w+j);
            index2 = angleData[index];
            if(displayTransparency){
                value = qRgba(map[index2].red,map[index2].green,map[index2].blue,bracket(data[index],0,255));
            }
            else{
                if(data[index]==0) value = qRgb(backgroundColor.red(),backgroundColor.green(),backgroundColor.blue());
                else value = qRgb(map[index2].red,map[index2].green,map[index2].blue);
            }
            line[j] = value;
        }
    }
}

//---------------------------------------------------------------
//  mapColors()
//  Sets the RGB color values of the passed QImage based on the
//  unsigned char values in the passed data.
//---------------------------------------------------------------
void EWidget::mapColors(QImage *image,unsigned char* data,Rectangle rect){
    int i,j,index;
    QRgb value;
    Color *map = colorMap;
    QRgb *line;

    for(i = 0; i < rect.h; i++){
        line = reinterpret_cast<QRgb*>(image->scanLine(i));
        for(j = 0; j < rect.w; j++){
            index = min(rect.w*rect.h-1,i*rect.w+j);
            index = data[index];
            value = qRgb(map[index].red,map[index].green,map[index].blue);
            line[j] = value;
        }
    }
}

//---------------------------------------------------------------
//  mouseMoveEvent()
//  Responds to mouse moved events to pass the location on to
//  the main window and to draw a selection rectangle if necessary
//---------------------------------------------------------------
void EWidget::mouseMoveEvent(QMouseEvent *event){
    int x = int(event->position().x());
    int y = int(event->position().y());
    int i;
    float sample,ping;

    if(sonarData){
        if(rotate){
            sample = float(min(sonarData->getNumberOfSamples()-1,max(0,int(float(y)/rangeScaler))));
            ping = float(min(sonarData->getNumberOfPings()-1,max(0,int(float(x)/timeScaler))));
        }
        else{
            sample = float(min(sonarData->getNumberOfSamples()-1,max(0,int(float(x)/rangeScaler))));
            ping = float(min(sonarData->getNumberOfPings()-1,max(0,int(float(y)/timeScaler))));
        }
        emit locationChanged(sample,ping);
        if(!drawing){
            zoomImage->fill(0);
            this->render(zoomImage,QPoint(((x-zoomSize/2)<0)*-1*(x-zoomSize/2),((y-zoomSize/2)<0)*-1*(y-zoomSize/2)),
                         QRegion(QRect(QPoint(int(fmax(0,x-zoomSize/2)),int(fmax(0,y-zoomSize/2))),
                         QPoint(int(fmin(x+zoomSize/2,this->rect().width()-1)),int(fmin(y+zoomSize/2,this->rect().height()-1))))));

            emit locationChanged(zoomImage);
        }
        if(event->buttons()==Qt::RightButton){
            //Check if mouse button pressed and if selection rectange is larger than 4x4
            //if so, selecting = true, change size of selection rectangle and draw selection box
            if(fabs(x-clickStart.x())>4 && fabs(y-clickStart.y())>4){
                selecting = true;
                selectedMarks.clear();
                QRect updateRect;
                updateRect.setX(int(fmax(0,selectionRect.x()-7)));
                updateRect.setY(int(fmax(0,selectionRect.y()-7)));
                updateRect.setWidth(selectionRect.width()+14);
                updateRect.setHeight(selectionRect.height()+14);
                selectionRect.setX(int(fmin(x,clickStart.x())));
                selectionRect.setY(int(fmin(y,clickStart.y())));
                selectionRect.setWidth(int(fabs(x-clickStart.x())));
                selectionRect.setHeight(int(fabs(y-clickStart.y())));
                QRect r = selectionRect;
                for(i = 0; i < marks->count(); i++){
                    Mark *m = marks->get(i);
                    if(rotate){
                        if(float(m->sample)*rangeScaler >= float(r.y()-3) && float(m->sample)*rangeScaler <= float(r.y()+r.height()+3) && float(m->pingNumber)*timeScaler >= float(r.x()-3) && float(m->pingNumber)*timeScaler <= float(r.x()+r.width()+3)){
                            selectedMarks.append(i);
                        }
                    }
                    else{
                        if(float(m->pingNumber)*timeScaler >= float(r.y()-3) && float(m->pingNumber)*timeScaler <= float(r.y()+r.height()+3) && float(m->sample)*rangeScaler >= float(r.x()-3) && float(m->sample)*rangeScaler <= float(r.x()+r.width()+3)){
                            selectedMarks.append(i);
                        }
                    }
                }
                emit marksSelected(selectedMarks);
                this->update(updateRect);
            }
        }
    }
}

//---------------------------------------------------------------
//  mousePressEvent()
//  Responds to a mouse pressed event to initate dragging
//---------------------------------------------------------------
void EWidget::mousePressEvent(QMouseEvent *event){
    update(selectionRect.x()-6,selectionRect.y()-6,selectionRect.width()+12,selectionRect.height()+12);
    clickStart = event->pos();
    clickEnd = event->pos();
    selectionRect.setTopLeft(clickStart);
    selectionRect.setWidth(0);
    selectionRect.setHeight(0);
}

//---------------------------------------------------------------
//  mouseReleaseEvent()
//  Responds to mouseReleaseEvent to finish selection rectangle
//  if applicable, or to create or remove a mark.
//---------------------------------------------------------------
void EWidget::mouseReleaseEvent(QMouseEvent *event){
    int x = int(event->position().x());
    int y = int(event->position().y());
    int direction = 0;
    if((selecting && selectionRect.height()<6 && selectionRect.width()<6) || !sonarData ||(!selecting && selectedMarks.count()>0)){
        //Remove selection rectangle
        this->clearSelection();
    }
    else if(!selecting && selectionRect.height()<6 && selectionRect.width()<6){
        //Mark or delete fish
        if(event->button() != Qt::MiddleButton){   //Ignore the middle button
            if(!inMarks(clickStart) && sonarData){   //Add mark
                if(event->button() == Qt::LeftButton){
                    direction = 1;
                }
                else if(event->button() == Qt::RightButton){
                    direction = -1;
                }
                addMark(clickStart,direction);
            }
        }
    }
    this->render(zoomImage,QPoint(0,0),QRegion(QRect(int(fmax(0,x-zoomSize/2)),int(fmax(0,y-zoomSize/2)),int(fmin(this->rect().width()-x,zoomSize)),int(fmin(this->rect().height()-y,zoomSize)))));
    emit locationChanged(zoomImage);    //Update zoom window in case there has been a change due to the click
}

//---------------------------------------------------------------
//  paintEvent()
//  Overloads paint event member function to draw the echogram
//---------------------------------------------------------------
void EWidget::paintEvent(QPaintEvent *event){
    if(sonarData){
        QRect r = event->rect();  //Default to just the changed portion. This is faster and not needed if image isn't scaled
        //If the image is scaled, the following code redraws the entire visible screen to eliminate artifacts if set to update entire screen
        if(fabs(1-timeScaler)>float(0.000001) && fabs(1-rangeScaler)>float(0.000001)){
            if(updateEntireScreen){
                r = getVisibleRect();
            }
        }
        QImage* image = getImage(r);
        QPainter *painter = new QPainter(this);
        QRect *source;

        drawing = true;
        if(rotate){
            source = new QRect(0,0,min(sonarData->getNumberOfPings()-1,int(float(r.width())/timeScaler)),min(sonarData->getNumberOfSamples()-1,int(float(r.height())/rangeScaler)));
        }
        else{
            source = new QRect(0,0,min(sonarData->getNumberOfSamples()-1,int(float(r.width())/rangeScaler)),min(sonarData->getNumberOfPings()-1,int(float(r.height())/timeScaler)));
        }
        painter->setRenderHint(QPainter::SmoothPixmapTransform,true);
        painter->fillRect(r,backgroundColor);
        painter->drawImage(r,*image,*source);
        if(displayTraces) drawTraces(r,painter);
        if(displayMarks) drawMarks(r, painter);
        drawSelection(painter);
        emit updateGeometry(-1*geometry().x(),-1*geometry().y());

        delete image;
        delete source;
        delete painter;
        drawing = false;
    }
}


//---------------------------------------------------------------
//  setABParameters()
//  Sets the alpha beta tracker parameters if they are used.
//---------------------------------------------------------------
void EWidget::setABParameters(ABParameters params){
    abparameters = params;
}

//---------------------------------------------------------------
//  setBackgroundCutoff()
//---------------------------------------------------------------
void EWidget::setBackgroundCutoff(float value){
    backgroundCutoff = value;
    backgroundFilter->setCutoff(backgroundCutoff);
}

//---------------------------------------------------------------
//  setColorMap()
//  Sets the colormap and repaints the echogram
//---------------------------------------------------------------
void EWidget::setColorMap(Color *newMap){
    colorMap = newMap;
    repaint(rect());
}

//---------------------------------------------------------------
//  setColors()
//  Sets the colors for the background for transparent colors and
//  the marks for both upstream and downstream.
//---------------------------------------------------------------
void EWidget::setColors(QColor c1, QColor c2, QColor c3){
    backgroundColor = c1;
    upstreamColor = c2;
    downstreamColor = c3;
    //repaint(rect());
}

//---------------------------------------------------------------
//  setData()
//  If data already exists, delete it, then set the data pointer
//  to the new data and resize the echogram drawing canvas
//---------------------------------------------------------------
void EWidget::setData(SonarData *newData){
    selectedMarks.clear();
    sonarData = newData;
    setSize();
    marks->clear();
    if(traces != nullptr) delete traces;
    traces = new TraceDetector();
    hasChanged = false;
    /*if(marks) delete marks;
    marks = new MarkList();*/
}

//---------------------------------------------------------------
//  setDisplayAngles()
//  Sets whether color is determined by angle or amplitude.
//---------------------------------------------------------------
void EWidget::setDisplayAngles(bool display){
    displayAngles = display;
    repaint(rect());
}

//---------------------------------------------------------------
//  setDisplayLengths()
//  Sets the displayLengths flag and redraws the echogram.
//---------------------------------------------------------------
void EWidget::setDisplayLengths(bool value){
    displayLengths = value;
    update();
}

//---------------------------------------------------------------
//  setDisplayMarks()
//  Sets the displayMarks flag and redraws the echogram.
//---------------------------------------------------------------
void EWidget::setDisplayMarks(bool value){
    displayMarks = value;
    update();
}

//---------------------------------------------------------------
//  setDisplayTraces()
//  Sets the displayTraces flag and redraws echogram.
//---------------------------------------------------------------
void EWidget::setDisplayTraces(bool value){
    displayTraces = value;
    update();
}

//---------------------------------------------------------------
//  setDisplayTransparency()
//  Sets the display transparency flag.
//---------------------------------------------------------------
void EWidget::setDisplayTransparency(bool value){
    displayTransparency = value;
}

//---------------------------------------------------------------
//  setDisplayVertical()
//  Sets the Display Horizontal flag.  Note this says display
//  vertical, this is because that is how it shows in the settings
//  dialog window.
//---------------------------------------------------------------
void EWidget::setDisplayVertical(bool value){
    if(value){
        displayHorizontal = false;
    }
    else{
        displayHorizontal = true;
    }
}

//---------------------------------------------------------------
//  setDoConvolve()
//  Sets doConvolve flag.
//---------------------------------------------------------------
void EWidget::setDoConvolve(bool value){
    doConvolve = value;
    this->fillFilterArray();
}

//---------------------------------------------------------------
//  setDoLowpass()
//  sets doLowpass flag.
//---------------------------------------------------------------
void EWidget::setDoLowpass(bool value){
    doLowpass = value;
    this->fillFilterArray();
}

//---------------------------------------------------------------
//  setDoMedian()
//  sets doMedian flag.
//---------------------------------------------------------------
void EWidget::setDoMedian(bool value){
    doMedian = value;
    this->fillFilterArray();
}


//---------------------------------------------------------------
//  setFilterBackground()
//  Sets the remove backbround flag and redraws the echogram.
//---------------------------------------------------------------
void EWidget::setFilterBackground(bool value){
    filterBackground = value;
    this->fillFilterArray();
    repaint(rect());
}

//---------------------------------------------------------------
//  setFlip()
//  Sets which side is range=0.
//---------------------------------------------------------------
void EWidget::setFlip(bool doFlip){
    flip = doFlip;
    repaint(rect());
}

//---------------------------------------------------------------
//  setGammaContrast()
//  Sets the gamma and contrast of the image
//---------------------------------------------------------------
void EWidget::setGammaContrast(float g, float c){
    gammaValue = g;
    contrastValue = c;
    contrastGammaFilter->setContrast(contrastValue);
    contrastGammaFilter->setGamma(gammaValue);
    decibelToCharFilter->setContrastGamma(contrastValue,gammaValue);
    voltageToCharFilter->setContrastGamma(contrastValue,gammaValue);
    repaint(rect());
}

//---------------------------------------------------------------
//  setHasChanged()
//  Sets the hasChanged flag when a file is saved.
//---------------------------------------------------------------
void EWidget::setHasChanged(bool value){
    hasChanged = value;
}

//---------------------------------------------------------------
// setMaxRange()
// Sets the maximum range at which mark clicks will be accepted.
//---------------------------------------------------------------
void EWidget::setMaxRange(float value){
    maxMarkRange = value;
    repaint(rect());
}

//---------------------------------------------------------------
//  setMaxVoltage()
//  Sets the maximum voltage used in converting voltage values
//  to char values.
//---------------------------------------------------------------
void EWidget::setMaxVoltage(float value){
    maxVoltage = value;
    voltageToCharFilter->setUpper(maxVoltage);
    //repaint(rect());
}

void EWidget::setMinRange(float value){
    minMarkRange = value;
}

//---------------------------------------------------------------
//  setMinVoltage()
//  Sets the minimum voltage used in converting voltage values
//  to char values.
//---------------------------------------------------------------
void EWidget::setMinVoltage(float value){
    minVoltage = value;
    voltageToCharFilter->setLower(minVoltage);
    //repaint(rect());
}

//---------------------------------------------------------------
//  setNumberEchoesPerTrace()
//  Sets the minimum number of echoes per trace used in auto
//  marking.
//---------------------------------------------------------------
void EWidget::setNumberEchoesPerTrace(int value){
    numberEchoesPerTrace = value;
}

//---------------------------------------------------------------
//  setOperator()
//  Sets the operator initials for marks.
//---------------------------------------------------------------
void EWidget::setOperator(QString name){
    int i;

    for(i = 0; i<min(3,int(name.size())); i++){
        op[i] = name.toLocal8Bit().at(i);
    }
    op[3] = '\0';
}

//---------------------------------------------------------------
//  setOperator()
//  Sets the reverse angle color flag.
//---------------------------------------------------------------
void EWidget::setReverseAngle(bool value){
    reverseAngle = value;
    repaint(rect());
}

//---------------------------------------------------------------
//  setRotate()
//  Sets the rotation of the echogram
//---------------------------------------------------------------
void EWidget::setRotate(bool rotation){
    rotate = rotation;
    setSize();
    backgroundFilter->setRotate(rotate);
    repaint(rect());
}

//---------------------------------------------------------------
//  setScalers()
//  Sets the range and time scalers to change the magnification
//  of the echogram.
//---------------------------------------------------------------
void EWidget::setScalers(float rs, float ts){
    rangeScaler = rs;
    timeScaler = ts;
    setSize();
}

//---------------------------------------------------------------
//  setSelection()
//  Responds to changes in the selection of marks.  Updates the
//  list of selected marks and draws selected marks in selection
//  color.
//---------------------------------------------------------------
void EWidget::setSelection(QModelIndexList selection){
    int i;

    selectedMarks.clear();
    for(i = 0; i < selection.count(); i++){
        selectedMarks.append(selection.at(i).row());
    }
    this->update();
}

//---------------------------------------------------------------
//  setSize()
//  Sets the size of the echogram image depending upon the
//  rotation and scalers.
//---------------------------------------------------------------
void EWidget::setSize(){
    if(sonarData){
        if (!rotate){
            this->resize(int(float(sonarData->getNumberOfSamples())*rangeScaler),int(float(sonarData->getNumberOfPings())*timeScaler));
            this->setMinimumSize(int(float(sonarData->getNumberOfSamples())*rangeScaler),int(float(sonarData->getNumberOfPings())*timeScaler));
            this->setMaximumSize(int(float(sonarData->getNumberOfSamples())*rangeScaler),int(float(sonarData->getNumberOfPings())*timeScaler));
        }
        else{
            this->resize(int(float(sonarData->getNumberOfPings())*timeScaler),int(float(sonarData->getNumberOfSamples())*rangeScaler));
            this->setMinimumSize(int(float(sonarData->getNumberOfPings())*timeScaler),int(float(sonarData->getNumberOfSamples())*rangeScaler));
            this->setMaximumSize(int(float(sonarData->getNumberOfPings())*timeScaler),int(float(sonarData->getNumberOfSamples())*rangeScaler));
        }
        sonarData->setRotate(rotate);
        sonarData->setFlip(flip);
    }
}

//---------------------------------------------------------------
//  setThreshold()
//  Sets the thresholds and repaints the echogram
//---------------------------------------------------------------
void EWidget::setThresholds(float lower, float upper){
    lowerThreshold = lower;
    upperThreshold = upper;
    decibelToCharFilter->setLower(lowerThreshold);
    decibelToCharFilter->setUpper(upperThreshold);
}

void EWidget::setUseABTracker(bool value){
    useABTracker = value;
}

//---------------------------------------------------------------
//  setUpdateEntireScreen()
//  Sets whether the entire screen should be redrawn when painted, or just
//  the rectangular portion that has changed.
//---------------------------------------------------------------
void EWidget::setUpdateEntireScreen(bool value){
    updateEntireScreen = value;
}

//---------------------------------------------------------------
//  setUseVoltage()
//  Sets the displayVoltage flag.
//---------------------------------------------------------------
void EWidget::setUseVoltage(bool value){
    displayVoltages = value;
    this->fillFilterArray();
}


