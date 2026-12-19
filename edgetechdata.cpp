#include "edgetechdata.h"

EdgeTechData::EdgeTechData():SonarData(){
    strcpy(manufacturer,"EdgeTech");
    readHighFrequency = true;
    readLowFrequency = true;
    starboardShore = false;
    rangeOffset = 75.0;
    sideScanCorrection = -100;
    sampleDivisor = 2;
}

void EdgeTechData::clearData(){
    SonarData::clearData();
}

void EdgeTechData::exportHeader(__attribute__((unused)) FILE *saveFile,__attribute__((unused)) int number){

}

PingList* EdgeTechData::indexFile(FILE* filename){
    int currentPing = 0;
    long int startOffset=0,currentOffset=0,length=0;
    SonarMessageHeaderType type;
    SonarDataHeader header;
    PingList* list = new PingList;
    Ping* p;

    startOffset = ftell(filename);
    fseek(filename,0,SEEK_END);
    length = ftell(filename);
    fseek(filename,0,SEEK_SET);
    numberOfPings = 0;
    numberOfSamples = 0;
    c = 1500;

    while(currentOffset<length){
        type = this->readMessageTypeHeader(filename);
        if(type.messageType == 80){
            header = this->readSonarDataHeader(filename);
            if((type.subsystemNumber == 21 && readHighFrequency) || (type.subsystemNumber == 20 && readLowFrequency)){
                if(numberOfPings == 0){
                    startTime.setSecsSinceEpoch(uint(header.pingTime));
                    sampleRate = float(1.0/(double(header.sampleInterval)/1000.0/1000.0/1000.0));
                    samplesPerMeter = float((2.0/double(c)*double(sampleRate))/double(sampleDivisor));
                    emit appendText(tr("Year:%1 Day:%2  %3:%4:%5").arg(header.year).arg(header.day).arg(header.hour).arg(header.minute).arg(header.second));
                    emit appendText(tr("Sample Interval:%1 ns").arg(header.sampleInterval));
                    emit appendText(tr("Sample Frequency:%1").arg(header.sampleFreq%65536));
                    emit appendText(tr("Gain Factor:%1").arg(header.gainFactor));
                    emit appendText(tr("Power Factor:%1").arg(header.powerFactor));
                    emit appendText(tr("Data Format:%1").arg(header.format));
                    emit appendText(tr("Heading:%1  Pitch:%2  Roll:%3").arg(header.compassHeading/100).arg(180.0/32768.0 *header.pitch).arg(180.0/32768.0 *header.roll));
                    emit appendText(tr("Temperature:%1").arg(header.temperature/10));
                    emit appendText(tr("X:%1 Y:%2 Units:%3").arg(header.x).arg(header.y).arg(header.coordinateUnits));
                    emit appendText(tr("Number of samples per channel:%1").arg(header.numberOfSamples));
                }
                if(int(header.pingNumber)>currentPing){
                    p = new Ping;
                    p->numberOfSamples = header.numberOfSamples;
                    p->pingNumber = numberOfPings;
                    p->fileLocation = currentOffset;
                    list->add(p);
                    numberOfPings++;
                    currentPing = int(header.pingNumber);
                    endTime.setSecsSinceEpoch(uint(header.pingTime));
                }
                if(header.numberOfSamples>numberOfSamples){
                    numberOfSamples = header.numberOfSamples;
                }    
            }
            fseek(filename,header.numberOfSamples*sizeof(short),SEEK_CUR);
        }
        else if(type.messageType == 82){
            qDebug() << "Data type is Side-scan not sonar";
            fseek(filename,type.length,SEEK_CUR);
        }
        else{
            fseek(filename,type.length,SEEK_CUR);
        }
        currentOffset = ftell(filename);
    }
    fseek(filename,startOffset,SEEK_SET);
    if(numberOfPings > 0){
        numberOfSamples = (numberOfSamples*2)/sampleDivisor;
        pingRate = float(1000.0)*float(uint(numberOfPings-1))/float(endTime.toMSecsSinceEpoch()-startTime.toMSecsSinceEpoch());
        maxRange = rangeOffset+float(numberOfSamples)/samplesPerMeter/2;
        minRange = rangeOffset-float(1*numberOfSamples)/samplesPerMeter/2;
        emit appendText(tr("Number of pings: %1").arg(numberOfPings));
    }

    return list;
}

bool EdgeTechData::openFile(char *filename){

    if((file=fopen(filename,"rb"))==nullptr){
        printf("Can't open %s\n",filename);
        qDebug() << "Can't open" << filename;
        return false;
    }
    emit appendText(tr("Manufacturer: %1").arg(manufacturer));
    progress->setLabelText("Indexing File");
    progress->show();
    pingArray=this->indexFile(file);
    if(numberOfPings < 1){
        QMessageBox::information(nullptr, tr("No Data"), tr("No Data For This Frequency"), QMessageBox::Ok);
        return false;
    }
    clearData();
    progress->setMaximum(numberOfPings);
    progress->setLabelText(tr("Reading File: %1").arg(filename));
    readData(file);
    progress->reset();

    return true;
}

void EdgeTechData::readConfiguration(__attribute__((unused)) FILE* filename){

}

void EdgeTechData::readData(FILE* filename){
    int currentPing = 0,i,numberPings=-1,index;
    long int startOffset=0,currentOffset=0,length=0;
    SonarMessageHeaderType type;
    SonarDataHeader header;
    short *pingData;
    float value;

    startOffset= ftell(filename);
    fseek(filename,0,SEEK_END);
    length=ftell(filename);
    fseek(filename,0,SEEK_SET);
    amplitude = new unsigned short[static_cast<std::size_t>(numberOfSamples*numberOfPings)];                      //Reallocate data buffers
    horizontal = new signed short[static_cast<std::size_t>(numberOfSamples*numberOfPings)];
    vertical = new signed short[static_cast<std::size_t>(numberOfSamples*numberOfPings)];

    while(currentOffset<length){
        type = this->readMessageTypeHeader(filename);
        progress->setValue(numberPings);
        if(type.messageType == 80){
            header = this->readSonarDataHeader(filename);
            if((type.subsystemNumber == 21 && readHighFrequency) || (type.subsystemNumber == 20 && readLowFrequency)){
                if(int(header.pingNumber)>currentPing){             //Note: sometimes get data for 1 channel (typically 0) but not the other (channel 1) for a given ping.
                    numberPings++;                                  //This causes a stripe in the echogram.
                    currentPing = int(header.pingNumber);
                }
                pingData = new short[header.numberOfSamples];
                readBuffer(filename, reinterpret_cast<char*>(pingData), sizeof(short)*header.numberOfSamples);
                for(i = 0; i < header.numberOfSamples/sampleDivisor; i++){
                    value = float(pow(2,-1*header.weighting))*fromLittleEndian(float(pingData[i*sampleDivisor]));
                    value = 20*log10(value)+float(sideScanCorrection);
                    value = float(fmin(0,fmax(value,-200)));
                    if(starboardShore){
                        index = (numberPings)*numberOfSamples+numberOfSamples/2-(type.channel == 1)*i+(type.channel == 0)*i;
                    }
                    else{
                        index = (numberPings)*numberOfSamples+numberOfSamples/2+(type.channel == 1)*i-(type.channel == 0)*i;
                    }
                    amplitude[index] = ushort(-300*value);
                    horizontal[index] = 0;
                    vertical[index] = 0;
                }
                delete [] pingData;
            }
            else{
                fseek(filename,header.numberOfSamples*sizeof(short),SEEK_CUR);
            }
        }
        else{
            fseek(filename,type.length,SEEK_CUR);
        }
        currentOffset = ftell(filename);
    }
    fseek(filename,startOffset,SEEK_SET);
}

SonarMessageHeaderType EdgeTechData::readMessageTypeHeader(FILE* filename){
    SonarMessageHeaderType type;

    type.start = ushort(readShort(filename));
    type.version = uchar(readChar(filename));
    type.session = uchar(readChar(filename));
    type.messageType = ushort(readShort(filename));                 //80 = Sonar data
    type.commandType = uchar(readChar(filename));
    type.subsystemNumber = uchar(readChar(filename));              //0=Sub-bottom, 20 = 75kHz or 120 KHz side-scan, 21 = 410 kHz side-scan
    type.channel = uchar(readChar(filename));                      //0 = Port, 1 = Starboard
    type.sequence = uchar(readChar(filename));
    type.reserved = ushort(readShort(filename));
    type.length = uint(readInt(filename));

    return type;
}

SonarDataHeader EdgeTechData::readSonarDataHeader(FILE* filename){
    SonarDataHeader header;

    header.pingTime = readInt(filename);
    header.depth1 = uint(readInt(filename));
    header.pingNumber = uint(readInt(filename));
    readBuffer(filename,reinterpret_cast<char*>(header.reserved1),sizeof(short)*8);
    header.id = readShort(filename);                                   //Always 1
    header.validityFlag = readInt(filename);
    header.format = readShort(filename);                               //0=short per sample, 1 = 2 shorts per sample, 2 = 1 short per sample, 3 = 1 short per sample, 4 = 1 short per sample
    header.distanceForeAft = readShort(filename);
    header.distanceStarboard = readShort(filename);
    readBuffer(filename,header.reserved2,sizeof(char)*40);
        //Navigation Data
    header.x = readInt(filename);
    header.y = readInt(filename);
    header.coordinateUnits = readShort(filename);                      //1=millimeters, 2 = longitude,latitude, 3 = decimeters
        //Pulse Information
    readBuffer(filename,reinterpret_cast<char*>(header.annotation),sizeof(char)*24);
    header.numberOfSamples = ushort(readShort(filename));
    header.sampleInterval = uint(readInt(filename));                //nanoseconds
    header.gainFactor = ushort(readShort(filename));
    header.powerFactor = readShort(filename);                          //0-100 percent
    header.reserved3 = readShort(filename);
    header.chirpStart = ushort(readShort(filename));                  //Frequency in deca-Hertz (units of 10Hz)
    header.chirpEnd = ushort(readShort(filename));
    header.sweep = ushort(readShort(filename));                       //Sweep length in milliseconds
    header.pressure = readInt(filename);                               //milliPSI
    header.depth2 = readInt(filename);                                  //millimeters
    header.sampleFreq = ushort(readShort(filename));                  //Sample frequency of data in hertz, modulo 65536.  Use with sampleInterval to calculate correct sample rate
    header.pulseIdentifier = ushort(readShort(filename));
    header.altitude = readInt(filename);                               //Altitude in millimeters
    readBuffer(filename,reinterpret_cast<char*>(header.reserved4),sizeof(int)*2);
        //CPUE Time
    header.year = readShort(filename);
    header.day = readShort(filename);
    header.hour = readShort(filename);
    header.minute = readShort(filename);
    header.second = readShort(filename);
    header.timeBasis = readShort(filename);
        //Weighting Factor
    header.weighting = readShort(filename);                            //weighting factor N defined as 2^-N
    header.numberPulses = readShort(filename);                         //Number of pulses in the water
        //Orientation Sensor Data
    header.compassHeading = ushort(readShort(filename));              //compass heading in units of 1/100 degree
    header.pitch = readShort(filename);                                //Pitch, scale by 180/32768 to get degrees (+ = bow up)
    header.roll = readShort(filename);                                 //Roll, scale by 180/32768 to get degrees, (+ = port up)
    header.temperature = readShort(filename);                          //towfish electronics temperature in 1/10 degree C
        //User Defined
    header.reserved5 = readShort(filename);
    header.triggerSource = readShort(filename);                        //0=internal, 1 = external
    header.markNumber = ushort(readShort(filename));                  //0 = no mark
        //NMEA Navigation Data
    header.nmeaHour = readShort(filename);
    header.nmeaMinute = readShort(filename);
    header.nmeaSecond = readShort(filename);
    header.nmeaCourse = readShort(filename);
    header.nmeaSpeed = readShort(filename);
    header.nmeaDay = readShort(filename);
    header.nmeaYear = readShort(filename);
        //Other User Data
    header.millisecondstoday = uint(readInt(filename));             //Milliseconds since midnight.  Use with Year/Day to get time of ping
    header.maximum = ushort(readShort(filename));                       //Maximum absolute value of ADC samples in packet
    header.reserved6 = readShort(filename);
    header.reserved7 = readShort(filename);
    readBuffer(filename,header.softwareVersion,sizeof(char)*6);
    header.sphericalCorrection = readInt(filename);
    header.packetNumber = ushort(readShort(filename));
    header.ADDecimationFactor = readShort(filename);                   //100 times the A/D decimation factor.
    header.fftFactor = readShort(filename);                             //Decimation factor after the FFT
    header.userTemperature = readShort(filename);                          //Water temperature in 1/10 degree C
    header.layback = readFloat(filename);
    header.reserved8 = readInt(filename);
    header.cableOut = ushort(readShort(filename));                    //Cable out in decimeters
    header.towfishDepth = ushort(readShort(filename));

    return header;
}

void EdgeTechData::setDisplayHighFrequency(bool value){
    readHighFrequency = value;
}

void EdgeTechData::setDisplayLowFrequency(bool value){
    readLowFrequency = value;
}

void EdgeTechData::setRangeOffset(float value){
    rangeOffset = value;
}

void EdgeTechData::setSideScanCorrection(int value){
    sideScanCorrection = value;
}

void EdgeTechData::setStarboardShore(bool value){
    starboardShore = value;
}

//----------------------------------------------------------------------------------
// TVGCompensation()
// Returns the TVG compensation for the range at the ping.  The change from the base
// class is this function subracts half of the sampled span.
//----------------------------------------------------------------------------------
float EdgeTechData::TVGCompensation(int sample){
    float range;

    range = fabs(float(sample)/samplesPerMeter-float(numberOfSamples)/samplesPerMeter/2);

    return TVGValues[int(floor(range*100))];
}
