#include "transport_d1601.h"
#include "db.h"
#include <QDateTime>
#include <QDataStream>

Transport_D1601::Transport_D1601(QObject *parent) : QObject(parent)
{
    auto cnt = data.events.count();
}

void Transport_D1601::open()
{
    bool ret = false;

    // список COM портов
    QList<QextPortInfo> ports = QextSerialEnumerator::getPorts();

    if (!ports.isEmpty())
    {
        devName = "";
        foreach (QextPortInfo i, ports)
        {
#if defined(Q_OS_LINUX)
            if(i.friendName.indexOf("USB-serial") >= 0)
            {   // USB-Serial adapter 0
                // запоминаем номер COM порта
                devName = i.portName;
                break;
            }
#else
            if(i.friendName.indexOf("STMicroelectronics Virtual COM Port") >= 0)
            {   // Silicon Labs CP210x USB to UART Bridge (COM3)
                // запоминаем номер COM порта
                devName = i.portName;
                break;
            }
#endif
        }

        PortSettings settings = {BAUD115200, DATA_8, PAR_NONE, STOP_1, FLOW_OFF, 10};
        port = new QextSerialPort(devName, settings, QextSerialPort::EventDriven);
        QObject::connect(port, SIGNAL(readyRead()), this, SLOT(onDataAvailable()));
        port->open(QIODevice::ReadWrite);

        if (port->isOpen())
        {
            QObject::connect(port, SIGNAL(readyRead()), this, SLOT(onDataAvailable()));

            // синхронизируем время
            //syncDateTime();
            ret = true;
        }
    }

    emit resultReady(ret ? "openOK" : "openBad");
}

void Transport_D1601::close()
{
    if (port->isOpen())
        port->close();

    emit resultReady("closeOK");
}


/*******************************************************************************************************
 * протокол работы с внешним устройством
 *******************************************************************************************************/
// протокол работы с устройством Д-16-01
void Transport_D1601::onDataAvailable()
{
    QByteArray data = port->readAll();
    processNewData(data);
}

void Transport_D1601::processNewData(QByteArray data)
{
   // обработка пришедших данных
   if(procCMD == 0)
   {
       // начало обработки команды
       // ищем байт 0x40 начало ответа
       if(data.indexOf(0x40) >= 0)
       {
           procCMD = 1;
           recievedData.append(data.right(data.size() - data.indexOf(0x40)));
       }
   }
   else
   {
        recievedData.append(data);
   }

   // проверка что получили полный ответ
   if(IsAnswerFull(recievedData))
   {
       // если данные получены
       int l = static_cast<uchar>(recievedData[2]);
       l += ((static_cast<uchar>(recievedData[3])) << 8); //*256);
       l += ((static_cast<uchar>(recievedData[4])) << 16); //*65536);
       l += ((static_cast<uchar>(recievedData[5])) << 24);

       if((l + 7) == recievedData.size())
       {
           // сбрасываем приемный буфер
           recievedData.clear();
           procCMD = 0;
       }
       else
       {
           // отрезаем обработанную часть
           recievedData.remove(0, l + 7);
           // если в оставшейся части есть начало пакета
           if(recievedData.indexOf(0x40) >= 0)
           {
               procCMD = 1;
               recievedData.remove(0, recievedData.indexOf(0x40));
           }
           else
           {
               // сбрасываем приемный буфер
               recievedData.clear();
               procCMD = 0;
           }
       }
   }
}

bool Transport_D1601::IsAnswerFull(QByteArray cmdPacket)
{
    bool ret = false;
    QByteArray data;
    UserParams dataUser;
    InfoData   dataInfo;

    if(!(cmdPacket.size() > 0)) return ret;

    if(cmdPacket[0] == static_cast<char>(0x40))
    {
        if(cmdPacket.size() > 6)
        {
            // проверяем прочитали ли все байты
            int l = static_cast<uchar>(cmdPacket[2]);
            l += ((static_cast<uchar>(cmdPacket[3])) << 8); //*256);
            l += ((static_cast<uchar>(cmdPacket[4])) << 16); //*65536);
            l += ((static_cast<uchar>(cmdPacket[5])) << 24);

            if((l + 7) <= cmdPacket.size())
            {
                // данные пришли полностью, проверяем контрольную сумму

                // определение ответа
                switch(static_cast<uchar>(cmdPacket[1]))
                {
                case CLEAR:
                case WRITE:
                case READ:
                {
                    // ответ на команду READ: получили данные
                    QByteArray data;
                    data.setRawData(cmdPacket.constData() + 6, sizeof(UserParams));
                    memcpy(reinterpret_cast<quint8*>(&dataUser), reinterpret_cast<const char*>(data.data()), sizeof(UserParams));

                    // тип прибора слепыш
                    this->data.personal_number = dataUser.personalNumber;
                    // дата назначения
                    this->data.datetime = dataUser._assignmentDate;
                    ret = true;
                }
                    break;
                case READ_HISTORY:
                {
                    // получили журнал из прибора
                    //QByteArray data;
                    quint32 l = 0;
                    *(reinterpret_cast<quint8*>(&l))      = *(cmdPacket.constData() + 2);
                    *((reinterpret_cast<quint8*>(&l))+1)  = *(cmdPacket.constData() + 3);
                    *((reinterpret_cast<quint8*>(&l))+2)  = *(cmdPacket.constData() + 4);
                    *((reinterpret_cast<quint8*>(&l))+3)  = *(cmdPacket.constData() + 5);

                    data.setRawData(cmdPacket.constData() + 6, l);                   
                    //decodeJournal(data, journals[0]);
                    //mapJournalToUI(journals[0]);

                    QDataStream stream(&data, QIODevice::ReadOnly);
                    stream.setByteOrder(QDataStream::LittleEndian);
                    stream.setFloatingPointPrecision(QDataStream::SinglePrecision);
                    this->data.events.clear();

                    JournalRow row;

                    for(int i=0; i < data.count()/sizeof(JournalRow); ++i)
                    {
                        stream >> row.datetime;
                        stream >> row.Utest;
                        stream >> row.Utemp;
                        stream >> row.Upin;
                        stream >> row.Umop;
                        stream >> row.Temp;
                        stream >> row.Upin0;
                        stream >> row.Umop0;
                        QDateTime timestamp;
                        QDateTime t = QDateTime::currentDateTime();
                        QDateTime t2 = QDateTime::currentDateTimeUtc();
                        t.setTimeSpec(Qt::UTC);
                        qint64 offset = t2.secsTo(t);
                        timestamp.setTime_t(row.datetime - offset + 1);
                        this->data.events[timestamp] = QPair<double, int>(row.Upin0, Neutron);
                        timestamp.setTime_t(row.datetime - offset);
                        this->data.events[timestamp] = QPair<double, int>(row.Umop0, Gamma);
                    }

                    ret = true;
                }
                    break;
                case TT_READ_HISTORY:
                {
                    // получили журнал из прибора
                    //QByteArray data;
                    quint32 l = 0;
                    *(reinterpret_cast<quint8*>(&l))      = *(cmdPacket.constData() + 2);
                    *((reinterpret_cast<quint8*>(&l))+1)  = *(cmdPacket.constData() + 3);
                    *((reinterpret_cast<quint8*>(&l))+2)  = *(cmdPacket.constData() + 4);
                    *((reinterpret_cast<quint8*>(&l))+3)  = *(cmdPacket.constData() + 5);

                    data.setRawData(cmdPacket.constData() + 6, l);
                    //decodeJournal(data, journals[1]);
                    //mapJournalToUI(journals[1]);
                    ret = true;
                }
                    break;
                case TD_READ_HISTORY:
                {
                    // получили журнал из прибора
                    //QByteArray data;
                    quint32 l = 0;
                    *(reinterpret_cast<quint8*>(&l))      = *(cmdPacket.constData() + 2);
                    *((reinterpret_cast<quint8*>(&l))+1)  = *(cmdPacket.constData() + 3);
                    *((reinterpret_cast<quint8*>(&l))+2)  = *(cmdPacket.constData() + 4);
                    *((reinterpret_cast<quint8*>(&l))+3)  = *(cmdPacket.constData() + 5);

                    data.setRawData(cmdPacket.constData() + 6, l);
                    //decodeJournal(data, journals[2]);
                    //mapJournalToUI(journals[2]);
                    ret = true;
                }
                    break;
                case READ_HISTORY_LENGTH:
                    break;
 //               case CLEAR:
 //               {
 //                   // ответ на команду CLEAR: получили данные
 //                   QByteArray data;
 //                   data.setRawData(cmdPacket.constData() + 6, USER_PARAMS_SIZE);
 //                   decodeUserParams(data, dataUser);
 //                   mapUserParamsToUI(dataUser);
 //                   ret = true;
 //                   longOperationFinished(ret);
 //               }
 //                   break;
 //               case WRITE:
 //               {
                    // ответ на команду WRITE: получили данные
 //                   QByteArray data;
 //                   data.setRawData(cmdPacket.constData() + 6, USER_PARAMS_SIZE);
 //                   decodeUserParams(data, dataUser);
 //                   mapUserParamsToUI(dataUser);
 //                   ret = true;
 //                   longOperationFinished(ret);
 //               }
 //                   break;
                case WRITE_HISTORY:
                    break;

                case GET_HISTORY_ROW_NEXT:
                    //fJournalNextRowReady = 1;
                    ret=true;
                    break;

                case SYNC_DATETIME:
                {
                    // ответ на команду SYNC_DATETIME: получили имя устройства
                    //QByteArray data;
                    data.setRawData(cmdPacket.constData() + 6, (cmdPacket.size() - 6));
                    devName = static_cast<QString>(data);
                    devName = QString::fromStdString(data.toStdString());
                    //ui->lblDevName->setText(/*QString("Имя прибора: ") +*/ devName);
                    //Device2User(devName);

                    // разбираем тип устройства
                    if(devName[0] == "C")
                    {
                        // тип прибора слепыш
                        this->data.complect_number = devName.mid(1, 7);
                        this->data.serial_number = devName.mid(9, 7);
                        this->data.personal_number = devName.mid(17, devName.length() - 18);
                    }

                    ret = true;
                }
                    break;


                case TT_READ_HISTORY_LENGTH:
                {
                    // получили количество записей в журнале из прибора
                    //QByteArray data;
                    int count = 0;
                    quint32 l = 0;
                    *(reinterpret_cast<quint8*>(&l))      = *(cmdPacket.constData() + 2);
                    *((reinterpret_cast<quint8*>(&l))+1)  = *(cmdPacket.constData() + 3);
                    *((reinterpret_cast<quint8*>(&l))+2)  = *(cmdPacket.constData() + 4);
                    *((reinterpret_cast<quint8*>(&l))+3)  = *(cmdPacket.constData() + 5);

                    data.setRawData(cmdPacket.constData() + 6, l);
                    //decodeStartMeasure(data, count);
                    //mapStartMeasureToUI(count);
                    ret = true;
                }
                    break;

                case READ_MEAS_PARAMS:
                {
                    // получили параметры автоматического измерения из прибора
                    //QByteArray data;
                    quint32 l = 0;
                    *(reinterpret_cast<quint8*>(&l))      = *(cmdPacket.constData() + 2);
                    *((reinterpret_cast<quint8*>(&l))+1)  = *(cmdPacket.constData() + 3);
                    *((reinterpret_cast<quint8*>(&l))+2)  = *(cmdPacket.constData() + 4);
                    *((reinterpret_cast<quint8*>(&l))+3)  = *(cmdPacket.constData() + 5);

                    data.setRawData(cmdPacket.constData() + 6, l);
                    //decodeMeasureParams(data, dataMeasParams);
                    //mapMeasParamsToUI(dataMeasParams);
                    ret = true;
                }
                    break;

                case TREAD:
                case TWRITE:
                {
                    // ответ на команду TREAD: получили данные
                    //QByteArray data;
                    //data.setRawData(cmdPacket.constData() + 6, TECH_BLOCK_SIZE);
                    //decodeTechBlock(data, dataTech);
                    //mapTECHBlockToUI(dataTech);
                    ret = true;
                }
                    break;
                case CONTROL_MEASURE_START:
                {
                    // ответ на команду однократное измерение: получили данные
                    //QByteArray data;
                    data.setRawData(cmdPacket.constData() + 6, 4);
                    //QDataStream ds(data);
                    uint sz = *(uint* )data.data();
                    //ds >> sz;
                    //ui->lblRecordCount->setText(QString::number(sz));
                    ret = true;
                }
                    break;
                case WRITE_INFO_PARAMS:
                case READ_INFO_PARAMS:
                {
                    // ответ на команду TREAD: получили данные
                    QByteArray data;
                    data.setRawData(cmdPacket.constData() + 6, sizeof(InfoData));
                    memcpy(reinterpret_cast<quint8*>(&dataInfo), reinterpret_cast<const char*>(data.data()), sizeof(InfoData));
                    this->data.complect_number = QString("%1").arg(QString::fromUtf8("%1").arg(dataInfo.complect_number, 7, 10, QChar('0')));
                    ret = true;
                }
                    break;
                }
            }
        }
    }

    if(ret)
    {
        emit data_updated(static_cast<Transport_D1601::Command>(static_cast<uchar>(cmdPacket[1])));
    }
    return ret;
}

QByteArray Transport_D1601::CommandPacket(Transport_D1601::Command com, const QByteArray& data)
{
    // длина данных
    int l = data.size();

    // Данные, посылаемые в последовательный порт.
    QByteArray sentData;
    sentData.resize(7 + l);
    sentData[0] = STARTBYTE;

    // Контрольная сумма = сумма всех байтов, начиная с байта команды.
    char crc = 0;
    crc += sentData[1] = static_cast<char>(com);
    crc += sentData[2] = static_cast<char>(l&0x000000ff);
    crc += sentData[3] = static_cast<char>((l >> 8)&0x000000ff);
    crc += sentData[4] = static_cast<char>((l >> 16)&0x00000ff);
    crc += sentData[5] = static_cast<char>((l >> 24)&0x000000ff);

    // Если есть байты данных, то их тоже включаем в контрольную сумму.
    if (l)
    {
        for (int i = 0; i < l; ++i)
        {
            crc += sentData[6 + i] = data[i];
        }
    }

    // Последний байт и есть контрольная сумма.
    sentData[6 + l] = crc;

    return sentData;
}

// отсылка в устройство согласно протоколу

void Transport_D1601::send(Transport_D1601::Command cmd, const QByteArray& data)
{
    switch(cmd)
    {
    case SYNC_DATETIME:
        syncDateTime();
        break;

    case CONTROL_MEASURE_START:
        oneMeasure();
        break;
    case ASSIGN_COMPLECT:
        assignComplect();
        break;

    case ASSIGN_DEVICE:
        assignDevice(data);
        break;

    case READ_INFO_PARAMS:
        readInfoParams();
        break;

    default:
        break;
    }

    emit resultReady("sentOK");
}

// отсылка команды во внешнее устройство
void Transport_D1601::syncDateTime()
{
    if (port->isOpen())
    {
        QByteArray encoded;
        QDateTime t = QDateTime::currentDateTime();
        QDateTime t2 = QDateTime::currentDateTimeUtc();
        t.setTimeSpec(Qt::UTC);
        qint64 offset = t2.secsTo(t);
        QDateTime t3 = t2.addSecs(offset);

        QDataStream stream(&encoded, QIODevice::WriteOnly);
        stream.setByteOrder(QDataStream::LittleEndian);
        stream << (QDateTime::currentDateTime().toTime_t() + offset);
        // формируем команду в устройства
        encoded = CommandPacket(SYNC_DATETIME, encoded);
        // отсылаем команду
        port->write(encoded);
    }

}

void Transport_D1601::oneMeasure()
{
    if (port->isOpen())
    {
        QByteArray encoded;

        // формируем команду в устройства
        encoded = CommandPacket(CONTROL_MEASURE_START);
        // отсылаем команду
        port->write(encoded);
    }
}

void Transport_D1601::assignDevice(const QByteArray& data)
{
    if (port->isOpen())
    {
        QByteArray encoded;

        // формируем команду в устройства
        encoded = CommandPacket(ASSIGN_DEVICE, data);
        // отсылаем команду
        port->write(encoded);
    }
}

void Transport_D1601::assignComplect()
{
    if (port->isOpen())
    {
        QByteArray encoded;

        // формируем команду в устройства
        encoded = CommandPacket(ASSIGN_COMPLECT);
        // отсылаем команду
        port->write(encoded);
    }
}

void Transport_D1601::readInfoParams()
{
    if (port->isOpen())
    {
        QByteArray encoded;

        // формируем команду в устройства
        encoded = CommandPacket(READ_INFO_PARAMS);
        // отсылаем команду
        port->write(encoded);
    }
}

/*****************************************************************************************************/
void Controller::handleResults(const QString & str)
{

}

void Controller::open()
{
    emit session_open();
}

void Controller::close()
{
    emit session_close();
}

void Controller::send(Transport_D1601::Command cmd, const QByteArray& data)
{
    emit session_send(cmd, data);
}

void Controller::dataUpdated(Transport_D1601::Command cmd)
{

    emit data_Updated();
}



