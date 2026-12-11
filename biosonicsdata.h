#ifndef BIOSONICSDATA_H
#define BIOSONICSDATA_H

#include "sonardata.h"
#include <QDateTime>
#include <QTimeZone>
#include <QDebug>
#include <QtGlobal>
#include <QProgressDialog>
#include <QString>
#include <QObject>

#pragma pack(1)
struct TupleHeader{
    unsigned short dsize;
    unsigned short type;
};

//Type 0xFFFF
struct SignatureTuple{
    TupleHeader header;
    unsigned short m1;      //Should equal 0xFFFF
    char u1[8];             //Unused-ignore
    unsigned int m2;        //Should equal 0xFEF82111
    unsigned char vmjr;     //Equal to 0x02, major version of DT4 spec
    unsigned char vmnr;     //Equal to 0x01, 0x02, or 0x03 minor version
    unsigned short size;    //Equal to header.dsize+6
};

//Type 0x001E
struct V3FileHeaderTuple{
    TupleHeader header;
    unsigned short ab;      //Absorption in units of 0.0001 dB/m (don't use)
    unsigned short sv;      //Sound velocity (should not be used)
    short tmp;              //Water temperature in units of 0.01 deg C
    unsigned short sa;      //Salinity in units of 0.01 ppt
    short tpow;             //Transmit power reduction factor in units of 0.1dB.  Zero or negative
    unsigned short nch;     //Number of channel descriptor tuples that should be present (if zero, file is corrupted)
    short tz;               //Timezone as offset from GMT in minutes.  Value of 32767 indicates unknown.
    unsigned short dst;     //Daylight savings flat.  1 indicates in effect, 0 indicates it is not.
    unsigned short size;    //Equal to header.dsize+6
};

//Type 0x0018
struct V2FileHeaderTuple{
    TupleHeader header;
    unsigned short ab;      //Absorption in units of 0.0001 dB/m (don't use)
    unsigned short sv;      //Sound velocity (should not be used)
    short tmp;              //Water temperature in units of 0.01 deg C
    unsigned short sa;      //Salinity in units of 0.01 ppt
    unsigned short nch;     //The number of channel descriptor tuples that should be present (if zero, file is corrupted)
    unsigned short size;    //Equal to header.dsize+6
};

struct EpromImage{
    short u1;               //Unused-ignore
    char sn[8];             //Unique serial number
    char u2[26];            //Unused-ignore
    unsigned int cald;      //Date and time transducer was calibrated in seconds since midnight, January 1, 1970 UTC
    char u3[12];            //Unused-ignore
    char tech[4];           //Initials of technican that calibrated
    short u4;               //Unused-ignore
    unsigned short sl;      //Source level in units of 0.1 dB (uPa@1m)
    int u5;                 //Unused-ignore
    short rs;               //Receiver sensitivity in units of 0.1 dB(counts/uPa)
    char u6[10];            //Unused-ignore
    short rsw;              //Receiver sensitivity for wide beam (for dual-beam) in units of 0.1 DB(counts/uPa)
    short u7;               //Unused-ignore
    char pdpy;              //Sign of split-beam y-axis element separation. Zero is positive, nonzero is negative
    char pdpx;              //Sign of split-beam x-axis element separation. Zero is positive, nonzero is negative
    unsigned short nf;      //Noise floor of transducer in counts
    unsigned short trtype;  //Transducer type (0 single-beam, 3 dual-beam, 4 split-beam)
    unsigned int fq;        //Frequency of transducer in Hz
    unsigned short pdy;     //Absolute value of split-beam y-axis element separation in units of 0.01 mm (pdpy gives sign)
    unsigned short pdx;     //Absolute value of split-beam x-axis element separation in units of 0.01 mm (pdpx gives sign)
    char phpy;              //Split-beam y-axis element polarity (+1 or -1)
    char phpx;              //Split-beam x-axis element polarity (+1 or -1)
    short aoy;              //Split-beam y-axis angle offset, signed, in units of 0.01 deg
    short aox;              //Split-beam x-axis angle offset, signed, in units of 0.01 deg
    unsigned char bwy;      //y-axis (minor axis) -3 dB one-way beamwidth for main element in units of 0.1 deg
    unsigned char bwx;      //x-axis (major axis) -3 dB one-way beamwidth for main element in units of 0.1 deg
    unsigned int smpr;      //Rate at which samples were collected, in Hz.  Closely related to sp in channel descriptor
    unsigned char bwwy;     //y-axis (minor axis) -3DB one-way beamwidth for wide-beam or phase elements in units of 0.1 deg
    unsigned char bwwx;     //x-axis (minor axis) -3DB one-way beamwidth for wide-beam or phase elements in units of 0.1 deg
    unsigned short phy;     //Split-beam y-axis phase aperture in units of 0.1 deg
    unsigned short phx;     //Split beam x-axis phase aperture in units of 0.1 deg
    char u8[16];            //Unused-ignore
};

//Type 0x0012
struct ChannelDescriptorTuple{
    unsigned short ch;      //Channel label
    int np;                 //The number of pings on the channel present in the file
    unsigned short spp;     //Samples per ping
    unsigned short sp;      //Sample period. Nanosecodes between successive samples. If <50,000 then this is period, if >=50,000, there are 100*(65536-X) nanoseconds beween samples
    short u1;               //Unused - ignore
    unsigned short pud;     //Duration of transmitted pulse in microseconds (zero if collected passively)
    unsigned short pp;      //Ping period, milliseconds between pings as requested, not necessarily achieved.
    unsigned short ib;      //Initial blanking.  Number of samples skipped before recording
    short u2;               //Unused - ignore
    short th;               //Data collection threshold in units of 0.01 dB
    EpromImage rxee;        //Receiver EEPROM image
    char u3[128];           //Unused-ignore
    short corr;             //User-defined calibration correction in units of 0.01 dB.
    unsigned short u4;      //Unused-ignore - ***commented out because size was only 280 in example file***
    unsigned short size;    //Equal to header dsize+6
};

//Extend description tuple for DT4v2.3
//Type 0x0036
struct EChannelDescriptorTuple{
    unsigned short ch;      //Channel number
    short corrwide;         //User-defined calibration correction in units of 0.01 dB for wide-beam for dual-beam
    unsigned short thtyp;   //Equal to 30 if data was collected with Visual Aquisistion 4 or 5, 20 if data collected with linear threshold mode
    unsigned short putyp;   //Equal to 0 if data was collected in passive mode or 1 if collected in active mode
    float dpt;              //Depth in meters for transducer
    float ph;               //pH value for this transducer
    unsigned short size;    //Equal to header dsize+6
};

//Type 0x0015=single-beam, 0x001C=dual-beam, 0x001D=split-beam
//Note this doesn't contain the last two elements.  There is the array of data which is RLE-compressed samples
//and the size which is dsize+4.  These couldn't be included because the data array is of variable size and can't be
//determined until after the number of samples is read.
struct PingTupleHeader{
    unsigned short ch;      //Channel number
    unsigned int pn;        //Ping number
    unsigned int ptm;       //Elapsed time in milliseconds
    unsigned short ns;      //Number of samples in RLE-compressed form
};

//Type 0x000F or 0x0020
//For tsrc, 0x00=no source, 0x02=system realtime clock, 0x11 or 0x07=GPS system, other=unknown
struct TimeTuple{
    unsigned int time;      //Calendar time, whole-second part
    unsigned char tsrc;     //Flag indicating source of the time information
    unsigned char ss;       //Calendar-time, sub-second part
    unsigned int etm;       //Elapesed system time in milliseconds
    unsigned short size;    //dsize+6
};

//Type 0x000E
//psrc, 0x00=no position source, 0x11=position came from GPS, other=unknown
struct PositionTuple{
    int lat;                //Latitude units 0.00001 minutes of arc
    int lon;                //Longitude units 0.00001 minutes of arc
    unsigned char psrc;     //Flag indicating source of position
    char u1;                //Unused-ignore
    unsigned int etm;       //System time in milliseconds (only present in DT4v2.3
    float alt;              //Altudude in meters, re MSL (as in NMEA GGA sentence). Only present in DT4v2.3. 0 if not known
    unsigned short size;    //dsize+6
};

//Type 0x0011
struct NavigationStringTuple{

};

//type 0x0030
struct TimestampedNavigationStringTuple{
    unsigned short strlen;  //Length of string data in bytes including terminating null character
};

//Type 0x0031
struct TransducerOrientationTuple{
    short u1;               //Unused-ignore
    unsigned short ch;      //Channel number this refers to
    unsigned int etm;       //System time in milliseconds
    short u2;               //Unused-ignore
    float Q0;
    float Q1;
    float Q2;
    float Q3;
    float BN;
    float BE;
    float BD;
    float XN;
    float XE;
    float XD;
    float YN;
    float YE;
    float YD;
    unsigned short size;    //dsize+6
};

//Type 0x0032
struct BottomPickTuple{
    unsigned short ch;      //Channel number
    unsigned int pn;        //Ping number
    unsigned int etm;       //System time in milliseconds
    unsigned short valid;   //Flag indicating whether a bottom pick was found
    unsigned int samplenum; //Sample number of pick
    float range;            //Range to bottom in meters
    unsigned short size;    //dsize+6
};

//Type 0x0033
//This structure does not contain the echo data or the end size because the number of echoes is not known until after the number of echoes is read
struct SingleEchoesTuple{
    unsigned short ch;      //Channel number
    unsigned int pn;        //Ping number
    unsigned int etm;       //System time in milliseconds
    unsigned short numechoes;//number of echoes in this ping (can be zero)
};

struct EchoData{
    unsigned int echoid;    //index of the echo or echo id number
    float range_m;          //Range to the start in meters
    unsigned int range_samp;//Range to the start in samples
    float tsuncomp;         //Uncompensated TS of the echo
    float tscomp;           //Compensated TS for echo in split-beam
    float anglex;           //X-angle
    float angley;           //Y-angle
    float sdanglex;         //Standard deviation of x-angle
    float sdangley;         //Standard deviation of y-angle
    int u1;                 //Unused-ignore
    unsigned int echolength;    //Length of echo in samples
    unsigned int u2;        //Unused-ignore
    unsigned int u3;        //Unused-ignore

};

//Type 0x0034
//This structure does not contain the comment data or end size because the length of the string is not known until after the number of bytes is read
struct CommentTuple{
    unsigned short ch;      //Channel number
    unsigned int pn;        //Ping number
    unsigned int etm;       //System time in milliseconds
    short latnumdecplaces;  //Precision of latitude value
    short lonnumdecplaces;  //Precision of longitude value
    double lat;             //Latitude in degrees
    double lon;             //Longitude in degrees
    unsigned short numbytes; //number of bytes in the comment string
};

//Type 0xFFFE
struct EndOfFileTuple{
    unsigned short size;    //dsize+6
};
#pragma pack()

class BiosonicsData: public SonarData
{
    Q_OBJECT
    int numChannels;
    ChannelDescriptorTuple *channels;
    QString fileVersion;
    float frequency,temp;
    short tz;
    unsigned short dst;
public:
    BiosonicsData();
    ~BiosonicsData() override;
    float getTemperature() override;
protected:
    void emitConfiguration();
    PingList* indexFile(FILE *newFile) override;
    void readConfiguration(FILE *newFile) override;
    void readData(FILE *newFile) override;
    void readSingleBeam(FILE *newFile, ushort ns, int pingNumber);
    void readDualSplitBeam(FILE *newFile, ushort ns, int pingNumber, bool splitbeam);
    void readTimes(FILE *newFile);
private:
    void readChannels(FILE *newFile);
    ushort *singleBeamRleExpand(ushort *samp, ushort spp, ushort ns);
    uint *dualOrSplitBeamRleExpand(uint *samp, ushort spp, ushort ns);
    uint decode412FloatingPoint(ushort x);
    double countsToSv(uint x, ushort sl, short rs, short tpow, double r, double a, double c,
                      ushort pud, uchar bwy, uchar bwx, short corr);
    double countsToTS(uint x, ushort sl, short rs, short tpow, double r, double a, short corr);
    double countsToPressure(uint x, short rs);
    double pressureGenerated(ushort sl, short tpow);
    double decodeAngle(char k, ushort ph, char php, short ao, ushort pd, uchar pdp, double r);
};

#endif // BIOSONICSDATA_H
