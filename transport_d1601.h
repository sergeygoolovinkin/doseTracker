#ifndef TRANSPORT_D1601_H
#define TRANSPORT_D1601_H

#include <QObject>
#include <QThread>
#include <QMap>
#include <QPair>
#include <QDateTime>
#include "qextserialport.h"
#include "qextserialenumerator.h"

// одна запись журнала в устройстве "слепыш"
struct JournalRow
{
    int datetime;
      // измеряемые величины
    float Utest;
    float Utemp;
    float Upin;
    float Umop;
      // расчетные величины
    float Temp;
    float Upin0;
    float Umop0;
};

// личные данные пользователя
struct UserParams
{
    char personalNumber[12];          // Личный номер, АА-123456        0x00004
    // Пользователь
    char FIO[60];                    // ФИО                             0x0000С
    unsigned int dummy;              // пусто                           0x0004С
    int _birthday;                   // Дата рождения                   0x00050
    unsigned int _assignmentDate;    // Прибор выдан                    0x00054
    float Vmos_start;                // Напряжение при выдаче прибора   0x00058
    float Vpin_start;                // Напряжение при выдаче прибора   0x0005C
};

// работа с Flash памятью процессора (Info страница)
struct InfoData
{
    uint32_t  mark;
    uint32_t  complect_number;      // номер комплекта
    float Vtest;                    // напряжение измеренное на тестовом резисторе
    float Rtest;                    // сопротивление тестового резистора в Омах
};

struct D1601_data
{
    QString complect_number;
    QString serial_number;
    QString personal_number;
    uint    datetime;
    QMap<QDateTime, QPair<double, int>>  events;
} ;

class Transport_D1601 : public QObject
{
    Q_OBJECT

public:
    Transport_D1601(QObject *parent = nullptr);
    ~Transport_D1601(){};

    // Доступные команды, отправляемые. Отправляется вторым байтом в посылке.
    typedef enum
    {
          SYNC_DATETIME          = 0x4F, // Команда передачи текущего времени в устройство.

      // раздел пользователя
          CLEAR                  = 0x50, // Команда сброса данных в разделе пользователя.
          WRITE                  = 0x51, // Команда записи блока данных "Описание пользователя".
          READ                   = 0x52, // Команда чтения блока данных "Описание пользователя".
          READ_HISTORY_LENGTH    = 0x53, // Команда чтения кол-ва записей истории.
          READ_HISTORY           = 0x54, // Команда чтения всех записей истории.
          WRITE_HISTORY          = 0x55, // Команда записи истории, если длина не превышает одну запись.
          WRITE_HISTORY_FIRST    = 0x56, // Команда записи первой записи истории.
          WRITE_HISTORY_NEXT     = 0x57, // Команда записи одной записи истории.
          WRITE_HISTORY_LAST     = 0x58, // Команда записи последней записи истории.
          WRITE_MEAS_PARAMS      = 0x59, // Команда записи блока "Параметры измерений".
          READ_MEAS_PARAMS 	     = 0x5A, // Команда чтения блока "Параметры измерений".

          GET_HISTORY_ROW_NEXT   = 0x5B, // Команда потребовать следующую запись
          ASSIGN_DEVICE          = 0x5C, // Команда назначить устройство пользователю (изменить поле личный номер)
          ASSIGN_COMPLECT        = 0x5D, // Команда назначить номер комплекта для прибора

      // раздел технологический
          TCLEAR                 = 0x60, // Команда сброса данных в технологическом разделе.
          TWRITE                 = 0x61, // Команда записи блока технологических данных.
          TREAD                  = 0x62, // Команда чтения блока технологических данных.
          WRITE_TECH_PARAMS      = 0x63, // Команда записи блока "Технологические параметры".
          READ_TECH_PARAMS 	     = 0x64, // Команда чтения блока "Технологические параметры".

      // работа с журналом температурной зависимости
          TT_READ_HISTORY_LENGTH  = 0x65, // Команда чтения кол-ва записей журнала температурной зависимости.
          TT_READ_HISTORY         = 0x66, // Команда чтения журнала температурной зависимости.
          TT_WRITE_HISTORY        = 0x67, // Команда записи журнала, если длина не превышает одну запись.
          TT_WRITE_HISTORY_FIRST  = 0x68, // Команда записи первой записи журнала.
          TT_WRITE_HISTORY_NEXT   = 0x69, // Команда записи одной записи журнала.
          TT_WRITE_HISTORY_LAST   = 0x6A, // Команда записи последней записи журнала.
      // работа с журналом дозовой зависимости
          TD_READ_HISTORY_LENGTH  = 0x6B, // Команда чтения кол-ва записей журнала температурной зависимости.
          TD_READ_HISTORY         = 0x6C, // Команда чтения журнала температурной зависимости.
          TD_WRITE_HISTORY        = 0x6D, // Команда записи журнала, если длина не превышает одну запись.
          TD_WRITE_HISTORY_FIRST  = 0x6E, // Команда записи первой записи журнала.
          TD_WRITE_HISTORY_NEXT   = 0x6F, // Команда записи одной записи журнала.
          TD_WRITE_HISTORY_LAST   = 0x70, // Команда записи последней записи журнала.
      // разрешение/запрет записи в технологический раздел
          CONTROL_TECH_WRITABLE   = 0x80, // выставление/снятие флага в EEPROM
                                          // разрешения/запрета записи в область
          READ_TECH_WRITABLE      = 0x81, // чтение флага запрета записи в технологическую область
      // однократное измерение
          CONTROL_MEASURE_START   = 0x82,  // старт одиночного измерения

      // раздел данных во флеше процессора
           READ_INFO_PARAMS        = 0x90,  // чтение
           WRITE_INFO_PARAMS       = 0x91   // запись
    }Command;

    void processNewData      (QByteArray data);
    QByteArray CommandPacket (Command com, const QByteArray& data = *(new QByteArray()));
    bool IsAnswerFull        (QByteArray cmdPacket);

// отсылка команд в устройство согласно протоколу
    void syncDateTime();
    void oneMeasure();
    void assignDevice(const QByteArray& data);
    void assignComplect();
    void readInfoParams();

    // данные из прибора
    const D1601_data* getData() { return &data; }

private:
    static const quint8 STARTBYTE = 0x40;  // Начало посылки.

    QextSerialPort *    port;
    QextSerialEnumerator* enumerator;
    quint8              procCMD;
    QByteArray          recievedData;
    QString             devName;

    // набор данных устройства
    D1601_data          data;

public slots:
    void open();
    void close();
    void send(Transport_D1601::Command cmd, const QByteArray& data);

private slots:
    void onDataAvailable();


signals:
    void resultReady(const QString &result);
    void data_updated(Transport_D1601::Command cmd);

};

//Q_DECLARE_METATYPE(Transport_D1601::Command)

class Controller : public QObject
{
    Q_OBJECT
    QThread workerThread;

public:
    Controller(QObject *parent = nullptr):QObject(parent) {

        transport = new Transport_D1601;
        transport->moveToThread(&workerThread);

        connect(&workerThread, &QThread::finished, transport, &Transport_D1601::deleteLater);

        connect(this, SIGNAL(session_open()), transport, SLOT(open()));
        connect(this, SIGNAL(session_close()), transport, SLOT(close()));
        connect(this, SIGNAL(session_send(Transport_D1601::Command,QByteArray)), transport, SLOT(send(Transport_D1601::Command,QByteArray)));

        connect(transport, SIGNAL(data_updated(Transport_D1601::Command)), this, SLOT(dataUpdated(Transport_D1601::Command)));
        connect(transport, SIGNAL(resultReady(QString)), this, SLOT(handleResults(QString)));

        workerThread.start();
    }

    ~Controller() {
        workerThread.quit();
        workerThread.wait();
    }

    Transport_D1601* getTransport(){return transport;}

    void open();
    void close();
    void send(Transport_D1601::Command cmd, const QByteArray& data);


private:
    Transport_D1601*    transport;
    bool                bResult;


public slots:
    void handleResults(const QString & str);
//    void received(Transport_D1601::Command cmd, const QByteArray& buffer);
    void dataUpdated(Transport_D1601::Command cmd);

signals:
    void session_open();
    void session_close();
    void session_send(Transport_D1601::Command cmd, const QByteArray& data);

    // сигнал родителю о том что данные из прибора изменились
    void data_Updated();
};
#endif // TRANSPORT_D1601_H
