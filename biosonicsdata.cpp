#include "biosonicsdata.h"

BiosonicsData::BiosonicsData() {
    strcpy(manufacturer,"BioSonics");
    tz = 0;
    dst = 0;
    channels = nullptr;
}

BiosonicsData::~BiosonicsData(){
    if(channels){
        delete [] channels;
    }
}

void BiosonicsData::emitConfiguration(){
    emit appendText(tr("File Version: %1").arg(fileVersion));
    emit appendText(tr("Number of Channels: %1").arg(numChannels));
    if(channels[0].rxee.trtype==0){
        emit(appendText("Single-Beam Transducer"));
    }
    else if(channels[0].rxee.trtype==3){
        emit(appendText("Dual-Beam Transducer"));
    }
    else if(channels[0].rxee.trtype==4){
        emit(appendText("Split-Beam Transducer"));
    }
    else{
        emit(appendText("Unknown Transducer Type"));
    }
    emit appendText(tr("Frequency: %1 kHz").arg(frequency));
    emit appendText(tr("Horizontal Beam Width: %1 deg").arg(hBeamWidth));
    emit appendText(tr("Vertical Beam Width: %1 deg").arg(vBeamWidth));
    emit appendText(tr("c: %1").arg(c));
    emit appendText(tr("Ping Rate: %1/s").arg(double(pingRate)));
    emit appendText(tr("G1: %1 dB").arg(G1));
    emit appendText(tr("Gr: %1 dB").arg(Gr));
    emit appendText(tr("SL: %1 db re 1uPa @ 1m").arg(SL));
    emit appendText(tr("Alpha: %1 dB/m").arg(alpha));
    emit appendText(tr("Number of Pings: %1").arg(numberOfPings));
    emit appendText(tr("Samples per Meter: %1").arg(samplesPerMeter));
    emit appendText(tr("Minimum Range: %1 m").arg(minRange));
    emit appendText(tr("Maximum Range: %1 m").arg(maxRange));
    emit appendText(tr("Temperature: %1 deg").arg(temp));
}

float BiosonicsData::getTemperature(){
    return temp;
}

PingList* BiosonicsData::indexFile(FILE *newFile){
    PingList *list = new PingList;
    Ping* p;
    int numPings = 0;
    long int startOffset = 0,fileLength = 0, pos = 0;
    TupleHeader tHeader;

    startOffset= ftell(newFile);
    fseek(newFile,0,SEEK_END);
    fileLength = ftell(newFile);
    fseek(newFile,0,SEEK_SET);

    fread(&tHeader,sizeof(TupleHeader),1,newFile);

    while(tHeader.type != 0xFFFE && pos >= 0 && pos < fileLength){
        if(tHeader.type == 0x001D || tHeader.type == 0x001C || tHeader.type == 0x0015){
            unsigned short channel;
            fread(&channel,sizeof(unsigned short),1,newFile);
            if(channel==1){     //Curently only reads the first channel
                p = new Ping;
                p->numberOfSamples = numberOfSamples;
                p->pingNumber = numPings;
                p->fileLocation = ftell(newFile)-sizeof(channel)-sizeof(TupleHeader);
                list->add(p);
                numPings++;
            }
            fseek(newFile,-2,SEEK_CUR); //Move back 2 bytes to account for reading the channel value
        }
        pos = ftell(newFile);
        fseek(newFile,tHeader.dsize+2,SEEK_CUR);
        fread(&tHeader,sizeof(TupleHeader),1,newFile);
    }
    fseek(newFile,startOffset,SEEK_SET);
    qDebug() << tr("A total of %1 pings indexed").arg(numPings);
    return list;
}

void BiosonicsData::readConfiguration(FILE *newFile){
    SignatureTuple sig;
    V3FileHeaderTuple fileHeader;

    fread(&sig,sizeof(SignatureTuple),1,newFile);
    fread(&fileHeader,sizeof(V3FileHeaderTuple),1,newFile);
    numChannels = fileHeader.nch;
    fileVersion = tr("DT4.%1.%2").arg(sig.vmjr).arg(sig.vmnr);
    temp = fileHeader.tmp/10;
    if(sig.vmjr==2 && sig.vmnr>=3){
        tz = fileHeader.tz;
        dst = fileHeader.dst;
    }
    channels = new ChannelDescriptorTuple[ulong(numChannels)];
    this->readChannels(newFile);
    c = fileHeader.sv*float(0.0025)+float(1400.0);
    Gr = float(fileHeader.tpow)*float(0.1);
    alpha = fileHeader.ab*float(0.0001);
    SL = float(channels[0].rxee.sl/10.0);
    G1 = float(channels[0].rxee.rs/10.0);
    frequency = channels[0].rxee.fq/1000;
    numberOfPings = channels[0].np;
    numberOfSamples = channels[0].spp;
    pingRate = float(1.0/(double(channels[0].pp)/1000.0));
    samplesPerMeter = float(channels[0].rxee.smpr)/(c/2);
    minRange = channels[0].ib/samplesPerMeter;
    maxRange = float(numberOfSamples+channels[0].ib)/samplesPerMeter;
    hBeamWidth = channels[0].rxee.bwx/10;
    vBeamWidth = channels[0].rxee.bwy/10;
    this->emitConfiguration();
}

void BiosonicsData::readChannels(FILE *newFile){
    long currentPosition = ftell(newFile);
    TupleHeader tHeader;

    //Go through the file to read the descriptor for each channel
    for(int i=0; i<numChannels; i++){
        fread(&tHeader,sizeof(TupleHeader),1,newFile);
        if(tHeader.type==18){
            fread(&channels[i],sizeof(ChannelDescriptorTuple),1,newFile);
            if(tHeader.dsize < 0x011A){
                channels[i].size = channels[i].u4;
                fseeko(newFile,-2,SEEK_CUR);   //Since u4 doesn't exist for dsize<0x011A (a short value), move file pointer back 2 bytes
            }
        }
        else if(tHeader.type==0xFFFE){ //End of file tuple type
            qDebug() << "No channel tuples found";
            break;
        }
        else{
            fseeko(newFile,tHeader.dsize+2,SEEK_CUR);  //Add two because the size from the current location is dsize=6 minus 4 bytes for the tuple header
        }
    }
    fseeko(newFile,currentPosition,SEEK_SET);    //Return file position to where it was
}

void BiosonicsData::readData(FILE *newFile){
    long currentPosition = ftell(newFile),start = 0;
    TupleHeader tHeader;
    PingTupleHeader pHeader;

    amplitude = new unsigned short[static_cast<std::size_t>(numberOfSamples*numberOfPings)];                      //Reallocate data buffers
    horizontal = new signed short[static_cast<std::size_t>(numberOfSamples*numberOfPings)];
    vertical = new signed short[static_cast<std::size_t>(numberOfSamples*numberOfPings)];

    for(int i=0;i<numberOfPings;i++){
        Ping *ping = pingArray->get(i);
        progress->setValue(i);
        fseek(newFile,ping->fileLocation,SEEK_SET);
        fread(&tHeader,sizeof(TupleHeader),1,newFile);
        fread(&pHeader,sizeof(PingTupleHeader),1,newFile);
        if(tHeader.type==0x0015){   //Read single-beam
            readSingleBeam(newFile,pHeader.ns,i);
        }
        else if(tHeader.type==0x001C){  //Read dual-beam
            readDualSplitBeam(newFile,pHeader.ns,i,false);
        }
        else if(tHeader.type==0x001D){  //Read split-beam
            readDualSplitBeam(newFile,pHeader.ns,i,true);
        }
    }
    readTimes(newFile);
}

void BiosonicsData::readSingleBeam(FILE *newFile, ushort ns, int pingNumber){
    unsigned short *data = new unsigned short[static_cast<std::size_t>(ns)];
    fread(data,sizeof(unsigned short)*ns,1,newFile);
    unsigned short *expanded = singleBeamRleExpand(data,channels[0].spp,ns);

    for(int i=0; i<channels[0].spp; i++){
        unsigned int decoded = decode412FloatingPoint(expanded[i]);
        double range = double(float(i)/samplesPerMeter);
        double ts = countsToTS(decoded,channels[0].rxee.sl,channels[0].rxee.rs,short(Gr*10.0),range,double(alpha),channels[0].corr);
        if(ts < -600){
            ts = -200;
        }
        amplitude[pingNumber*numberOfSamples+i] = ushort(-300*ts);
        horizontal[pingNumber*numberOfSamples+i] = 0;
        vertical[pingNumber*numberOfSamples+i] = 0;
    }
    delete[] data;
    free(expanded);
}

void BiosonicsData::readDualSplitBeam(FILE *newFile, ushort ns, int pingNumber, bool splitbeam){
    unsigned int *data = new unsigned int[static_cast<std::size_t>(ns)];
    fread(data,sizeof(unsigned int)*ns,1,newFile);
    unsigned int *expanded = dualOrSplitBeamRleExpand(data,channels[0].spp,ns);

    for(int i=0; i<channels[0].spp; i++){
        unsigned short count = ushort(expanded[i] & 0x0000FFFF);
        char phasex = char((expanded[i] & 0xFF000000) >>24);
        char phasey = char((expanded[i] & 0x00FF0000) >>16);
        unsigned int amp = decode412FloatingPoint(count);

        double range = double(float(i)/samplesPerMeter);
        double ts = countsToTS(amp,channels[0].rxee.sl,channels[0].rxee.rs,short(Gr*10.0),range,double(alpha),channels[0].corr);
        if(ts < -600){
            ts = -200;
        }
        amplitude[pingNumber*numberOfSamples+i] = ushort(-300*ts);
        if(splitbeam){
            horizontal[pingNumber*numberOfSamples+i] = short(1000*decodeAngle(phasex,channels[0].rxee.phx,channels[0].rxee.phpx,channels[0].rxee.aox,channels[0].rxee.pdx,channels[0].rxee.pdpx,range));
            vertical[pingNumber*numberOfSamples+i] = short(1000*decodeAngle(phasey,channels[0].rxee.phy,channels[0].rxee.phpy,channels[0].rxee.aoy,channels[0].rxee.pdy,channels[0].rxee.pdpy,range));
        }
        else{   //Angle for dual-beam not implemented currently
            horizontal[pingNumber*numberOfSamples+i] = 0;
            vertical[pingNumber*numberOfSamples+i] = 0;
        }
    }
    delete[] data;
    free(expanded);
}

void BiosonicsData::readTimes(FILE *newFile){
    bool done = false;
    TupleHeader tHeader;
    PingTupleHeader pHeader;
    TimeTuple time;
    unsigned char ss = 0;
    double timezoneOffset = double(tz)*60; //Timezone offset in seconds

    fseek(newFile,0,SEEK_SET);
    //Find the first time tuple
    while(!done){
        fread(&tHeader,sizeof(TupleHeader),1,newFile);
        if(tHeader.type==0x000F || tHeader.type==0x0020){
            fread(&time,sizeof(TimeTuple),1,newFile);
            done = true;
        }
        else{
            fseek(newFile,tHeader.dsize+2,SEEK_CUR);
        }
    }
    fseek(newFile,pingArray->get(numberOfPings-1)->fileLocation,SEEK_SET);      //Go to the last ping
    fread(&tHeader,sizeof(TupleHeader),1,newFile);
    fread(&pHeader,sizeof(PingTupleHeader),1,newFile);
    if((time.ss & 0x80) != 0){
        ss = time.ss & 0x7F;
    }
    if(dst){
        //timezoneOffset = timezoneOffset + 1*60*60;      //Add 1 hour to the offset
    }
    startTime.setSecsSinceEpoch(double(time.time) + double(ss)/100 - timezoneOffset);
    endTime = startTime.addMSecs(pHeader.ptm-time.etm);
}

ushort * BiosonicsData::singleBeamRleExpand(ushort *samp, ushort spp, ushort ns){
    ushort *result = NULL;
    int k = 0;
    result = (ushort*)calloc(spp,sizeof(ushort));
    assert(result != NULL);

    for(int i=0; i<ns; i++){
        ushort x = samp[i];
        if((x&0xFF00) == 0xFF00){
            int n = (x&0x00FF)+2;
            // x represents a run of n successive 0x0000 samples. Insert them into the output array.
            while(n>0){
                if(k<spp){
                    result[k] = 0x0000;
                    ++k;
                    --n;
                }
                else{
                    break;
                }
            }
        }
        else{
            // x represents a single nonzero sample, copy x as is into the RLE-expanded array
            if(k<spp){
                result[k] = x;
                ++k;
            }
            else{
                break;
            }
        }
    }
    // If we have not already filled all the samples in the result array, the rest should be filled with zeroes.
    while (k < spp){
        result[k] = 0x0000;
        ++k;
    }
    return result;
}

uint * BiosonicsData::dualOrSplitBeamRleExpand(uint *samp, ushort spp, ushort ns){
    uint *result = NULL;       // result of this step of decoding
    int k = 0;

    result = (uint *)calloc(spp,sizeof(uint));
    assert(result != NULL);

    for(int i=0; i<ns; i++){
        uint x = samp[i];
        if((x&0x0000FF00) == 0x0000FF00){
            int n = (x&0x000000FF) +2;  // x represents a run of n successive 0x00000000 samples. Insert them into the output array.
            while(n>0){
                if(k<spp){
                    result[k]=0x00000000;
                    ++k;
                    --n;
                }
                else{
                    break;
                }
            }
        }
        else{
            // x represents a single nonzero sample copy x as is into the RLE-expanded array
            if(k<spp){
                result[k]=x;
                ++k;
            }
            else{
                break;
            }
        }
    }
    // If we have not already filled all the samples in the result array, the rest should be filled with zeroes.
    while (k < spp){
        result[k] = 0x00000000;
        ++k;
    }
    return result;
}

uint BiosonicsData::decode412FloatingPoint(ushort x){
    uint m = x&0x0FFF;
    int e = (x&0xF000) >> 12;
    uint y = 0;

    if(e==0){
        y = m;
    }
    else{
        y = (m+0x1000) << (e-1);
    }
    return y;
}

double BiosonicsData::countsToSv(uint x, ushort sl, short rs, short tpow, double r, double a, double c,
                  ushort pud, uchar bwy, uchar bwx, short corr){
    double psi = 0; // equivalent 2-way beam angle in steradians
    if(x==0){
        return -10000;
    }
    psi = bwy/20*bwx/20.0*pow(10,3.16);
    return 20*log10(double(x))-(sl+rs+tpow)/10.0+20*log10(r)+2*a*r-10*log10(c*pud/1000000.0*psi/2.0)+corr/100.0;
}

double BiosonicsData::countsToTS(uint x, ushort sl, short rs, short tpow, double r, double a, short corr){
    if (x == 0){
        return -10000; // some large negative value, eg, -1000
    }

    return 20*log10((double)x)-(sl+rs+tpow)/10.0+corr/100.0;       //Note, this removes the 40logR and 2alphaR because this is added back in seperately.
    //return 20*log10((double)x)-(sl+rs+tpow)/10+40*log10(r)+2*a*r+corr/100.0;
}

double BiosonicsData::countsToPressure(uint x, short rs){
    return x/pow(10,rs/200.0);
}

double BiosonicsData::pressureGenerated(ushort sl, short tpow){
    return pow(10,(sl+tpow)/200.0);
}

double BiosonicsData::decodeAngle(char k, ushort ph, char php, short ao, ushort pd, uchar pdp, double r){
    // Convert to the "mechanical angle", in units of degrees
    double d = (ph/10.0*k)/127.0;
    // apply phase polarity, and angle offset (which is in
    // units of 0.01 degree)
    if (php == -1){
        d = -d;
    }
    d = d+ao/100.0;
    // clip to +/- phx/10.0
    if (d > ph/10.0){
        d = d-2.0*ph/10.0;
    }
    else if (d < -ph/10.0){
        d = d+2.0*ph/10.0;
    }
    // convert to radians
    d = d*3.1415927/180.0;
    // apply parallax correction
    {
        double temp = pd/100000.0; // convert from 0.01 mm to m
        if (pdp != 0){
            temp = -temp;
        }
        temp = temp*cos(d);
        // set temp to temp/r; if r == 0 then set it to the limit of
        // temp/r as r goes down to 0
        if (r > 0){
            temp = temp/r;
        }
        else if (temp > 0){
            temp = 10000; // some large positive value
        }
        else if (temp < 0){
            temp = -10000; // some large negative value
        }
        else{
            // leave temp at 0
        }
        // now make sure temp is between -1 and +1 inclusive
        if (temp < -1){
            temp = -1;
        }
        else if (temp > 1){
            temp = 1;
        }
        d = d-asin(temp);
    }
    // convert back to degrees
    d = d*180.0/3.1415927;
    return d;
}

