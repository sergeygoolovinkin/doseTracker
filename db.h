#ifndef DATABASE_H
#define DATABASE_H

#include <QObject>
#include <QMetaType>
#include <QString>
#include <QSqlDatabase>
#include <QSqlError>
#include <QSqlQuery>
#include <QSqlRecord>
#include <QVariant>
#include <QDateTime>

enum EventType
{
    NoEvent = 0,
    DeviceAssigned = 100,
    ValueED = 200,
    ValueMED = 300,
    CurrentTime = 350,
    OverloadByMED = 400,
    OverloadByMEDRemoved,
    ExceedThresholdMED1 = 500,
    LowerThresholdMED1,
    ExceedThresholdMED2 = 600,
    LowerThresholdMED2,
    ExceedThresholdED1 = 700,
    ExceedThresholdED2,
    ResetED = 800,
    ErrorInDevice = 900,
    PartialDischarge = 930,
    ResetCPU = 960,
    DeviceUnassigned = 1000,
    DeviceUnassignedAnon = 1001
};

enum ErrorType
{
    UnknownError = -1,
    AllOK = 0,
    InternalError,
    UserDetails,
    SqlError
};

enum Channel {NoChannel = -1, Alpha = 0, Beta, Gamma, Neutron, AllChannels};

/******************************************************************************/
class Error
{
public:
    Error(ErrorType type = AllOK, const QString& message = QLatin1String(""));

    ErrorType getType() const {return type;}
    const QString& getMessage() const {return message;}

private:
    ErrorType type;
    QString message;
};

/******************************************************************************/
class DBObject
{
public:
    int getId() const {return id;}

protected:
    DBObject(int identifier): id(identifier) {}

private:
    int id;
};


/******************************************************************************/

class DataBase : public QObject
{
    Q_OBJECT
public:
    static DataBase& Instance();

    DataBase(const QString& path, const QString& connectionName);
    ~DataBase();

    QSqlDatabase& getDB() {return database;}


    void reloadDatabase();

private:
    DataBase();
    static DataBase* db;
    QSqlDatabase database;

    void clear();

signals:

};

#define VirtualDB() DataBase::Instance()

// подключение к базе или создание если базы еще нет
Error initDB(bool forceCreate = false);

#endif // DATABASE_H
