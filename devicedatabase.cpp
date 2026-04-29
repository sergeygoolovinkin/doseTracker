#include "devicedatabase.h"
#include "standardpaths.h"
#include <QFile>
#include <QTextStream>
#include <QSqlQuery>
#include <QSqlError>
#include <QDebug>

#define CURRENT_DEVICE_DB_VERSION 1

DeviceDatabase* DeviceDatabase::m_instance = nullptr;

DeviceDatabase& DeviceDatabase::instance()
{
    if (!m_instance)
        m_instance = new DeviceDatabase();
    return *m_instance;
}

DeviceDatabase::DeviceDatabase()
{
    // Создаём отдельное соединение с именем "devices_connection"
    m_db = QSqlDatabase::addDatabase("QSQLITE", "devices_connection");
    QString dbPath = StandardPaths::dataLocation() + "devices.db";
    m_db.setDatabaseName(dbPath);
    // Откроем в init()
}

DeviceDatabase::~DeviceDatabase()
{
    if (m_db.isOpen())
        m_db.close();
}

Error DeviceDatabase::init(bool forceCreate)
{
    // Открываем базу
    if (!m_db.isOpen()) {
        if (!m_db.open()) {
            return Error(ErrorType::UnknownError,
                         QString::fromUtf8("Ошибка открытия базы приборов (%1)").arg(m_db.lastError().text()));
        }
    }

    // Включаем внешние ключи (для порядка)
    QSqlQuery pragma(m_db);
    pragma.exec("PRAGMA foreign_keys = ON");

    QStringList tables = m_db.tables();
    if (tables.isEmpty())
        forceCreate = true;

    if (!forceCreate) {
        // Проверяем наличие мета-таблицы с версией
        if (!tables.contains("device_meta")) {
            forceCreate = true;
        } else {
            QSqlQuery query("SELECT version FROM device_meta", m_db);
            if (!query.next() || query.value(0).toInt() != CURRENT_DEVICE_DB_VERSION) {
                forceCreate = true;
            }
        }
    }

    if (forceCreate) {
        // Удаляем все таблицы
        foreach (QString table, tables) {
            QSqlQuery dropQuery(m_db);
            dropQuery.exec("DROP TABLE IF EXISTS " + table);
        }

        // Загружаем скрипт создания из ресурсов
        QFile script(":/text/device_create.sql");
        if (!script.open(QIODevice::ReadOnly | QIODevice::Text)) {
            return Error(ErrorType::InternalError,
                         QString::fromUtf8("Не удалось открыть скрипт создания базы приборов: %1").arg(script.errorString()));
        }

        QTextStream in(&script);
        QString queryStr;
        QString line = in.readLine();
        while (!line.isNull() || !queryStr.isEmpty()) {
            if (line.isEmpty() || (!queryStr.isEmpty() && queryStr.endsWith(';'))) {
                if (!queryStr.isEmpty()) {
                    QSqlQuery query(m_db);
                    if (!query.exec(queryStr)) {
                        return Error(ErrorType::SqlError,
                                     QString::fromUtf8("Ошибка SQL в скрипте приборов: %1\nЗапрос: %2")
                                         .arg(query.lastError().text()).arg(queryStr));
                    }
                    queryStr.clear();
                }
            } else {
                queryStr += line + "\n";
            }
            line = in.readLine();
        }

        // Создаём мета-таблицу и записываем версию
        QSqlQuery metaQuery(m_db);
        metaQuery.exec("CREATE TABLE device_meta (version INTEGER)");
        metaQuery.exec(QString("INSERT INTO device_meta (version) VALUES (%1)").arg(CURRENT_DEVICE_DB_VERSION));
    }

    reload();
    return Error(); // Error по умолчанию AllOK
}

QSqlDatabase& DeviceDatabase::connection()
{
    return m_db;
}

void DeviceDatabase::reload()
{
    // Пока ничего не кэшируем
}
