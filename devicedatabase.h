#ifndef DEVICEDATABASE_H
#define DEVICEDATABASE_H

#include <QSqlDatabase>
#include <QString>
#include "db.h"   // используем ваш класс Error

class DeviceDatabase
{
public:
    static DeviceDatabase& instance();

    // Инициализация: открыть БД, создать таблицы при необходимости
    Error init(bool forceCreate = false);

    // Получить соединение для запросов
    QSqlDatabase& connection();

    // Перезагрузить (если нужно сбросить кэш)
    void reload();

private:
    DeviceDatabase();
    ~DeviceDatabase();

    QSqlDatabase m_db;
    static DeviceDatabase* m_instance;
};

#endif // DEVICEDATABASE_H
