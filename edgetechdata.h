#ifndef EDGETECHDATA_H
#define EDGETECHDATA_H

#include <QDebug>
#include <QObject>
//#include <QtGlobal>
#include <QtEndian>
#include <QDateTime>
#include <QMessageBox>
#include "pinglist.h"
#include "sonardata.h"

struct  SonarMessageHeaderType{
    unsigned short start;
    unsigned char version;
    unsigned char session;
    unsigned short messageType;                 //80 = Sonar data
    unsigned char commandType;
    unsigned char subsystemNumber;              //0=Sub-bottom, 20 = 75kHz or 120 KHz side-scan, 21 = 410 kHz side-scan
    unsigned char channel;                      //0 = Port, 1 = Starboard
    unsigned char sequence;
    unsigned short reserved;
    unsigned int length;                        //Length of following message in bytes
};

struct SonarDataHeader{
    int pingTime;
    unsigned int depth1;
    unsigned int pingNumber;
    unsigned short reserved1[8];
    short id;                                   //Always 1
    int validityFlag;
    short format;                               //0=short per sample, 1 = 2 shorts per sample, 2 = 1 short per sample, 3 = 1 short per sample, 4 = 1 short per sample
    short distanceForeAft;
    short distanceStarboard;
    char reserved2[40];
        //Navigation Data
    int x;
    int y;
    short coordinateUnits;                      //1=millimeters, 2 = longitude,latitude, 3 = decimeters
        //Pulse Information
    unsigned char annotation[24];
    unsigned short numberOfSamples;
    unsigned int sampleInterval;                //nanoseconds
    unsigned short gainFactor;
    short powerFactor;                          //0-100 percent
    short reserved3;
    unsigned short chirpStart;                  //Frequency in deca-Hertz (units of 10Hz)
    unsigned short chirpEnd;
    unsigned short sweep;                       //Sweep length in milliseconds
    int pressure;                               //milliPSI
    int depth2;                                  //millimeters
    unsigned short sampleFreq;                  //Sample frequency of data in hertz, modulo 65536.  Use with sampleInterval to calculate correct sample rate
    unsigned short pulseIdentifier;
    int altitude;                               //Altitude in millimeters
    int reserved4[2];
        //CPUE Time
    short year, day, hour, minute, second, timeBasis;
        //Weighting Factor
    short weighting;                            //weighting factor N defined as 2^-N
    short numberPulses;                         //Number of pulses in the water
        //Orientation Sensor Data
    unsigned short compassHeading;              //compass heading in units of 1/100 degree
    short pitch;                                //Pitch, scale by 180/32768 to get degrees (+ = bow up)
    short roll;                                 //Roll, scale by 180/32768 to get degrees, (+ = port up)
    short temperature;                          //towfish electronics temperature in 1/10 degree C
        //User Defined
    short reserved5;
    short triggerSource;                        //0=internal, 1 = external
    unsigned short markNumber;                  //0 = no mark
        //NMEA Navigation Data
    short nmeaHour,nmeaMinute,nmeaSecond;
    short nmeaCourse,nmeaSpeed,nmeaDay,nmeaYear;
        //Other User Data
    unsigned int millisecondstoday;             //Milliseconds since midnight.  Use with Year/Day to get time of ping
    unsigned short maximum;                       //Maximum absolute value of ADC samples in packet
    short reserved6;
    short reserved7;
    char softwareVersion[6];
    int sphericalCorrection;
    unsigned short packetNumber;
    short ADDecimationFactor;                   //100 times the A/D decimation factor.
    short fftFactor;                             //Decimation factor after the FFT
    short userTemperature;                          //Water temperature in 1/10 degree C
    float layback;
    int reserved8;
    unsigned short cableOut;                    //Cable out in decimeters
    unsigned short towfishDepth;                //decimeters;
};

struct SideScanDataHeader{
    unsigned short subsystem;
    unsigned short channel;
    unsigned int pingNumber;
    unsigned int packetNumber;
    unsigned int triggerSource;
    unsigned int numberOfSamples;
    unsigned int sampleInterval;
    unsigned int startDepth;
    short weightingFactor;
    unsigned short gain;
    unsigned short maxValue;
    unsigned short rangeSetting;
    unsigned short pulseID;
    unsigned short markNumber;
    unsigned short dataFormat;
    unsigned char numberPulsesInWater;
    unsigned char reserved;
};

class EdgeTechData : public SonarData{
    Q_OBJECT
    bool readHighFrequency, readLowFrequency,starboardShore;
    float rangeOffset, sampleRate;
    int sideScanCorrection;
    int sampleDivisor;      //The sample rate of EdgeTech data is high, so only use 1/sampleDivisor sample
                            //this is to speed up processing and display of data.

public:
    EdgeTechData();
    void exportHeader(FILE *saveFile,int number) override;
    bool openFile(char *filename) override;
    void setDisplayHighFrequency(bool value);
    void setDisplayLowFrequency(bool value);
    void setRangeOffset(float value);
    void setSideScanCorrection(int value);
    void setStarboardShore(bool value);

protected:
    void clearData() override;
    PingList* indexFile(FILE* filename) override;
    void readConfiguration(FILE* filename) override;
    void readData(FILE* filename) override;
    SonarMessageHeaderType readMessageTypeHeader(FILE* filename);
    SonarDataHeader readSonarDataHeader(FILE* filename);
    float TVGCompensation(int sample) override;
};

#endif // EDGETECHDATA_H
