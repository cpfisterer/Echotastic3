#include "vwidget.h"

VWidget::VWidget(QWidget *parent):QWidget(parent)
{
    zoomSize=70;
    zoomImage = new QImage(zoomSize,zoomSize,QImage::Format_ARGB32);
    frame = nullptr;
    didsonData = nullptr;
    colorMap = nullptr;
    imageMap = nullptr;
    widthExpansion = 4;
    lowerThreshold = -40.0;
    upperThreshold = 0.0;
    location = 0;
    backgroundCutoff = 10.0;
    flip = false;
    measuring = false;
    reverse = true;
    backgroundRemove = false;
    averageFrames = false;
    gridColor = QColor(200,200,200,75);
    locationColor = QColor(255,255,255,255);
    setMouseTracking(true);    
    measurementPath.clear();
    usePerspective = true;
}

//---------------------------------------------------------------
//  drawGrid()
//  Draw the range and angle grid over the video.
//---------------------------------------------------------------
void VWidget::drawGrid(QPainter *painter){
    QRect r;
    int numberOfRanges=5,i;
    float range,samplesPerMeter = float(rect().height())/frame->getWindowLength(),startRange = frame->getWindowStart();
    float windowLength = frame->getWindowLength(),degToRad=3.1415927f/180;
    float angles[5]={-1.0f*0.3f*48.0f,-7.0f,0.0f,7.0f,0.3f*48.0f};
    float x,y;
    int x1,y1,x2,y2;

    //  Draw arcs
    if(didsonData->isBigLens()){    //divide angles by two to correct for big lens
        for(i = 0; i < 5; i++){
            angles[i] = angles[i]/2;
        }
    }
    painter->setPen(getLineColor());
    painter->setRenderHint(QPainter::Antialiasing,true);
    for(i = 0; i < numberOfRanges+1; i++){
        range = windowLength/float(numberOfRanges)*float(i)+startRange;
        r.setX(rect().width()/2-int(range*samplesPerMeter));
        r.setWidth(int(range*samplesPerMeter)*2);
        if(!flip){
            r.setY(int((range-startRange)*samplesPerMeter));
            r.setHeight(-1*r.width());
            if(didsonData->isBigLens()){
                painter->drawArc(r,int(-1*82.8*16),int(-28.8*16/2));
            }
            else{
                painter->drawArc(r,int(-1*75.6*16),int(-28.8*16));
            }
        }
        else{
            r.setY(rect().height()-int((range-startRange)*samplesPerMeter));
            r.setHeight(r.width());
            if(didsonData->isBigLens()){
                painter->drawArc(r,int(90+14.4/2)*16,int(-28.8*16/2));
            }
            else{
                painter->drawArc(r,int(90+14.4)*16,int(-28.8*16));
            }

        }
    }
    //  Draw lines
    for(i = 0; i < numberOfRanges; i++){
        float angle = angles[i];
        x = float(startRange)*float(sin(degToRad*angle));
        y = float(startRange*cos(degToRad*angle));
        x1 = int(samplesPerMeter*x+float(rect().width())/2);
        y1 = rect().height()-int((y-startRange)*samplesPerMeter);
        x = float((startRange+windowLength)*sin(degToRad*angle));
        y = float(startRange+windowLength*cos(degToRad*angle));
        x2 = int(samplesPerMeter*x+float(rect().width())/2);
        y2 = rect().height()-int((y-startRange)*samplesPerMeter);
        if(!flip){
            y1 = rect().height()-y1;
            y2 = rect().height()-y2;
            painter->drawLine(x1,y1,x2,y2);
        }
        painter->drawLine(x1,y1,x2,y2);
    }

}

//---------------------------------------------------------------
//  drawLocation()
//  Draws a circle along the center beam at the range of the cursor
//  in the echogram.
//---------------------------------------------------------------
void VWidget::drawLocation(QPainter *painter){
    int y = int(location*(float(float(rect().height())/frame->getNumberOfSamples())));

    painter->setPen(locationColor);
    painter->setRenderHint(QPainter::Antialiasing,true);
    if(!flip){
        painter->drawEllipse(rect().width()/2-5,y-5,10,10);
    }
    else{
        painter->drawEllipse(rect().width()/2-5,rect().height()-y-5,10,10);
    }
}

//---------------------------------------------------------------
//  drawMeasurementLine()
//  Draws the measurement line and the length on the video.
//---------------------------------------------------------------
void VWidget::drawMeasurementLine(QPainter *painter){
    int i;
    QPen pen;
    QString measurementString;
    float length;

    if(measurementPath.count()>0){
        painter->setRenderHint(QPainter::Antialiasing,true);
        pen.setWidth(2);
        pen.setColor(QColor(0,200,0,255));
        painter->setPen(pen);                   // Green for the start
        painter->drawEllipse(measurementPath.at(0),4,4);
        pen.setColor(QColor(255,0,255,255));
        painter->setPen(pen);
        for(i = 0; i < measurementPath.count()-1; i++){
            painter->drawLine(measurementPath.at(i),measurementPath.at(i+1));
        }
        pen.setColor(QColor(200,0,0,255));   //Red for the end
        painter->setPen(pen);
        painter->drawEllipse(measurementPath.at(measurementPath.count()-1),4,4);
    }
    pen.setWidth(1);
    pen.setColor(getTextColor());
    painter->setPen(pen);
    length = this->measurementLength();
    length = float(int(length*1000))/1000.0f;
    measurementString = tr("Length: %1 m").arg(double(length));
    painter->drawText(5,rect().height()-4,measurementString);
}

//---------------------------------------------------------------
//  drawRangeLabels()
//  Draw the range labels along the rights side of the video
//---------------------------------------------------------------
void VWidget::drawRangeLabels(QPainter *painter){
    int numberOfRanges=5;
    float startRange = frame->getWindowStart();
    float windowLength = frame->getWindowLength();
    float samplesPerMeter=float(float(rect().height())/windowLength),degToRad=float(3.1415927/180.0);
    QFont font("Arial");

    painter->setPen(getTextColor());

    font.setPixelSize(13);
    painter->setFont(font);

    for(int i=0;i<numberOfRanges+1;i++){
        float range=windowLength/float(numberOfRanges)*float(i)+startRange;
        float angle = 14.5;
        float x,y;

        if(didsonData->isBigLens()){
            angle = angle/2;
        }
        x=samplesPerMeter*range*float(sin(angle*degToRad))+4;
        y=samplesPerMeter*(range*float(cos(angle*degToRad))-startRange);
        QString msg = tr("%1").arg(double(int(range*10.0f))/10.0);
        if(i==0) msg.append(" meters");
        x=x+float(rect().width())/2.0f;
        if(x+25>float(rect().width())) x=float(rect().width())-25;    //To try and prevent range from drawing beyond edge of video
        if(flip){
            y = float(rect().height())-y;
        }
        y=float(fmax(fmin(y, rect().height()-4),12));
        painter->drawText(int(x),int(y),msg);
        //g2.drawString(msg,(int)x, (int)y);
    }
}

//---------------------------------------------------------------
//  expandImage()
//  Expands the width of the data by doing a linear interpolation
//  between beams.  Note that the number of interpolated beams is
//  the widthExpansion-1.
//---------------------------------------------------------------
unsigned char* VWidget::expandImage(unsigned char* data, int w, int h){
    unsigned char* newData = new unsigned char[static_cast<std::size_t>(w*h*widthExpansion)];
    int i,j,k;

    for(i = 0; i < w; i++){
        for(j = 0; j < h; j++){
            newData[j*w*widthExpansion+i*widthExpansion] = data[j*w+i];
            for(k = 1; k < widthExpansion; k++){
                //newData[j*(w*widthExpansion)+i*widthExpansion+k] = data[j*w+i];
                if(i < (w-1)){
                    newData[j*(w*widthExpansion)+i*widthExpansion+k] = uchar(float((widthExpansion-k)*data[j*w+i]+k*data[j*w+i+1])/float(widthExpansion));
                    //newData[j*(w*widthExpansion)+i*widthExpansion+k] = (float)(k*(data[j*w+i]-data[j*w+i+1]))/(float)widthExpansion+data[j*w+i];
                }
                else{
                    newData[j*(w*widthExpansion)+i*widthExpansion+k] = data[j*w+i];      //Case for the last beam
                }
            }
        }
    }

    return newData;
}

//---------------------------------------------------------------
//  exportMap()
//  Exports a text file containing the sample number corresponding
//  to the pixel location for each pixel in the display.  Used for debugging.
//---------------------------------------------------------------
void VWidget::exportMap(){
    int i,j;
    int width = rect().width(),height = rect().height();
    char filename[]="ImageMap.csv";
    FILE *file;

    qDebug() << "Exporting Image Map";
    if((file=fopen(filename,"w"))==nullptr){
        qDebug() << "Can't open" << filename;
        return;
    }
    for(i = 0; i < height; i++){
        for(j = 0; j < width; j++){
            fprintf(file,"%i,",imageMap[i*width+j]);
        }
        fprintf(file,"\n"); //Print newline
    }
    fclose(file);
}

//---------------------------------------------------------------
//  fileLocation()
//  Returns the current file location in percent of file.
//---------------------------------------------------------------
float VWidget::fileLocation(){
    if(frame){
        float location = float(frame->getFrameNumber())/float(didsonData->getNumberOfPings())*100.0f;
        return fmin(100.0f,location);
    }
    else{
        return 0;
    }
}

//---------------------------------------------------------------
//  flipVertically()
//  Flips the image map vertically so that 0 meters is on the top
//  or bottom.
//---------------------------------------------------------------
void VWidget::flipVertically(){
    int w = rect().width(),h=rect().height();
    int *newImageMap = new int[static_cast<std::size_t>(w*h)];

    for(int j = 0; j < h; j++){
        for(int i = 0; i < w; i++){
            newImageMap[i+j*w]=imageMap[i+(h-1-j)*w];
        }
    }
    delete [] imageMap;
    imageMap = newImageMap;
}

//---------------------------------------------------------------
//  flipHorizontally()
//  Flips the image map to change direction of travel.
//---------------------------------------------------------------
void VWidget::flipHorizontally(){
    int w = rect().width(),h=rect().height();
    int *newImageMap = new int[static_cast<std::size_t>(w*h)];

    for(int j = 0; j < h; j++){
        for(int i = 0; i < w; i++){
            newImageMap[i+j*w]=imageMap[(w-1-i)+j*w];
        }
    }
    delete [] imageMap;
    imageMap = newImageMap;
}

//---------------------------------------------------------------
//  getAverageImage()
//  Retrieves the frame that is the average of the previous and
//  next frame.  A primitive lowpass filter to reduce noise.
//---------------------------------------------------------------
float *VWidget::getAverageImage(){
    int current = frame->getFrameNumber();
    float *data, *data2 = nullptr, *data3, *data4;

    data = frame->getFrame();
    data2 = duplicateImage(data,int(frame->getNumberOfBeams()), int(frame->getNumberOfSamples()));//Current frame
    frame->readFrame();
    data = frame->getFrame();
    data3 = duplicateImage(data,int(frame->getNumberOfBeams()), int(frame->getNumberOfSamples()));//Next frame
    frame->goToFrame(int(fmax(0,current - 1)));
    data = frame->getFrame();
    data4 = duplicateImage(data,int(frame->getNumberOfBeams()),int(frame->getNumberOfSamples()));//Previous frame
    frame->readFrame();
    data = averageImage(data2, data3, data4, int(frame->getNumberOfBeams()), int(frame->getNumberOfSamples()));
    delete [] data2;
    delete [] data3;
    delete [] data4;

    return data;
}

//---------------------------------------------------------------
//  getMedianImage()
//  Retrieves frame that is median of the previous, current, and
//  next frame.
//---------------------------------------------------------------
float *VWidget::getMedianImage(){
    int current = frame->getFrameNumber();
    float *data, *data2 = nullptr, *data3, *data4;

    data = frame->getFrame();
    data2 = duplicateImage(data,int(frame->getNumberOfBeams()), int(frame->getNumberOfSamples()));//Current frame
    frame->readFrame();
    data = frame->getFrame();
    data3 = duplicateImage(data,int(frame->getNumberOfBeams()), int(frame->getNumberOfSamples()));//Next frame
    frame->goToFrame(int(fmax(0,current - 1)));
    data = frame->getFrame();
    data4 = duplicateImage(data,int(frame->getNumberOfBeams()),int(frame->getNumberOfSamples()));//Previous frame
    frame->readFrame();
    data = medianImage(data2, data3, data4, int(frame->getNumberOfBeams()),int(frame->getNumberOfSamples()));
    delete [] data2;
    delete [] data3;
    delete [] data4;

    return data;
}

//---------------------------------------------------------------
//  getImage()
//  Returns processed frame image adjusted for perspective.
//---------------------------------------------------------------
QImage *VWidget::getImage(){
    float *data, *data2 = nullptr;
    unsigned char *imageData, *imageData2;
    QImage *image = new QImage(rect().width(),rect().height(),QImage::Format_ARGB32);

    if(!averageFrames) data = duplicateImage(frame->getFrame(), int(frame->getNumberOfBeams()), int(frame->getNumberOfSamples()));
    //else data = getAverageImage();
    else data = getMedianImage();
    if(backgroundRemove){
        data2 = removeBackground(data, didsonData->getVideoBackground(), this->getFrameNumber(), didsonData->getNumberOfPings(),
                                 int(frame->getNumberOfBeams()), int(frame->getNumberOfSamples()), backgroundCutoff);
        //data2 = didsonData->getBackgroundFrame(this->getFrameNumber());  //Use this instead of the previous line to display background image
    }
    else{
        data2 = duplicateImage(data, int(frame->getNumberOfBeams()), int(frame->getNumberOfSamples()));
    }
    frame->correctTVG(data2);
    imageData = mapDecibelToChar(data2, int(frame->getNumberOfBeams()), int(frame->getNumberOfSamples()), lowerThreshold, upperThreshold);
    imageData2 = expandImage(imageData, int(frame->getNumberOfBeams()), int(frame->getNumberOfSamples()));
    mapColorsPerspective(image,imageData2);

    delete [] data;
    delete [] data2;
    delete [] imageData;
    delete [] imageData2;

    return image;
}

//---------------------------------------------------------------
//  getCurrentTime()
//  Returns a string containing the time of the currently
//  displayed frame.
//---------------------------------------------------------------
QString VWidget::getCurrentTime(){
    if(frame){
        char *time = frame->getDateTimeString();
        QString dateTime = QString(time);
        delete [] time;

        return dateTime;
    }
    else{
        return QString(tr("0"));
    }
}

//---------------------------------------------------------------
//  getFrameNumber()
//  Returns the frame number of the currently displayed frame.
//---------------------------------------------------------------
int VWidget::getFrameNumber(){
    if(frame){
        return frame->getFrameNumber();
    }
    else{
        return 0;
    }
}

//---------------------------------------------------------------
//  getLineColor()
//  Determines the colors of lines depending upon the brigtness of the
//  background color;
//---------------------------------------------------------------

QColor VWidget::getLineColor(){
    int lightness = QColor(colorMap[0].red,colorMap[0].green,colorMap[0].blue).lightness();

    if(lightness < 128){
        return QColor(200,200,200,75);
    }
    return QColor(56,56,56,75);
}

//---------------------------------------------------------------
//  getMark();
//  Creates and returns a mark from the measurement path.  The calling
//  function is responsible for destroying the mark when deleted.
//---------------------------------------------------------------
Mark *VWidget::getMark(){
    if(measurementPath.count()>0){
        Mark *m = new Mark();
        float pixelsPerMeter = float(rect().height())/frame->getWindowLength();
        float degToRad = 3.1415927f/180.0f;
        float x = float(measurementPath.at(int(ceil(measurementPath.count()/2))-1).x()), y = float(measurementPath.at(int(ceil(measurementPath.count()/2))-1).y());

        if(flip){
            y = float(rect().height())-y;
        }
        m->range = float(pow(pow(y/pixelsPerMeter+frame->getWindowStart(),2) + pow((float(rect().width())/2-x)/pixelsPerMeter,2), 0.5f));
        m->xangle = asin((float(rect().width())/2-x)/pixelsPerMeter/m->range)/degToRad;
        m->pingNumber = frame->getFrameNumber();
        m->sample = int(((m->range-frame->getWindowStart()/cos(degToRad*m->xangle))*pixelsPerMeter)/float(rect().height())*frame->getNumberOfSamples());
        m->time = didsonData->getTime(m->pingNumber);
        m->amplitude = didsonData->getDecibel(m->sample,m->pingNumber);

        m->yangle = 0.0;
        m->length = this->measurementLength();

        return m;
    }
    else return nullptr;
}

int VWidget::getNumberOfFrames(){
    if(didsonData){
        return didsonData->getNumberOfPings();
    }
    else{
        return 0;
    }
}

//---------------------------------------------------------------
//  getTextColor()
//  Returns color based on the background color of the image map
//  to try and maintain contrast.
//---------------------------------------------------------------
QColor VWidget::getTextColor(){
    int lightness = QColor(colorMap[0].red,colorMap[0].green,colorMap[0].blue).lightness();

    if(lightness < 128){
        return QColor(255,255,255,255);
    }
    return QColor(0,0,0,255);
}

//---------------------------------------------------------------
//  goToFrame()
//  Jumps to the frame passed.
//---------------------------------------------------------------
void VWidget::goToFrame(int value){
    if(frame && value<(didsonData->getNumberOfPings()-2)){
        if(int(fmin(int(float(didsonData->getNumberOfPings())*(float(value)/100.0f)),didsonData->getNumberOfPings()-2))){
            frame->goToFrame(value);
        }
        update();
    }
}

//---------------------------------------------------------------
//  goToFileLocation()
//  Jumps to the location in the file passed as a percent of the
//  total number of frames.
//---------------------------------------------------------------
void VWidget::goToFileLocation(int value){
    if(frame){        
        frame->goToFrame(int(fmin(int(float(didsonData->getNumberOfPings())*(float(value)/100.0f)),didsonData->getNumberOfPings()-2)));
        update();
    }
}

//---------------------------------------------------------------
//  initializeMap()
//  Setup the lookup table maping display space to data space.
//---------------------------------------------------------------

void VWidget::initializeMap(){
    if(frame){
        if(imageMap){delete [] imageMap;}
        imageMap = new int[static_cast<std::size_t>(rect().width()*rect().height())];
        if(usePerspective){
            initializePerspectiveMap();
        }
        else{
            initializeSquareMap();
        }
        if(flip && reverse){
            flipVertically();
        }
        else if(flip && !reverse){
            flipHorizontally();
            flipVertically();
        }
        else if(!flip && reverse){
            flipHorizontally();
        }
    }
}

//---------------------------------------------------------------
//  initializePerspectiveMap()
//  Maps data space to imagespace correcting for beam angle.
//---------------------------------------------------------------
void VWidget::initializePerspectiveMap(){
    double numberOfBeams = double(frame->getNumberOfBeams());
    int numSamples = int(frame->getNumberOfSamples());
    double phi,radToDeg=180.0/3.1415927;
    double startRange = double(frame->getWindowStart());
    double R,angle,sample,beamNum,x,y;
    int i,j,index;
    int width = rect().width(), height = rect().height();           //width and height of the video viewer
    double pixelsPerMeter = double(height)/double(frame->getWindowLength());

    phi = double(didsonData->getHorizontalBeamWidth());
    phi = phi/double(numberOfBeams);
    phi = phi/double(widthExpansion);
    numberOfBeams = numberOfBeams*widthExpansion;

    for(j = 0; j < height; j++){
        for(i = 0; i < width; i++){
            x = (double(i)-double(width)/2.0)/pixelsPerMeter;
            y = double(j)/pixelsPerMeter+startRange;
            R = pow((pow(x,2.0)+pow(y,2.0)),0.5);
            angle=atan(x/y);
            angle=radToDeg*angle;
            sample=double(round((R-startRange)*(double(numSamples)/double(frame->getWindowLength()))));
            beamNum=double(round(angle/phi+numberOfBeams/2.0));
            index = i+j*width;
            if((sample<0)||(sample>(numSamples-1))||(beamNum>numberOfBeams)||(beamNum<0)){
                imageMap[i+j*width]=0;
            }
            else{
                imageMap[i+j*width]=int(fmin(round((sample*numberOfBeams+beamNum)),numSamples*numberOfBeams-1.0));
            }
        }
    }
}

//---------------------------------------------------------------
//  initializeSquareMap()
//  Maps data space to display space without correcting for beam angle.
//---------------------------------------------------------------
void VWidget::initializeSquareMap(){
    float numberOfBeams = float(frame->getNumberOfBeams()*float(widthExpansion));
    int numSamples = int(frame->getNumberOfSamples());
    int width = rect().width(), height = rect().height();
    int i,j,beam,sample;

    for(j = 0; j < height; j++){
        for(i = 0; i < width; i++){
            beam = int(numberOfBeams*(float(i)/float(width)));
            sample = int(float(numSamples)*(float(j)/float(height)));
            if((sample<0)||(sample>(numSamples-1))||(float(beam)>numberOfBeams)||(beam<0)){
                imageMap[i+j*width]=0;
            }
            else{
                imageMap[i+j*width] = int(fmin(float(numSamples*int(numberOfBeams))-1.0f,sample*int(numberOfBeams)+beam));
            }
        }
    }
}

//---------------------------------------------------------------
//  mapColorsPerspective()
//  Sets the RGB color values of the passed QImage based on the
//  unsigned char values in the passed data.  Also uses the image
//  map to correct for perspective.
//---------------------------------------------------------------
void VWidget::mapColorsPerspective(QImage *image, unsigned char* data){
    int i,j,w,h,index;
    QRgb value;
    Color *map = colorMap;
    QRgb* line;

    w = rect().width();
    h = rect().height();
    for(i = 0; i < h; i++){
        line = reinterpret_cast<QRgb*>(image->scanLine(i));
        for(j = 0; j < w; j++){
            index = data[imageMap[i*w+j]];
            value = qRgb(map[index].red,map[index].green,map[index].blue);
            //Use below if using a fixed color for area of image not in beam
//            if(imageMap[i*w+j]==0){ //Set as the background color
//                value = qRgb(0,0,0);
//            }
//            else{
//                value = qRgb(map[index].red,map[index].green,map[index].blue);
//            }
            line[j] = value;
        }
    }
}

//---------------------------------------------------------------
//  measurementLength()
//  Computes the length of the measurement path in meters.
//---------------------------------------------------------------
float VWidget::measurementLength(){
    int i;
    float length = 0.0;
    float pixelsPerMeter = float(rect().height())/frame->getWindowLength();

    if(measurementPath.count()>1){
        for(i = 0; i<measurementPath.count()-1;i++){
            QPoint p1 = measurementPath.at(i);
            QPoint p2 = measurementPath.at(i+1);

            length = length + float(pow(pow(p1.x()-p2.x(),2) + pow(p1.y()-p2.y(),2),0.5f));
        }
        length = length/pixelsPerMeter;
    }
    return length;
}

//---------------------------------------------------------------
//  mouseMoveEvent()
//  Responds to mouse moved events to update the zoom image to
//  center on the current pointer location.
//---------------------------------------------------------------
void VWidget::mouseMoveEvent(QMouseEvent *event){
    mouseLocation = event->pos();
    this->updateZoomWindow();
}

//---------------------------------------------------------------
//  mousePressEvent()
//  Responds to mouse pressed events to measure in video using
//  multiple line segments.  This stills needs to be implemented.
//---------------------------------------------------------------
void VWidget::mousePressEvent(QMouseEvent *event){
    if(!measuring && measurementPath.count()<1){
        measuring = true;
        measurementPath.append(event->pos());
    }
    else if(measuring && event->button() == Qt::RightButton){
        measurementPath.append(event->pos());
        measuring = false;
    }
    else if(measuring && event->button() == Qt::LeftButton){
        measurementPath.append(event->pos());
    }
    else if(!measuring && measurementPath.count()>0){
        measurementPath.clear();
    }
    this->update();
    this->updateZoomWindow();
}

//---------------------------------------------------------------
//  mouseReleaseEvent()
//  Responds to mouse released events to determine whether to
//  start a new line or a new segment.  If right button, ends the
//  current line so that the next left mouse press starts a new
//  line.  Still needs to be implemented.
//---------------------------------------------------------------
void VWidget::mouseReleaseEvent(QMouseEvent *event){
    if(event){}
}

//---------------------------------------------------------------
//  nextFrame()
//  Reads the next frame and refreshes the display.  If the next
//  frame exceeds the total number of frames, goes back to the
//  start of the file.
//---------------------------------------------------------------
void VWidget::nextFrame(){
    if(frame){
        if(frame->getFrameNumber() < (didsonData->getNumberOfPings()-2)){
            frame->readFrame();
        }
        else{
            frame->goToFrame(0);
        }
        update();
    }
}

//---------------------------------------------------------------
//  paintEvent()
//  Overrides QWidget paintEvent.  Draws image to fill the
//  rectangular area.
//---------------------------------------------------------------
void VWidget::paintEvent(__attribute__((unused)) QPaintEvent *event){

    if(frame){
        QImage *image;
        QPainter *painter = new QPainter(this);

        image = getImage();
        painter->drawImage(rect(),*image);
        if(usePerspective){
            drawGrid(painter);
            drawRangeLabels(painter);
        }
        drawLocation(painter);
        drawMeasurementLine(painter);

        delete image;
        delete painter;
    }
}

//---------------------------------------------------------------
//  resetMark()
//  Clears the current path and resets the measuring flag.
//---------------------------------------------------------------
void VWidget::resetMark(){
    measuring = false;
    measurementPath.clear();
    this->update();
    this->updateZoomWindow();
}

//---------------------------------------------------------------
//  resizeEvent()
//  Overrides virtual function to call initializeMap() when the
//  video window is resized.
//---------------------------------------------------------------
void VWidget::resizeEvent (__attribute__((unused)) QResizeEvent * event ){
    initializeMap();
}

//---------------------------------------------------------------
//  setAverageFrames()
//  Sets the averageFrames flag.
//---------------------------------------------------------------
void VWidget::setAverageFrames(bool value){
    averageFrames = value;
    update();
}

//---------------------------------------------------------------
//  setBackgroundCutoff()
//  Sets the cutoff value used in background removal.
//---------------------------------------------------------------
void VWidget::setBackgroundCutoff(float value){
    backgroundCutoff = value;
    update();
}

//---------------------------------------------------------------
//  setColorMap()
//  Sets the colormap and updates the display.
//---------------------------------------------------------------
void VWidget::setColorMap(Color *map){
    colorMap = map;
    update(rect());
}

//---------------------------------------------------------------
//  setData()
//  Called when a new file is opened and sets the data to be
//  displayed.
//---------------------------------------------------------------
void VWidget::setData(DIDSONData *data){
    didsonData = data;
    if(didsonData){
        frame = data->getFrame();
        reverse = data->getReverse();
        initializeMap();
        frame->goToFrame(0);
    }
    else{
        frame = nullptr;
    }
}

//---------------------------------------------------------------
//  setFlip()
//  Sets the flip flag that determines whether the image is flipped
//  left to right.
//---------------------------------------------------------------
void VWidget::setFlip(bool value){
    flip = value;
    initializeMap();
    update();
}

//---------------------------------------------------------------
//  setLocation()
//  Sets the current range of the cursor in the echogram.  This
//  is displayed as a circle along the center of the beam.
//---------------------------------------------------------------
void VWidget::setLocation(float value){
    location = value;
}

//---------------------------------------------------------------
//  setLocationColor()
//  Sets the color of the range indicator.
//---------------------------------------------------------------
void VWidget::setLocationColor(QColor color){
    locationColor = color;
}

//---------------------------------------------------------------
//  setLowerThreshold()
//  Sets the lower threshold for image processing.
//---------------------------------------------------------------
void VWidget::setLowerThreshold(double value){
    lowerThreshold = float(value);
    update();
}

//---------------------------------------------------------------
//  setRemoveBackground()
//  Sets the remove background flag.
//---------------------------------------------------------------
void VWidget::setRemoveBackground(bool value){
    backgroundRemove = value;
    update();
}

//---------------------------------------------------------------
//  setReverse()
//  Sets reverse flag that determines whether image is flipped
//  top to bottom.
//---------------------------------------------------------------
void VWidget::setReverse(bool value){
    reverse = value;
    initializeMap();
    update();
}

//---------------------------------------------------------------
//  setUpperThreshold()
//  Sets the upper threshold for image processing.
//---------------------------------------------------------------
void VWidget::setUpperThreshold(double value){
    upperThreshold = float(value);
    update();
}

//---------------------------------------------------------------
//  toggleAverageFrames()
//  Toggles whether or not to average the frames preceeding and
//  following with the current frame.
//---------------------------------------------------------------
void VWidget::toggleAverageFrames(){
    if(averageFrames) averageFrames = false;
    else averageFrames = true;
    update();
}

//---------------------------------------------------------------
//  updateZoomWindow()
//  Updates the zoom image for the current cursor location.
//---------------------------------------------------------------
void VWidget::updateZoomWindow(){
    int x = mouseLocation.x();
    int y = mouseLocation.y();

    this->render(zoomImage,QPoint(0,0),QRegion(QRect(x-zoomSize/2,y-zoomSize/2,zoomSize,zoomSize)));
    emit locationChanged(zoomImage);
}
