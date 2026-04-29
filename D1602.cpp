#include "D1602.h"
#include <QByteArray>

bool D1602::sendCmdAndCheckResp(const char* cmd, int cmdSize, const char* resp, int respSize)
{
#ifdef EMULATE_DEVICE
    return true;
#else
    QByteArray request = QByteArray::fromRawData(cmd, cmdSize);
    if (!transport.send(request))
        return false;

    QByteArray response;
    if (!transport.receive(response, respSize))
        return false;
    return (0 == memcmp(resp, response.constData(), respSize));
#endif
}


#define DEV_NAME QLatin1String("PM1603")
#define BASE_TIME QDateTime(QDate(2000, 1, 1))


    int bcd2int(char bcd)
    {
        unsigned char ubcd = static_cast<unsigned char>(bcd);
        return (ubcd & 0x0f) + 10 * ((ubcd & 0xf0) >> 4);
    }

    float FPP_To_Float(quint8* ptr, quint8 len)
    {
      if (len > 4)
        len = 4;

      quint8 fpp_bytes[4] = {0, 0, 0, 0};
      fpp_bytes[3] = ((*ptr) & 0x80) + (*(ptr + 1) >> 1);
      fpp_bytes[2] = ((*ptr) & 0x7F) + ((*(ptr + 1) & 0x01) << 7);

      if (len > 2)
      {
        if (len == 3)
          fpp_bytes[1] = *(ptr + 2);
        else if (len == 4)
        {
          fpp_bytes[1] = *(ptr + 3);
          fpp_bytes[0] = *(ptr + 2);
        }
      }

      float float_bytes = *(reinterpret_cast<float *>(fpp_bytes));
      float_bytes /= 2; // caused by -127 in 754 and -128 in TI
      return float_bytes;
    }

    quint32 Float_To_FPP(float float_value)
    {
        float_value *= 2;
        quint8* float_bytes = reinterpret_cast<quint8*>(&float_value);
        quint32 fpp_value = 0;
        quint8* fpp_bytes = reinterpret_cast<quint8*>(&fpp_value);
        fpp_bytes[3] = float_bytes[1];
        fpp_bytes[2] = float_bytes[0];
        fpp_bytes[0] = (float_bytes[3] & 0x80) | (float_bytes[2] & 0x7F);
        fpp_bytes[1] = ((float_bytes[3] & 0x7f) << 1) | ((float_bytes[2] & 0x80) >> 7);

        return fpp_value;
    }


D1602::D1602(): historyBasetime(BASE_TIME)
{
#ifdef EMULATE_DEVICE
    cachedSettings.edIndication.reset = false;
    cachedSettings.signal.ed = false;
#endif
}

D1602::~D1602()
{
}

bool D1602::connect()
{
    disconnect();
#ifdef EMULATE_DEVICE
    transport.connect(DEV_NAME); //не проверяем результат, но выполняем код connect, для отладки
#else
    if (!transport.connect(DEV_NAME))
        return false;
#endif

    const char cmd[] = {(char)0x80, 0x00, 0x12, 0x10, 0x00, 0x08, 0x00, 0x70, 0x00,
                        0x0B, 0x44, 0x6F, 0x73, 0x69, 0x6D, 0x65, 0x74, 0x72};
    const int cmdSize = sizeof(cmd) / sizeof(cmd[0]);
    const char resp[] = {(char)0xA0, 0x00, 0x0C, 0x10, 0x00, 0x00, 0x40, (char)0xF0, 0x00, 0x00, 0x16, 0x21};
    const int respSize = sizeof(resp) / sizeof(resp[0]);
    return sendCmdAndCheckResp(cmd, cmdSize, resp, respSize);
}

void D1602::disconnect()
{
    const char cmd[] = {(char)0x81, 0x00, 0x03};
    const int cmdSize = sizeof(cmd) / sizeof(cmd[0]);
    const char resp[] = {(char)0xA0, 0x00, 0x03};
    const int respSize = sizeof(resp) / sizeof(resp[0]);
    sendCmdAndCheckResp(cmd, cmdSize, resp, respSize);
    transport.disconnect();
}

bool D1602::readInfo(DosimeterInfo& info)
{
#ifdef EMULATE_DEVICE
    info.name = DEV_NAME;
    info.serialNum = 9876;//qrand() % 9999 + 1;
    info.creation = QDateTime::currentDateTime();
    info.firmwareMod = 0x3A;
#else
    const char cmd[] = {(char)0x83, 0x00, 0x05, (char)0xB1, 0x01};
    const int cmdSize = sizeof(cmd) / sizeof(cmd[0]);
    const char resp[] = {(char)0xA0, 0x00, 0x0C, 0x72, 0x00, 0x09};
    const int respSize = sizeof(resp) / sizeof(resp[0]);
    if (!sendCmdAndCheckResp(cmd, cmdSize, resp, respSize))
        return false;
    QByteArray encodedInfo;
    if (!transport.receive(encodedInfo, 6))
        return false;
    info.name = DEV_NAME;
    info.serialNum = 10000 * bcd2int(encodedInfo[3]) + 100 * bcd2int(encodedInfo[0]) + bcd2int(encodedInfo[1]);
    info.creation = QDateTime(QDate(2000 + bcd2int(encodedInfo[2]), bcd2int(encodedInfo[4]), 1), QTime(0, 0));
    info.firmwareMod = encodedInfo[5];
#endif
    return true;
}

#define YEAR_OFFSET 30 //todo: remove

QDateTime D1602::readTime()
{
#ifdef EMULATE_DEVICE
    return QDateTime::currentDateTime();
#else
    QDateTime dt;
    const char cmd[] = {(char)0x83, 0x00, 0x05, (char)0xB1, 0x11};
    const int cmdSize = sizeof(cmd) / sizeof(cmd[0]);
    const char resp[] = {(char)0xA0, 0x00, 0x08, (char)0xF2};
    const int respSize = sizeof(resp) / sizeof(resp[0]);
    if (sendCmdAndCheckResp(cmd, cmdSize, resp, respSize))
    {
        QByteArray encodedTime;
        if (transport.receive(encodedTime, 4))
        {
            uint secs = (static_cast<uint>(encodedTime[0]) & 0xff) | ((static_cast<uint>(encodedTime[1]) << 8) &0xff00) |
                        ((static_cast<uint>(encodedTime[2]) << 16) & 0xff0000) | ((static_cast<uint>(encodedTime[3]) << 24) & 0xff000000);
            dt = QDateTime::fromTime_t(secs).addYears(YEAR_OFFSET);
        }
    }
    return dt;
#endif
}

bool D1602::writeTime(const QDateTime& dateTime)
{
#ifdef EMULATE_DEVICE
    return true;
#else
    char cmd[] = {(char)0x82, 0x00, 0x0A, (char)0xB1, 0x11, (char)0xF2, 0x00, 0x00, 0x00, 0x00};
    const int cmdSize = sizeof(cmd) / sizeof(cmd[0]);
    const char resp[] = {(char)0xA0, 0x00, 0x03};
    const int respSize = sizeof(resp) / sizeof(resp[0]);

    uint secs = dateTime.addYears(-YEAR_OFFSET).toTime_t();
    cmd[6] = static_cast<char>(secs & 0xff);
    cmd[7] = static_cast<char>((secs >> 8) & 0xff);
    cmd[8] = static_cast<char>((secs >> 16) & 0xff);
    cmd[9] = static_cast<char>((secs >> 24) & 0xff);

    return sendCmdAndCheckResp(cmd, cmdSize, resp, respSize);
#endif
}

bool D1602::readHistory(QList<DosimeterEvent>& history, bool first)
{
    const char cmdFirst[] = {(char)0x83, 0x00, 0x05, (char)0xB1, 0x40};
    const int cmdFirstSize = sizeof(cmdFirst) / sizeof(cmdFirst[0]);
    const char cmdNext[] = {(char)0x83, 0x00, 0x03};
    const int cmdNextSize = sizeof(cmdNext) / sizeof(cmdNext[0]);

    const char* cmd = first ? cmdFirst : cmdNext;
    const int cmdSize = first ? cmdFirstSize : cmdNextSize;

    QByteArray cmdArray = QByteArray::fromRawData(cmd, cmdSize);
    if (!transport.send(cmdArray))
        return false;
    QByteArray response;
    if (!transport.receive(response, 5))
        return false;

    const char respNotLast[] = {(char)0x90, 0x00, 0x36, (char)0x72, 0x00};
    const int respNotLastSize = sizeof(respNotLast) / sizeof(respNotLast[0]);
    int packetSize = 48;
    bool wasLast = false;
    if (0 == memcmp(respNotLast, response.constData(), respNotLastSize))
    {
        if (!transport.receive(response, 1) || response.at(0) != 0x33)
            return false;
    }
    else if (response.at(0) == (char)0xA0 && response.at(1) == 0x00) //последний пакет?
    {
        if (response.at(3) != 0x72 || response.at(4) != 0x00)
            return false;
        packetSize = response.at(2);
        wasLast = true;
    }
    else
        return false;

    QByteArray packets;
    if (!transport.receive(packets, packetSize))
        return false;

    for (int i = 0; i < packetSize; i += 8)
    {
        DosimeterEventType type = static_cast<DosimeterEventType>(packets[i] & 0x0f);
        if (Time_Pm == type)
        {
            quint32 timelabel = ((static_cast<quint32>(packets.at(i + 4))) & 0xff) |
                                (((static_cast<quint32>(packets.at(i + 5))) << 8) & 0xff00) |
                                (((static_cast<quint32>(packets.at(i + 6))) << 16) & 0xff0000) |
                                (((static_cast<quint32>(packets.at(i + 7))) << 24) & 0xff000000);
            historyBasetime = BASE_TIME.addSecs(timelabel);
        }
        else
        {
            history.append(DosimeterEvent());
            DosimeterEvent& last = history.last();
            last.type = type;
            last.channel = Gamma_Pm;
            quint32 delta = ((static_cast<quint32>(packets.at(i + 1))) & 0xff) |
                            (((static_cast<quint32>(packets.at(i + 2))) << 8) & 0xff00) |
                            (((static_cast<quint32>(packets.at(i + 3))) << 16) & 0xff0000);
            last.time = historyBasetime.addSecs(delta);
            switch (type)
            {
                case ValueMED_Pm:
                case ValueED_Pm:
                case OverloadByMED_Pm:
                case OverloadRemoved_Pm:
                case ExceedMED1Threshold_Pm:
                case ExceedMED2Threshold_Pm:
                case LowerMED1Threshold_Pm:
                case LowerMED2Threshold_Pm:
                case ExceedED1Threshold_Pm:
                case ExceedED2Threshold_Pm:
                case ResetED_Pm:
                    last.value = FPP_To_Float(reinterpret_cast<quint8*>(packets.data() + i + 4), 4) * 1000; //мЗв
                    break;

                case ErrorInDevice_Pm:
                    last.value = packets[i + 4];
                    break;

                case PartialDischarge_Pm:
                    last.value = static_cast<quint32>(packets[i + 4] | (packets[i + 5] << 8));
                    break;

                case ResetCPU_Pm:
                    last.value = 0;
                    break;
            }
        }
    }

    return !wasLast;
}

bool D1602::clearHistory()
{
    const char cmd[] = {(char)0x82, 0x00, 0x0A, (char)0xB1, 0x42};
    const int cmdSize = sizeof(cmd) / sizeof(cmd[0]);
    const char resp[] = {(char)0xA0, 0x00, 0x03};
    const int respSize = sizeof(resp) / sizeof(resp[0]);
    return sendCmdAndCheckResp(cmd, cmdSize, resp, respSize);
}

bool D1602::readSettings(DeviceSettings& settings)
{
#ifdef EMULATE_DEVICE
    dynamic_cast<PolimasterSettings&>(settings) = cachedSettings;
    return true;
#else
    return readSettings(dynamic_cast<PolimasterSettings&>(settings));
#endif
}

bool D1602::writeSettings(const DeviceSettings& settings, bool /*onlyUser*/)
{
#ifdef EMULATE_DEVICE
    cachedSettings = dynamic_cast<const PolimasterSettings&>(settings);
    return true;
#endif
    return writeSettings(dynamic_cast<const PolimasterSettings&>(settings));
}

bool D1602::readAccumulatedED(double& level)
{
#ifdef EMULATE_DEVICE
    level = 1.436;
    return true;
#else
    const char cmd[] = {(char)0x83, 0x00, 0x05, (char)0xB1, 0x37};
    const int cmdSize = sizeof(cmd) / sizeof(cmd[0]);
    const char resp[] = {(char)0xA0, 0x00, 0x08, (char)0xF2};
    const int respSize = sizeof(resp) / sizeof(resp[0]);
    if (!sendCmdAndCheckResp(cmd, cmdSize, resp, respSize))
        return false;

    QByteArray value;
    if (!transport.receive(value, 4))
        return false;

    /*char float_char[4];
    float_char[0] = value[3];
    float_char[1] = value[2];
    float_char[2] = value[1];
    float_char[3] = value[0];*/

    level = FPP_To_Float(reinterpret_cast<quint8*>(value.data()), 4) * 1000; //мЗв
    return true;
#endif
}

bool D1602::resetAccumulatedED()
{
#ifdef EMULATE_DEVICE
    return true;
#else
    const char cmd[] = {(char)0x82, 0x00, 0x05, (char)0xB1, 0x39};
    const int cmdSize = sizeof(cmd) / sizeof(cmd[0]);
    const char resp[] = {(char)0xA0, 0x00, 0x03};
    const int respSize = sizeof(resp) / sizeof(resp[0]);
    return sendCmdAndCheckResp(cmd, cmdSize, resp, respSize);
#endif
}


bool D1602::readSettings(PolimasterSettings& settings)
{
    {
        const char cmd[] = {(char)0x83, 0x00, 0x05, (char)0xB1, 0x05};
        const int cmdSize = sizeof(cmd) / sizeof(cmd[0]);
        const char resp[] = {(char)0xA0, 0x00, 0x08, 0x72, 0x00, 0x05};
        const int respSize = sizeof(resp) / sizeof(resp[0]);
        if (!sendCmdAndCheckResp(cmd, cmdSize, resp, respSize))
            return false;

        QByteArray response;
        if (!transport.receive(response, 2))
            return false;
        quint16 jobStatus = *(reinterpret_cast<quint16*>(response.data()));

        settings.signal.med = jobStatus & 0x0001;
        settings.signal.ed = jobStatus & 0x0002;
        settings.edIndication.allowReset = jobStatus & 0x0008;
        settings.history.writeMED = jobStatus & 0x0100;
        settings.history.writeED = jobStatus & 0x0200;
        settings.history.isCycle = (jobStatus & 0x0400) == 0;
    }
    {
        const char cmd[] = {(char)0x83, 0x00, 0x05, (char)0xB1, (char)0x97};
        const int cmdSize = sizeof(cmd) / sizeof(cmd[0]);
        const char resp[] = {(char)0xA0, 0x00, 0x05, (char)0xB2};
        const int respSize = sizeof(resp) / sizeof(resp[0]);
        if (!sendCmdAndCheckResp(cmd, cmdSize, resp, respSize))
            return false;

        QByteArray response;
        if (!transport.receive(response, 1))
            return false;
        quint8 indication = *(reinterpret_cast<quint8*>(response.data()));

        settings.indication.med = indication & 0x01;
        settings.indication.ed = indication & 0x02;
        settings.indication.serial = indication & 0x04;
        settings.indication.alarm = indication & 0x10;
        settings.indication.timer = indication & 0x20;
        settings.indication.stopwatch = indication & 0x40;
        settings.indication.clock = indication & 0x80;
    }
    {
        const char cmd[] = {(char)0x83, 0x00, 0x05, (char)0xB1, (char)0x99};
        const int cmdSize = sizeof(cmd) / sizeof(cmd[0]);
        const char resp[] = {(char)0xA0, 0x00, 0x05, (char)0xB2};
        const int respSize = sizeof(resp) / sizeof(resp[0]);
        if (!sendCmdAndCheckResp(cmd, cmdSize, resp, respSize))
            return false;

        QByteArray response;
        if (!transport.receive(response, 1))
            return false;
        quint8 mode = *(reinterpret_cast<quint8*>(response.data()));

        settings.medIndication.threshold1 = mode & 0x02;
        settings.medIndication.threshold2 = mode & 0x04;
    }
    {
        const char cmd[] = {(char)0x83, 0x00, 0x05, (char)0xB1, (char)0xA8};
        const int cmdSize = sizeof(cmd) / sizeof(cmd[0]);
        const char resp[] = {(char)0xA0, 0x00, 0x05, (char)0xB2};
        const int respSize = sizeof(resp) / sizeof(resp[0]);
        if (!sendCmdAndCheckResp(cmd, cmdSize, resp, respSize))
            return false;

        QByteArray response;
        if (!transport.receive(response, 1))
            return false;
        quint8 mode = *(reinterpret_cast<quint8*>(response.data()));

        settings.medIndication.type = NoIndication;
        if (mode & 0x01)
            settings.medIndication.type = MEDStatistic;
        else if (mode & 0x04)
            settings.medIndication.type = CurrentTimeIndication;
    }
    {
        const char cmd[] = {(char)0x83, 0x00, 0x05, (char)0xB1, (char)0xA7};
        const int cmdSize = sizeof(cmd) / sizeof(cmd[0]);
        const char resp[] = {(char)0xA0, 0x00, 0x05, (char)0xB2};
        const int respSize = sizeof(resp) / sizeof(resp[0]);
        if (!sendCmdAndCheckResp(cmd, cmdSize, resp, respSize))
            return false;

        QByteArray response;
        if (!transport.receive(response, 1))
            return false;
        quint8 mode = *(reinterpret_cast<quint8*>(response.data()));

        settings.edIndication.threshold1 = mode & 0x02;
        settings.edIndication.threshold2 = mode & 0x04;
        settings.edIndication.reset = mode & 0x08;
    }
    {
        const char cmd[] = {(char)0x83, 0x00, 0x05, (char)0xB1, (char)0xA9};
        const int cmdSize = sizeof(cmd) / sizeof(cmd[0]);
        const char resp[] = {(char)0xA0, 0x00, 0x05, (char)0xB2};
        const int respSize = sizeof(resp) / sizeof(resp[0]);
        if (!sendCmdAndCheckResp(cmd, cmdSize, resp, respSize))
            return false;

        QByteArray response;
        if (!transport.receive(response, 1))
            return false;
        quint8 mode = *(reinterpret_cast<quint8*>(response.data()));

        settings.edIndication.type = NoIndication;
        if (mode & 0x01)
            settings.edIndication.type = EDAccumulation;
        else if (mode & 0x08)
            settings.edIndication.type = CurrentTimeIndication;
    }
    {
        const char cmd[] = {(char)0x83, 0x00, 0x05, (char)0xB1, 0x21};
        const int cmdSize = sizeof(cmd) / sizeof(cmd[0]);
        const char resp[] = {(char)0xA0, 0x00, 0x08, (char)0xF2};
        const int respSize = sizeof(resp) / sizeof(resp[0]);
        if (!sendCmdAndCheckResp(cmd, cmdSize, resp, respSize))
            return false;

        QByteArray response;
        if (!transport.receive(response, 4))
            return false;
        settings.threshold.med1 = FPP_To_Float(reinterpret_cast<quint8*>(response.data()), 4) * 1000; //мЗв
    }
    {
        const char cmd[] = {(char)0x83, 0x00, 0x05, (char)0xB1, 0x22};
        const int cmdSize = sizeof(cmd) / sizeof(cmd[0]);
        const char resp[] = {(char)0xA0, 0x00, 0x08, (char)0xF2};
        const int respSize = sizeof(resp) / sizeof(resp[0]);
        if (!sendCmdAndCheckResp(cmd, cmdSize, resp, respSize))
            return false;

        QByteArray response;
        if (!transport.receive(response, 4))
            return false;
        settings.threshold.med2 = FPP_To_Float(reinterpret_cast<quint8*>(response.data()), 4) * 1000; //мЗв
    }
    {
        const char cmd[] = {(char)0x83, 0x00, 0x05, (char)0xB1, 0x32};
        const int cmdSize = sizeof(cmd) / sizeof(cmd[0]);
        const char resp[] = {(char)0xA0, 0x00, 0x08, (char)0xF2};
        const int respSize = sizeof(resp) / sizeof(resp[0]);
        if (!sendCmdAndCheckResp(cmd, cmdSize, resp, respSize))
            return false;

        QByteArray response;
        if (!transport.receive(response, 4))
            return false;
        settings.threshold.ed1 = FPP_To_Float(reinterpret_cast<quint8*>(response.data()), 4) * 1000; //мЗв
    }
    {
        const char cmd[] = {(char)0x83, 0x00, 0x05, (char)0xB1, 0x33};
        const int cmdSize = sizeof(cmd) / sizeof(cmd[0]);
        const char resp[] = {(char)0xA0, 0x00, 0x08, (char)0xF2};
        const int respSize = sizeof(resp) / sizeof(resp[0]);
        if (!sendCmdAndCheckResp(cmd, cmdSize, resp, respSize))
            return false;

        QByteArray response;
        if (!transport.receive(response, 4))
            return false;
        settings.threshold.ed2 = FPP_To_Float(reinterpret_cast<quint8*>(response.data()), 4) * 1000; //мЗв
    }
    {
        const char cmd[] = {(char)0x83, 0x00, 0x05, (char)0xB1, (char)0x98};
        const int cmdSize = sizeof(cmd) / sizeof(cmd[0]);
        const char resp[] = {(char)0xA0, 0x00, 0x08, 0x72, 0x00, 0x05};
        const int respSize = sizeof(resp) / sizeof(resp[0]);
        if (!sendCmdAndCheckResp(cmd, cmdSize, resp, respSize))
            return false;

        QByteArray response;
        if (!transport.receive(response, 2))
            return false;
        settings.history.step = *(reinterpret_cast<quint16*>(response.data()));
    }

    return true;
}

bool D1602::writeSettings(const PolimasterSettings& settings)
{
    {
        quint16 jobStatus = 0;
        if (settings.signal.med)
            jobStatus |= 0x0001;
        if (settings.signal.ed)
            jobStatus |= 0x0002;
        if (settings.edIndication.allowReset)
            jobStatus |= 0x0008;
        if (settings.history.writeMED)
            jobStatus |= 0x0100;
        if (settings.history.writeED)
            jobStatus |= 0x0200;
        if (!settings.history.isCycle)
            jobStatus |= 0x0400;

        char cmd[] = {(char)0x82, 0x00, 0x0A, (char)0xB1, 0x05, 0x72, 0x00, 0x05, 0, 0}; //2 байта под данные
        const int cmdSize = sizeof(cmd) / sizeof(cmd[0]);
        const char resp[] = {(char)0xA0, 0x00, 0x03};
        const int respSize = sizeof(resp) / sizeof(resp[0]);
        memcpy(cmd + cmdSize - sizeof(jobStatus), reinterpret_cast<quint8*>(&jobStatus), sizeof(jobStatus));
        if (!sendCmdAndCheckResp(cmd, cmdSize, resp, respSize))
            return false;
    }
    {
        quint8 indication = 0;
        if (settings.indication.med)
            indication |= 0x01;
        if (settings.indication.ed)
            indication |= 0x02;
        if (settings.indication.serial)
            indication |= 0x04;
        if (settings.indication.alarm)
            indication |= 0x10;
        if (settings.indication.timer)
            indication |= 0x20;
        if (settings.indication.stopwatch)
            indication |= 0x40;
        if (settings.indication.clock)
            indication |= 0x80;

        char cmd[] = {(char)0x82, 0x00, 0x07, (char)0xB1, (char)0x97, (char)0xB2, 0}; //один байт под данные
        const int cmdSize = sizeof(cmd) / sizeof(cmd[0]);
        const char resp[] = {(char)0xA0, 0x00, 0x03};
        const int respSize = sizeof(resp) / sizeof(resp[0]);
        memcpy(cmd + cmdSize - sizeof(indication), &indication, sizeof(indication));
        if (!sendCmdAndCheckResp(cmd, cmdSize, resp, respSize))
            return false;
    }
    {
        quint8 mode = 0;
        if (settings.medIndication.threshold1)
            mode |= 0x02;
        if (settings.medIndication.threshold2)
            mode |= 0x04;

        char cmd[] = {(char)0x82, 0x00, 0x07, (char)0xB1, (char)0x99, (char)0xB2, 0}; //один байт под данные
        const int cmdSize = sizeof(cmd) / sizeof(cmd[0]);
        const char resp[] = {(char)0xA0, 0x00, 0x03};
        const int respSize = sizeof(resp) / sizeof(resp[0]);
        memcpy(cmd + cmdSize - sizeof(mode), &mode, sizeof(mode));
        if (!sendCmdAndCheckResp(cmd, cmdSize, resp, respSize))
            return false;
    }
    {
        quint8 mode = 0x02;
        if (MEDStatistic == settings.medIndication.type)
            mode = 0x01;
        else if (MEDStatistic == settings.medIndication.type)
            mode = 0x04;

        char cmd[] = {(char)0x82, 0x00, 0x07, (char)0xB1, (char)0xA8, (char)0xB2, 0}; //один байт под данные
        const int cmdSize = sizeof(cmd) / sizeof(cmd[0]);
        const char resp[] = {(char)0xA0, 0x00, 0x03};
        const int respSize = sizeof(resp) / sizeof(resp[0]);
        memcpy(cmd + cmdSize - sizeof(mode), &mode, sizeof(mode));
        if (!sendCmdAndCheckResp(cmd, cmdSize, resp, respSize))
            return false;
    }
    {
        quint8 mode = 0;
        if (settings.edIndication.threshold1)
            mode |= 0x02;
        if (settings.edIndication.threshold2)
            mode |= 0x04;
        if (settings.edIndication.reset)
            mode |= 0x08;

        char cmd[] = {(char)0x82, 0x00, 0x07, (char)0xB1, (char)0xA7, (char)0xB2, 0}; //один байт под данные
        const int cmdSize = sizeof(cmd) / sizeof(cmd[0]);
        const char resp[] = {(char)0xA0, 0x00, 0x03};
        const int respSize = sizeof(resp) / sizeof(resp[0]);
        memcpy(cmd + cmdSize - sizeof(mode), &mode, sizeof(mode));
        if (!sendCmdAndCheckResp(cmd, cmdSize, resp, respSize))
            return false;
    }
    {
        quint8 mode = 0x04;
        if (EDAccumulation == settings.medIndication.type)
            mode = 0x01;
        else if (CurrentTimeIndication == settings.medIndication.type)
            mode = 0x08;

        char cmd[] = {(char)0x82, 0x00, 0x07, (char)0xB1, (char)0xA9, (char)0xB2, 0}; //один байт под данные
        const int cmdSize = sizeof(cmd) / sizeof(cmd[0]);
        const char resp[] = {(char)0xA0, 0x00, 0x03};
        const int respSize = sizeof(resp) / sizeof(resp[0]);
        memcpy(cmd + cmdSize - sizeof(mode), &mode, sizeof(mode));
        if (!sendCmdAndCheckResp(cmd, cmdSize, resp, respSize))
            return false;
    }
    {
        quint32 threshold = Float_To_FPP(settings.threshold.med1 / 1000 /*Зв*/);

        char cmd[] = {(char)0x82, 0x00, 0x0A, (char)0xB1, 0x21, (char)0xF2, 0, 0, 0, 0}; //четыре байта под данные
        const int cmdSize = sizeof(cmd) / sizeof(cmd[0]);
        const char resp[] = {(char)0xA0, 0x00, 0x03};
        const int respSize = sizeof(resp) / sizeof(resp[0]);
        memcpy(cmd + cmdSize - sizeof(threshold), reinterpret_cast<quint8*>(&threshold), sizeof(threshold));
        if (!sendCmdAndCheckResp(cmd, cmdSize, resp, respSize))
            return false;
    }
    {
        quint32 threshold = Float_To_FPP(settings.threshold.med2 / 1000 /*Зв*/);

        char cmd[] = {(char)0x82, 0x00, 0x0A, (char)0xB1, 0x22, (char)0xF2, 0, 0, 0, 0}; //четыре байта под данные
        const int cmdSize = sizeof(cmd) / sizeof(cmd[0]);
        const char resp[] = {(char)0xA0, 0x00, 0x03};
        const int respSize = sizeof(resp) / sizeof(resp[0]);
        memcpy(cmd + cmdSize - sizeof(threshold), reinterpret_cast<quint8*>(&threshold), sizeof(threshold));
        if (!sendCmdAndCheckResp(cmd, cmdSize, resp, respSize))
            return false;
    }
    {
        quint32 threshold = Float_To_FPP(settings.threshold.ed1 / 1000 /*Зв*/);

        char cmd[] = {(char)0x82, 0x00, 0x0A, (char)0xB1, 0x32, (char)0xF2, 0, 0, 0, 0}; //четыре байта под данные
        const int cmdSize = sizeof(cmd) / sizeof(cmd[0]);
        const char resp[] = {(char)0xA0, 0x00, 0x03};
        const int respSize = sizeof(resp) / sizeof(resp[0]);
        memcpy(cmd + cmdSize - sizeof(threshold), reinterpret_cast<quint8*>(&threshold), sizeof(threshold));
        if (!sendCmdAndCheckResp(cmd, cmdSize, resp, respSize))
            return false;
    }
    {
        quint32 threshold = Float_To_FPP(settings.threshold.ed2 / 1000 /*Зв*/);

        char cmd[] = {(char)0x82, 0x00, 0x0A, (char)0xB1, 0x33, (char)0xF2, 0, 0, 0, 0}; //четыре байта под данные
        const int cmdSize = sizeof(cmd) / sizeof(cmd[0]);
        const char resp[] = {(char)0xA0, 0x00, 0x03};
        const int respSize = sizeof(resp) / sizeof(resp[0]);
        memcpy(cmd + cmdSize - sizeof(threshold), reinterpret_cast<quint8*>(&threshold), sizeof(threshold));
        if (!sendCmdAndCheckResp(cmd, cmdSize, resp, respSize))
            return false;
    }
    {
        quint16 step = settings.history.step;

        char cmd[] = {(char)0x82, 0x00, 0x0A, (char)0xB1, (char)0x98, 0x72, 0x00, 0x05, 0, 0}; //два байта под данные
        const int cmdSize = sizeof(cmd) / sizeof(cmd[0]);
        const char resp[] = {(char)0xA0, 0x00, 0x03};
        const int respSize = sizeof(resp) / sizeof(resp[0]);
        memcpy(cmd + cmdSize - sizeof(step), reinterpret_cast<quint8*>(&step), sizeof(step));
        if (!sendCmdAndCheckResp(cmd, cmdSize, resp, respSize))
            return false;
    }
    return true;
}


QDateTime D1602::debug_readTimeLabel()
{
    const char cmdFirst[] = {(char)0x83, 0x00, 0x05, (char)0xB1, 0x40};
    const int cmdFirstSize = sizeof(cmdFirst) / sizeof(cmdFirst[0]);

    QByteArray cmdArray = QByteArray::fromRawData(cmdFirst, cmdFirstSize);
    if (!transport.send(cmdArray))
        return QDateTime();
    QByteArray response;
    if (!transport.receive(response, 5))
        return QDateTime();

    const char respNotLast[] = {(char)0x90, 0x00, 0x36, (char)0x72, 0x00};
    const int respNotLastSize = sizeof(respNotLast) / sizeof(respNotLast[0]);
    int packetSize = 48;
    if (0 == memcmp(respNotLast, response.constData(), respNotLastSize))
    {
        if (!transport.receive(response, 1) || response.at(0) != 0x33)
            return QDateTime();
    }
    else if (response.at(0) == (char)0xA0 && response.at(1) == 0x00) //последний пакет?
    {
        if (response.at(3) != 0x72 || response.at(4) != 0x00)
            return QDateTime();
        packetSize = response.at(2);
    }
    else
        return QDateTime();

    QByteArray packets;
    if (!transport.receive(packets, packetSize))
        return QDateTime();

    for (int i = 0; i < packetSize; i += 8)
    {
        DosimeterEventType type = static_cast<DosimeterEventType>(packets[i] & 0x0f);
        if (Time_Pm == type)
        {
            quint32 basetime = ((static_cast<quint32>(packets.at(i + 4))) & 0xff) |
                               (((static_cast<quint32>(packets.at(i + 5))) << 8) & 0xff00) |
                               (((static_cast<quint32>(packets.at(i + 6))) << 16) & 0xff0000) |
                               (((static_cast<quint32>(packets.at(i + 7))) << 24) & 0xff000000);
            return BASE_TIME.addSecs(basetime);
        }
    }
    return QDateTime();
}
