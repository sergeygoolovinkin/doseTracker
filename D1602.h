#ifndef D1602_H
#define D1602_H
#include <QObject>
#include <QThread>
#include <QMap>
#include <QPair>
#include <QDateTime>
#include "transport\irda\irdatransport.h"

//общая информация об устройстве
struct DosimeterInfo
{
    QString name;
    int serialNum;
    QDateTime creation;
    quint8 firmwareMod;

    DosimeterInfo(): serialNum(0), firmwareMod(0) {}
};

//история событий
//! Тип события
enum DosimeterEventType
{
    ValueMED_Pm = 0x01,
    ValueED_Pm = 0x02,
    Time_Pm = 0x03,
    OverloadByMED_Pm = 0x04,
    OverloadRemoved_Pm = 0x05,
    ExceedMED1Threshold_Pm = 0x06,
    ExceedMED2Threshold_Pm = 0x07,
    LowerMED1Threshold_Pm = 0x08,
    LowerMED2Threshold_Pm = 0x09,
    ExceedED1Threshold_Pm = 0x0A,
    ExceedED2Threshold_Pm = 0x0B,
    ResetED_Pm = 0x0C,
    ErrorInDevice_Pm = 0x0D,
    PartialDischarge_Pm = 0x0E,
    ResetCPU_Pm = 0x0F
};

//! Канал (альфа, бета, гамма, нейтронный)
enum DoseChannel
{
    Alpha_Pm = 0,
    Beta_Pm,
    Gamma_Pm,
    Neutron_Pm
};

struct DosimeterEvent
{
    DosimeterEventType type;
    DoseChannel channel;
    QDateTime time;
    float value; //в миллизивертах
};

//настройки прибора
enum Indication
{
    NoIndication = 0,
    CurrentTimeIndication,
    EDAccumulation,
    MEDStatistic
};

struct DeviceSettings
{
    virtual ~DeviceSettings() {}
};

//////////////// Polimaster ////////////////////
struct PolimasterSettings: public DeviceSettings
{
    struct
    {
        bool med;
        bool ed;
    } signal;

    struct
    {
        double med1;
        double med2;
        double ed1;
        double ed2;
    } threshold;

    struct
    {
        bool writeED;
        bool writeMED;
        quint16 step;
        bool isCycle;
    } history;

    struct
    {
        bool med;
        bool ed;
        bool serial;
        bool alarm;
        bool timer;
        bool stopwatch;
        bool clock;
    } indication;

    struct
    {
        bool threshold1;
        bool threshold2;
        Indication type;
    } medIndication;

    struct
    {
        bool threshold1;
        bool threshold2;
        bool reset;
        Indication type;
        bool allowReset;
    } edIndication;

    PolimasterSettings()
    {
        signal.ed = true;
        signal.med = true;
        threshold.ed1 = 0.001;
        threshold.ed2 = 0.001;
        threshold.med1 = 5000;
        threshold.med2 = 5000;
        history.writeED = true;
        history.writeMED = true;
        history.isCycle = true;
        history.step = 60;
        indication.alarm = true;
        indication.clock = true;
        indication.ed = true;
        indication.med = true;
        indication.serial = true;
        indication.stopwatch = true;
        indication.timer = true;
        medIndication.threshold1 = true;
        medIndication.threshold2 = true;
        medIndication.type = CurrentTimeIndication;
        edIndication.allowReset = true;
        edIndication.reset = true;
        edIndication.threshold1 = true;
        edIndication.threshold2 = true;
        edIndication.type = EDAccumulation;
    }
};

class D1602 : public QObject
{
public:
    D1602();
    ~D1602();

    bool isPolymaster() const {return true;}

    bool connect();
    void disconnect();
    bool readInfo(DosimeterInfo& info); //todo: тип
    QDateTime readTime();
    bool writeTime(const QDateTime& dateTime);

    void writeDateTimeAndAlarm() {} //todo: тип и аргументы
    void readTimeCorrection() {} //todo: тип и аргументы
    void writeTimeCorrection() {} //todo: тип и аргументы

    bool readHistory(QList<DosimeterEvent>& history, bool first);
    bool clearHistory();

    bool readSettings(DeviceSettings&);
    bool writeSettings(const DeviceSettings&, bool onlyUser);

    bool readAccumulatedED(double& level);
    bool resetAccumulatedED();

    QDateTime debug_readTimeLabel();

private:
    bool readSettings(PolimasterSettings& settings);
    bool writeSettings(const PolimasterSettings& settings);

private:
#ifdef EMULATE_DEVICE
    PolimasterSettings cachedSettings;
#endif
    QDateTime historyBasetime;

protected:
    IrDATransport transport;
    bool sendCmdAndCheckResp(const char* cmd, int cmdSize, const char* resp, int respSize);

};


#endif // D1603_H
