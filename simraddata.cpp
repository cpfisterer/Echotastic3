/*
 *  SimradData.cpp
 *  iSonar
 *
 *  Created by Carl Pfisterer on 6/27/09.
 *  Copyright 2009 Alaska Deptartment of Fish and Game. All rights reserved.
 *
 */

#include "simraddata.h"

SimradData::SimradData():SonarData()
{
    strcpy(manufacturer,"Simrad");
    c = 1500;
    sampleInterval = float(0.000064);
    isEK80 = false;
}

void SimradData::clearData(){

    SonarData::clearData();
}

void SimradData::exportHeader(FILE *saveFile,__attribute__((unused)) int number){
    int headerLength;
    char *buffer;

    fseek(file,0,SEEK_SET);
    headerLength = readInt(file);
    buffer = new char[static_cast<std::size_t>(headerLength)];
    readBuffer(file,buffer,headerLength);
    fwrite(&headerLength,sizeof(int),1,saveFile);
    fwrite(buffer,size_t(headerLength),1,saveFile);
    fwrite(&headerLength,sizeof(int),1,saveFile);

    delete [] buffer;
}

//----------------------------------------------------------------------------------
//  readConfiguration()
//  Reads the configuration information for the file.
//----------------------------------------------------------------------------------
void SimradData::readConfiguration(FILE* filename){
    char charBuffer[128];
    int length,intValue;
    float floatValue;

    length = readInt(filename);                                                                             //Datagram length
    readBuffer(filename, charBuffer, sizeof(char)*4);                                                       //Datagram type
    dateTime = readLong(filename);                                                                            //Date/time windows format
    qDebug() << "Length of datagram=" << length;
    if (QLatin1String(charBuffer, 4) == "CON0"){
        isEK80 = false;
        readEK60Configuration(filename);
    }
    else{
        isEK80 = true;
        readEK80Configuration(filename,int(static_cast<std::size_t>(length)-3*sizeof(int)));
        intValue = readInt(filename);       //Read end length of config datagram
        intValue = readInt(filename);       //Read start length of initial parameter datagram
        fseek(file,2*sizeof(int)+4*sizeof(char),SEEK_CUR);      //skip the datagram type and time
        readEK80InitialParameters(filename,int(static_cast<std::size_t>(intValue)-3*sizeof(int)));
    }
    intValue = readInt(filename);                                                                             //Length of datagram
    qDebug() << "Length at start =" << length << ", length at end =" << intValue;
}

void SimradData::readEK60Configuration(FILE *filename){
    char charBuffer[128];
    int intValue;
    float floatValue;

    readBuffer(filename,charBuffer,sizeof(char)*128);                                                       //Survey name
    readBuffer(filename,charBuffer,sizeof(char)*128);                                                       //Transect name
    readBuffer(filename,charBuffer,sizeof(char)*128); emit appendText(tr("Sounder: %1").arg(charBuffer));   //Sounder name
    readBuffer(filename,charBuffer,sizeof(char)*30); emit appendText(tr("Version: %1").arg(charBuffer));    //Version
    readBuffer(filename,charBuffer,sizeof(char)*98);                                                        //Spare
    intValue=readInt(filename);	emit appendText(tr("Number of Transducers: %1").arg(intValue));		//Transducer count
    readBuffer(filename,charBuffer,sizeof(char)*128); emit appendText(tr("Channel ID: %1").arg(charBuffer));//Channel ID
    intValue=readInt(filename); emit appendText(tr("Beam Type: %1").arg(intValue)); 			//Beam type (1==split-beam)
    floatValue=readFloat(filename);	emit appendText(tr("Frenquency %1kHz").arg(double(floatValue/1000)));			//Frequency (Hz)
    G1=readFloat(filename);	emit appendText(tr("Gain %1dB").arg(double(G1)));       				//Gain (dB)
    floatValue=readFloat(filename);	emit appendText(tr("Equivalent Beam Angle: %1dB").arg(double(floatValue)));	//Equivalent beam angle (dB)
    vBeamWidth=readFloat(filename);	emit appendText(tr("Vertical Beam Width: %1deg").arg(double(vBeamWidth)));	//Beam width alongship (deg)
    hBeamWidth=readFloat(filename);	emit appendText(tr("Horizontal Beam Width: %1deg").arg(double(hBeamWidth)));	//Beam width athwartship (deg)
    yAngleSensitivity=readFloat(filename); emit appendText(tr("Y-Sensitivity: %1deg").arg(double(yAngleSensitivity)));//Angle sensitivity alongship (deg)
    xAngleSensitivity=readFloat(filename); emit appendText(tr("X-Sensitivity: %1deg").arg(double(xAngleSensitivity)));//Angle sensitivity athwartship (deg)
    yAngleOffset=readFloat(filename); emit appendText(tr("Y-Offset: %1deg").arg(double(yAngleOffset)));		//Angle offset alongship (deg)
    xAngleOffset=readFloat(filename); emit appendText(tr("X-Offset: %1deg").arg(double(xAngleOffset)));		//Angle offset athwartship (deg)
    floatValue=readFloat(filename);                                                                         //Position X
    floatValue=readFloat(filename);                                                                         //Position Y
    floatValue=readFloat(filename);                                                                         //Position Z
    floatValue=readFloat(filename);                                                                         //Direction X
    floatValue=readFloat(filename);                                                                         //Direction Y
    floatValue=readFloat(filename);                                                                         //Direction Z
    for(int i = 0; i < 5; i++){
        pwTable[i] = readFloat(filename);
        emit appendText(tr("PW %1: %2s").arg(i).arg(double(pwTable[i])));
    }
    readBuffer(filename,charBuffer,sizeof(char)*8);                                                         //Spare1
    for(int i = 0; i < 5; i++){
        gainTable[i] = readFloat(filename);
        emit appendText(tr("Gain %1: %2dB").arg(i).arg(double(gainTable[i])));
    }
    readBuffer(filename,charBuffer,sizeof(char)*8);                                                         //Spare2
    for(int i = 0; i < 5; i++){
        saCorrectionTable[i] = readFloat(filename);
        emit appendText(tr("Sa Correction %1: %2").arg(i).arg(double(saCorrectionTable[i])));
    }
    readBuffer(filename,charBuffer,sizeof(char)*8);                                                         //Spare3
    readBuffer(filename,charBuffer,sizeof(char)*16);                                                        //GPT software version
    readBuffer(filename,charBuffer,sizeof(char)*28);                                                        //Spare4
}

void SimradData::readEK80Configuration(FILE *filename,int length){
    char* configXML = new char[static_cast<std::size_t>(length)];

    readBuffer(filename,configXML,length);
    parseConfigXML(QString::fromUtf8(configXML,length));

    delete[] configXML;
}

void SimradData::readEK80InitialParameters(FILE *filename,int length){
    char* configXML = new char[static_cast<std::size_t>(length)];

    readBuffer(filename,configXML,length);
    parseInitialXML(QString::fromUtf8(configXML,length));

    delete[] configXML;
}

void SimradData::parseConfigXML(QString string){
    QXmlStreamReader xml(string);
    while(!xml.atEnd()){
        xml.readNext();
        if(xml.isStartElement() && xml.name() == u"Channel"){
            QXmlStreamAttributes attributes = xml.attributes();
            emit appendText(tr("Channel ID: %1").arg(attributes.value("ChannelID").toString()));
            xml.readNextStartElement();
            if(xml.isStartElement() && xml.name() == u"Transducer"){
                attributes = xml.attributes();
                emit appendText(tr("Beam Type: %1").arg(attributes.value("BeamType").toInt()));
                vBeamWidth = attributes.value("BeamWidthAlongship").toFloat();
                hBeamWidth = attributes.value("BeamWidthAthwartship").toFloat();
                yAngleSensitivity = attributes.value("AngleSensitivityAlongship").toFloat();
                xAngleSensitivity = attributes.value("AngleSensitivityAthwartship").toFloat();
                emit appendText(tr("Beam dimentions %1 x %2 deg").arg(double(vBeamWidth)).arg(double(hBeamWidth)));
                emit appendText(tr("Angle sensitivity, x: %1, y: %2").arg(double(xAngleSensitivity)).arg(double(yAngleSensitivity)));
            }
        }
        if(xml.isStartElement() && xml.name() == u"Header"){
            QXmlStreamAttributes attributes = xml.attributes();
            QString version = attributes.value("FileFormatVersion").toString();
            emit appendText(tr("File format version: %1").arg(version));
            if(version != "1.23"){
                QMessageBox msgBox;
                msgBox.setText(tr("Unknown File Format"));
                msgBox.setInformativeText(tr("Echotastic currently doesn't recognize\nthis file format version.\nBehavior could be unpredictable."));
                msgBox.setStandardButtons(QMessageBox::Ok);
                msgBox.setDefaultButton(QMessageBox::Ok);
                msgBox.setIcon(QMessageBox::Critical);
                msgBox.exec();
            }
        }
    }
}

void SimradData::parseInitialXML(QString string){
    QXmlStreamReader xml(string);
    while(!xml.atEnd()){
         xml.readNext();
         if(xml.isStartElement() && xml.name() == u"Channel"){
             QXmlStreamAttributes attributes = xml.attributes();
             emit appendText(tr("Frequency %1kHz").arg(attributes.value("Frequency").toInt()/1000));
             emit appendText(tr("Channel Mode: %1").arg(attributes.value("ChannelMode").toString()));
             emit appendText(tr("Pulse Form: %1").arg(attributes.value("PulseForm").toString()));
             pulseLength = attributes.value("PulseDuration").toFloat();
             emit appendText(tr("Pulse Duration: %1 ms").arg(double(pulseLength)));
             sampleInterval = attributes.value("SampleInterval").toFloat();
             emit appendText(tr("Sample Interval: %1 ms").arg(double(sampleInterval)));
             emit appendText(tr("Transmit Power: %1").arg(attributes.value("TransmitPower").toString()));
             c = attributes.value("SoundVelocity").toFloat();
             emit appendText(tr("Speed of Sound: %1 m/s").arg(double(c)));
         }
     }

}

//----------------------------------------------------------------------------------
//  indexFile()
//  Steps through the entire file and indexes the location of each ping.
//  Allows for quicker access to random pings in the file.
//----------------------------------------------------------------------------------
PingList* SimradData::indexFile(FILE* filename){
    char dataType[5];
    int tempInt = 0, pingNumber = 0;
    short mode = 0;
    float numSamples = 0.0;
    long int currentOffset = 0, fileLength = 0;
    PingList* list = new PingList;
    Ping* p;

    currentOffset=ftell(filename);
    fseek(filename,0,SEEK_END);
    fileLength = ftell(filename);
    fseek(filename,currentOffset,SEEK_SET);

    while(currentOffset<fileLength){
        currentOffset = ftell(filename);
        tempInt = readInt(filename);    //Reads the length of datagram
        readBuffer(filename,dataType,sizeof(char)*4);       //Read type
        dataType[4]='\0';
        if(strcmp(dataType,"RAW0\0")==0 || strcmp(dataType,"RAW3\0")==0){
            if(strcmp(dataType,"RAW0\0")==0){
                fseek(filename,1*sizeof(long long)+sizeof(short),SEEK_CUR); //Skip time
                mode = readShort(filename); //Mode 1 is amplitude, mode 3 is amplitude and angle
                fseek(filename,12*sizeof(char)+0*sizeof(short)+3*sizeof(int)+0*sizeof(long long)+10*sizeof(float),SEEK_CUR);
                numSamples = float(readInt(filename));
                fseek(filename,int(2*numSamples*sizeof(short)),SEEK_CUR);    //skip amplitude data change to 2* to 1* and uncomment next line for mode
                //if(mode==3) {fseek(file,1*numSamples*sizeof(short),SEEK_CUR);}	//skip angle data if it exists
            }
            else{
                //qDebug() << "Reading EK80 file";
                fseek(filename,1*sizeof(long long)+128*sizeof(char),SEEK_CUR); //Skip time and channel ID
                mode = readShort(filename);
                fseek(filename,2*sizeof(char),SEEK_CUR); //Skip spare
                tempInt = readInt(filename); //Offset
                numSamples = float(readInt(filename));
                if(mode != 3){
                    qDebug() << "This is not power/angle data";
                }
                fseek(filename,int(2*numSamples*sizeof(short)),SEEK_CUR);   //Skip sample data
            }
            tempInt = readInt(filename);    //Read end length
            p = new Ping;
            p->numberOfSamples = int(numSamples);
            p->pingNumber = pingNumber;
            p->fileLocation = int(currentOffset);
            list->add(p);
            pingNumber++;
        }
        else{
            fseek(filename,tempInt-4,SEEK_CUR);
            tempInt=readInt(filename);
        }
        currentOffset=ftell(filename);
    }
    qDebug() << "Number of Pings =" << pingNumber << "Number of Samples =" << numSamples;
    return list;
}

//----------------------------------------------------------------------------------
//  readData()
//  Reads Simrad data.
//----------------------------------------------------------------------------------
void SimradData::readData(FILE* filename){
    char dataType[5];
    signed char* angles = new signed char[static_cast<std::size_t>(numberOfSamples*2)];
    short* amplitudes = new short[static_cast<std::size_t>(numberOfSamples)];
    int i, j, tempInt, counter = 0, count,mode=0;
    long long startTime = 0, endTime = 0;
    float tempFloat;

    amplitude = new unsigned short[static_cast<std::size_t>(numberOfSamples*numberOfPings)];                      //Reallocate data buffers
    horizontal = new signed short[static_cast<std::size_t>(numberOfSamples*numberOfPings)];
    vertical = new signed short[static_cast<std::size_t>(numberOfSamples*numberOfPings)];
    for(i = 0; i < numberOfPings; i++){
        Ping *ping = pingArray->get(i);
        progress->setValue(i);
        fseek(filename,ping->fileLocation,SEEK_SET);
        tempInt=readInt(filename);
        readBuffer(filename,dataType,sizeof(char)*4);
        dataType[4]='\0';
        if(counter==0){
            startTime=readLong(filename);					//Read start time
            if(isEK80){
                fseek(filename,128*sizeof(char),SEEK_CUR); //Skip channel ID
            }
            mode = readShort(filename);                     //Mode 1 is amplitude, mode 3 is amplitude and angle
            qDebug() << "Mode:" << mode;
            if(!isEK80){
                fseek(filename,1*sizeof(short)+3*sizeof(float),SEEK_CUR);
                pulseLength = readFloat(filename);
                bandWidth = readFloat(filename);
                emit appendText(tr("Pulse Length = %1s").arg(double(pulseLength)));
                emit appendText(tr("Bandwidth = %1kHz").arg(double(bandWidth/1000)));
            }
            else{
                fseek(filename,2*sizeof(char)+1*sizeof(int),SEEK_CUR);
            }
        }
        else{
            endTime=readLong(filename);							//Read time
            if(!isEK80){
                fseek(filename,2*sizeof(short)+2*sizeof(int)+3*sizeof(float),SEEK_CUR);	//Skip
            }
            else{
                fseek(filename,130*sizeof(char)+1*sizeof(short)+1*sizeof(int),SEEK_CUR);
            }
        }
        if(!isEK80){
            sampleInterval=readFloat(filename);					//Sampling rate
            c=readFloat(filename);								//Speed of sound
            fseek(filename,12*sizeof(char)+1*sizeof(int)+5*sizeof(float),SEEK_CUR);	//Skip
        }
        else{   // hard code these values in for now
            //c = 1500;
            //sampleInterval = 0.000064;
        }
        count=readInt(filename);								//Read number of samples
        readBuffer(filename,reinterpret_cast<char*>(amplitudes),int(sizeof(short))*count);			//Read amplitude values
        readBuffer(filename,reinterpret_cast<char*>(angles),int(sizeof(short))*count);
        //if(mode==3) {readBuffer(file,(char*)angles,sizeof(short)*count);}			//Read angle values
        for(j = 0; j < count; j++){
            tempFloat = float(SonarData::fromLittleEndian(amplitudes[j])*0.011758984);					//Conversion to dB
            tempFloat=float(fmin(0,fmax(tempFloat,-200)));					//Threshold between 0 and -200dB
            amplitude[i*numberOfSamples+j] = ushort(-300*tempFloat);          //Scale to fit an unsigned short
            constexpr float degreesPerStep = 180.0f / 128.0f;
            horizontal[i*numberOfSamples+j] = short(1000 * degreesPerStep * float(angles[j*2]) / xAngleSensitivity);
            vertical[i*numberOfSamples+j] = short(1000 * degreesPerStep * float(angles[j*2+1]) / yAngleSensitivity);
            counter++;
        }
        tempInt=readInt(filename);
    }
    pingRate = float(numberOfPings)/float((endTime-startTime)/10000000);  //Calculate ping rate by actual number of pings in elapsed time
    samplesPerMeter = 2/(c*sampleInterval);
    minRange = 0;
    maxRange = float(numberOfSamples)/samplesPerMeter+minRange;
    readTimes(filename);
    delete [] amplitudes;
    delete [] angles;
}

//----------------------------------------------------------------------------------
//  readTimes()
//  Read the time of first and last pings and put them into the SonarData
//  QDateTime member variable.  This function requires the Qt QDateTime class
//  so it is specific to Qt.  It will have to be reimplemented for other APIs.
//----------------------------------------------------------------------------------
void SimradData::readTimes(FILE *filename){
    long long start, end;
    qint64 constant = Q_INT64_C(11644473600000);
    Ping *ping;
    long int currentOffset = 0;
    int tempInt;
    char dataType[5];

    currentOffset=ftell(filename);
    ping = pingArray->get(0);                                   //Get first ping
    fseek(filename,ping->fileLocation,SEEK_SET);                    //Go to location in file of first ping
    tempInt=readInt(filename);                                      //Datagram length
    readBuffer(filename,dataType,sizeof(char)*4);                   //Datagram type
    dataType[4]='\0';                                           //Append a null to end of datagram type - can be removed
    start=readLong(filename);					//Read start time
    startTime.setSecsSinceEpoch(uint((start/int64_t(10000)-constant)/int64_t(1000)));
    startTime = startTime.toUTC();
    ping = pingArray->get(pingArray->count()-1);                //Get last ping
    fseek(filename,ping->fileLocation,SEEK_SET);                    //Go to location in file of last ping
    tempInt=readInt(filename);                                      //Datagram length
    readBuffer(filename,dataType,sizeof(char)*4);                   //Datagram type
    dataType[4]='\0';                                           //Append a null to end of datagram type - can be removed
    end=readLong(filename);                                         //Read end time
    endTime.setSecsSinceEpoch(uint((end/int64_t(10000)-constant)/int64_t(1000)));
    endTime = endTime.toUTC();
    fseek(filename,currentOffset,SEEK_SET);                         //Return file pointer to where it was
}
