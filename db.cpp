#include "db.h"
#include "standardpaths.h"

#include <QFile>
#include <QTextStream>

#define CURRENT_DB_VERSION 1

Error::Error(ErrorType type, const QString& message)
{
    this->type = type;
    this->message = message;
}

/*********************************************************************************************/
DataBase* DataBase::db = NULL;

DataBase& DataBase::Instance()
{
    if (!db)
        db = new DataBase();
    return *db;
}

DataBase::DataBase()
{
    database = QSqlDatabase::addDatabase(QLatin1String("QSQLITE"));
    QString dbPath = StandardPaths::dataLocation().append(QLatin1String("dosetracker.db"));
    database.setDatabaseName(dbPath);
    if (database.open())
        reloadDatabase();
}

DataBase::DataBase(const QString& dbPath, const QString& connectionName)
{
    database = QSqlDatabase::addDatabase(QLatin1String("QSQLITE"), connectionName);
    database.setDatabaseName(dbPath);
    if (database.open())
        reloadDatabase();
}

DataBase::~DataBase()
{
    clear();
    database.close();
}


void DataBase::clear()
{
}

void DataBase::reloadDatabase()
{
    clear();
}

// подключение к базе или создание если базы еще нет
Error initDB(bool forceCreate)
{
    QSqlDatabase& db = VirtualDB().getDB();
    bool ok = db.isOpen();
    if (!ok)
        return Error(UnknownError,
                          QString::fromUtf8("Ошибка открытия базы данных (%1)").arg(db.lastError().text()));

    QStringList tables = db.tables();
    if (tables.isEmpty())
        forceCreate = true; //это значит, что БД не существовала, поэтому нужно по-тихому её создать

    if (!forceCreate)
    {
        if (!tables.contains(QLatin1String("Service")))
            return Error(UnknownError, QString::fromUtf8("Структура базы данных неверна"));
        QSqlQuery query(QLatin1String("SELECT version FROM 'Admin'"));
        if (!query.next())
            return Error(UnknownError, QString::fromUtf8("Структура базы данных неверна"));
        int version = query.value(0).toInt();
        if (CURRENT_DB_VERSION != version)
            return Error(UnknownError, QString::fromUtf8("Неподдерживаемая версия базы данных"));
    }

    if (forceCreate)
    {
        //загружаем скрипт создания БД из ресурсов
        //QFile script(QLatin1String(":/text/resources/data/create_db.sql"));
        QFile script(QLatin1String(":/text/learn_db_52025"));
        if (!script.open(QIODevice::ReadOnly | QIODevice::Text))
        {
            QString err = script.errorString();
            return Error(InternalError, QString::fromUtf8("Не удалось зачитать скрипт создания базы данных"));
        }

        QSqlQuery query;
        //удаляем все таблицы (если есть)
        QString table;
        foreach(table, tables)
            query.exec(QString::fromLatin1("DROP TABLE IF EXISTS %1").arg(table));

        //создаём таблицы и заполняем их данными
        QTextStream in(&script);
        QString queryStr;
        QString line = in.readLine();
        while (!line.isNull() || !queryStr.isEmpty())
        {
            if (line.isEmpty() || (!queryStr.isEmpty() && queryStr.at(queryStr.length() - 1) == ';'))
            {
                if (!queryStr.isEmpty())
                {
                    if (!query.exec(queryStr))
                    {
                        QSqlError err = query.lastError();
                        return Error(SqlError, err.text());
                    }
                    queryStr.clear();
                    if (!line.isEmpty())
                        continue;
                }
            }
            else
               queryStr.append(line);
            line = in.readLine();
        }

        //todo: перенести сюда из create_db.sql запись текущей версии БД

        VirtualDB().reloadDatabase();
    }

    return Error();
}
