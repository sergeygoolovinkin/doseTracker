#include "db.h"
#include "dlgd16xx.h"
#include "D1602.h"
#include "ui_dlgd16xx.h"
#include <QMessageBox>
#include <QDateTime>


QString dlgD16XX::LoadDoseSelectScript(QString sql_name)
{
    QString query;

    //загружаем скрипт создания БД из ресурсов
    //QFile script(QString(":/text/resources/data/%1.sql").arg(sql_name));
    QFile script(QString(":/text/%1").arg(sql_name));
    if (!script.open(QIODevice::ReadOnly | QIODevice::Text))
    {
        QString err = script.errorString();
        qDebug() << QString::fromUtf8("Не удалось зачитать скрипт");
    }

    QTextStream in(&script);
    QString line = in.readLine();
    while (!line.isNull())
    {
        query.append(line);
        line = in.readLine();
    }

    return query;
}

dlgD16XX::dlgD16XX(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::dlgD16XX), userID(0), deviceID(0), usingID(0), modelGroupsCmb(QString("Groups"))
{
    tmr = new QTimer();
    tmr->setInterval(1000);
    // создаем сессию работы с COM портом
    session = new Controller(this);

    connect(session, SIGNAL(data_Updated()), this, SLOT(dataUpdate()));
    connect(tmr, SIGNAL(timeout()), this, SLOT(updateTime()));

    ui->setupUi(this);

    // connect() has many overloads, but in this case we are passing:
    // 1. the object emitting the signal
    // 2. the signal being emitted
    // 3. the object whose slot we want to call
    // 4. the slot to connect to
    connect(
        ui->btnRequest, &QPushButton::clicked,
        this, &dlgD16XX::onbtnRequest_clicked);

 /*
    // кнопка Запрос информации
    void on_btnRequest_clicked();
    // кнопка Измерить
    void on_btnMeasure_clicked();
    // кнопка назначить пользователя
    void on_btnSetUser_clicked();
    // кнопка Сохранить результаты измерений
    void on_btnSave_clicked();
    // изменение номера комплекта в устройстве Д-16-01
    void on_btnChangeComplectN_clicked();
    // кнопка Закончить
    void on_btnClose_clicked();

    // разрешение выбирать по подразделениям
    void on_chkGroup_stateChanged(int arg1);
    // установка фильтра на список военнослужащих по выбранной группе
    void on_cmbGroupUser_currentIndexChanged(int index);

    void updateTime();
    void dataUpdate();


    void on_btnAddDevice_clicked();

    void on_btnGetBack_clicked();

    void on_tabWidget_currentChanged(int index);

 */

    fChangeUser = false;

    auto tr = session->getTransport();
    session->open();

    model.setStringList(data);

    ui->listView->setModel(&model);
    ui->progressBar->setRange(0, 10);
    ui->progressBar->setValue(0);

    // настройки
    modelAdmin.setTable("Admin");
    modelAdmin.select();

    // список военнослужащих
    // установка модели и привязка элементов отображения к модели
    modelUsers.setTable("Users");
    modelUsers.setEditStrategy(QSqlTableModel::OnRowChange);
    modelUsers.setRelation(12, QSqlRelation("Rank", "id", "name"));

    //modelUsers.setHeaderData(0, Qt::Horizontal, QObject::tr("прибор"));
    modelUsers.setHeaderData(1, Qt::Horizontal, QObject::tr("имя"));
    modelUsers.setHeaderData(2, Qt::Horizontal, QObject::tr("отчество"));
    modelUsers.setHeaderData(3, Qt::Horizontal, QObject::tr("фамилия"));
    modelUsers.setHeaderData(4, Qt::Horizontal, QObject::tr("пол"));
    modelUsers.setHeaderData(5, Qt::Horizontal, QObject::tr("дата рождения"));
    modelUsers.setHeaderData(6, Qt::Horizontal, QObject::tr("личный №"));
    modelUsers.setHeaderData(7, Qt::Horizontal, QObject::tr("№ ВЧ"));
    modelUsers.setHeaderData(8, Qt::Horizontal, QObject::tr("должность"));
    modelUsers.setHeaderData(9, Qt::Horizontal, QObject::tr("летный состав"));
    modelUsers.setHeaderData(10, Qt::Horizontal, QObject::tr("категория"));
    modelUsers.setHeaderData(11, Qt::Horizontal, QObject::tr("доп. информ."));
    modelUsers.setHeaderData(12, Qt::Horizontal, QObject::tr("звание"));
    modelUsers.setHeaderData(13, Qt::Horizontal, QObject::tr("подразделение"));

    modelUsers.select();

    ui->tblUser->setModel(&modelUsers);

    ui->tblUser->hideColumn(0);
    ui->tblUser->hideColumn(4);
    //ui->tblUser->hideColumn(5);
    //ui->tblUser->hideColumn(6);
    ui->tblUser->hideColumn(7);
    ui->tblUser->hideColumn(8);
    ui->tblUser->hideColumn(9);
    ui->tblUser->hideColumn(10);
    ui->tblUser->hideColumn(11);
//    ui->tblUser->hideColumn(12);
    ui->tblUser->hideColumn(13);
    ui->tblUser->hideColumn(14);
    ui->tblUser->horizontalHeader()->moveSection(3, 1);

    // список подразделений
    // выпадающий список Подразделений
    ui->cmbGroupUser->setModel(&modelGroupsCmb);
    ui->cmbGroupUser->hideColumn(1);
    ui->cmbGroupUser->hideColumn(2);
    ui->cmbGroupUser->expandAll();

    modelDevices.setTable("Devices");
    modelDevices.setEditStrategy(QSqlTableModel::OnRowChange);
    modelDevices.setHeaderData(1, Qt::Horizontal, QObject::tr("серийный №"));
    modelDevices.setHeaderData(2, Qt::Horizontal, QObject::tr("тип"));
    modelDevices.setHeaderData(3, Qt::Horizontal, QObject::tr("владелец"));
    modelDevices.select();


    modelEvents.setTable("DevEvent");
    modelEvents.setEditStrategy(QSqlTableModel::OnRowChange);
    modelEvents.setHeaderData(3, Qt::Horizontal, QObject::tr("дата"));
    modelEvents.setHeaderData(4, Qt::Horizontal, QObject::tr("событие"));
    modelEvents.setHeaderData(5, Qt::Horizontal, QObject::tr("данные"));
    modelEvents.setHeaderData(7, Qt::Horizontal, QObject::tr("примечание"));
    modelEvents.select();

    ui->tblDevices->setModel(&modelDevices);
    ui->tblDevices->hideColumn(0);
    ui->tblDevices->hideColumn(4);
    ui->tblDevices->setItemDelegate(&delegateDevices);

    ui->tblEvents->setModel(&modelEvents);
    ui->tblEvents->hideColumn(0);
    ui->tblEvents->hideColumn(1);
    ui->tblEvents->hideColumn(2);
    ui->tblEvents->hideColumn(6);
    ui->tblEvents->hideColumn(8);
    ui->tblEvents->setItemDelegate(&delegateEvents);

}

dlgD16XX::~dlgD16XX()
{
    delete ui;
    delete session;
 }

void dlgD16XX::onbtnRequest_clicked()
{
    QByteArray data;
    session->send(Transport_D1601::SYNC_DATETIME, data);
    cmdSent = Transport_D1601::SYNC_DATETIME;
}
// старт измерений
void dlgD16XX::on_btnMeasure_clicked()
{
    QByteArray data;
    session->send(Transport_D1601::CONTROL_MEASURE_START, data);
    cmdSent = Transport_D1601::CONTROL_MEASURE_START;

    tmr_counter = 1;
    ui->progressBar->setValue(++tmr_counter);
    tmr->start();
}
// сохранить измеренные значения в базу
void dlgD16XX::on_btnSave_clicked()
{
    ui->btnSave->setEnabled(false);

    const D1601_data* data = session->getTransport()->getData();

    QSqlDatabase& db = VirtualDB().getDB();
    bool inTransaction = db.transaction();

    QSqlQuery query;
    // добавляем событие измерения
    for (auto t : data->events.keys())
    {
        bool ok = query.exec(QString::fromLatin1("INSERT INTO 'DevEvent' (userId, deviceId, usingId, event_date, event, value, channel) VALUES (%1, %2, %3, \"%4\", %5, %6, %7)")
                             .arg(userID).arg(deviceID).arg(usingID).arg(t.toString("yyyy-MM-dd hh:mm:ss")).arg(ValueED).arg(data->events.value(t).first, 4, 'f', 3, '0').arg((data->events.value(t).second == Gamma) ? Gamma : Neutron));
        if(!ok)
        {
            QSqlError err = query.lastError();
            qDebug() << err.text();
        }
    }

    db.commit();

    modelEvents.select();
    modelEvents.setFilter(QString("deviceId == %1 AND userId == %2 AND usingId == %3").arg(deviceID).arg(userID).arg(usingID));

}
// добавить серийный номер устройства Д-16-01 в базу
void dlgD16XX::on_btnAddDevice_clicked()
{
    const D1601_data* data = session->getTransport()->getData();

    QSqlDatabase& db = VirtualDB().getDB();
    bool inTransaction = db.transaction();

    QSqlQuery query;
    // добавляем событие измерения
    bool ok = query.exec(QString::fromLatin1("INSERT INTO 'Devices' (serial_number, typeId, cuserId) VALUES (\"%1\", 0, %2)").arg(data->serial_number).arg(userID));
    if(!ok)
    {
        QSqlError err = query.lastError();
        qDebug() << err.text();
    }
    else
    {
        // получаем id добавленной записи
        deviceID = query.lastInsertId().toInt();
/*  21/06/2020  назначение прибора должно сопровождаться начальными измерениями с помощью данного комплекта - это отдельная команда
        // если мы добавляем новый прибор в базу, а в приборе уже прописан личный номер нашего военнослужащего, то записываем событие выдачи в таблицу DevEvent
        if(userID > 0)
        {
            bool ok = query.exec(QString::fromLatin1("INSERT INTO 'DevEvent' (userId, deviceId, event_date, event) VALUES (%1, %2, \"%3\", %4)").arg(userID).arg(deviceID).arg(QDateTime::currentDateTime().toString("yyyy-MM-dd hh:mm:ss")).arg(DeviceAssigned));
            if(!ok)
            {
                QSqlError err = query.lastError();
                qDebug() << err.text();
            }
        }
*/
    }

    db.commit();

    // изменения в таблице - отображаем в модель
    modelDevices.select();

    // запрещаем кнопку
    ui->btnAddDevice->setEnabled(false);
}

// изменить номер комплекта в устройстве Д-16-01
void dlgD16XX::on_btnChangeComplectN_clicked()
{
    QByteArray arr = modelAdmin.record(0).value("complect_number").toString().toUtf8();
    arr.append('\0');
    session->send(Transport_D1601::ASSIGN_COMPLECT, arr);
    cmdSent = Transport_D1601::ASSIGN_COMPLECT;
}

// кнопка назначение пользователя
void dlgD16XX::on_btnSetUser_clicked()
{
    if(fChangeUser == false)
    {
        ui->btnGetBack->setEnabled(true);
        // назначаем выбранного военнослужащего
        ui->edt_personal->text().toUtf8();
        QModelIndex idx = ui->tblUser->currentIndex();

        // сохраняем ID выбранного пользователя
        userID = modelUsers.data(modelUsers.index(idx.row(), 0, idx.parent())).toInt();

        // в таблице Devices находим запись со значением поля cuserId совпадающем с userID
        // проверка, что выбранный военнослужащий владеет другим устройством
        // таблица Devices
        QSqlTableModel modeldev;
        modeldev.setTable("Devices");
        modeldev.select();

        QModelIndexList modelIndexes = modeldev.match(modeldev.index(0, 3, QModelIndex()), Qt::DisplayRole, QVariant(userID));
        if(modelIndexes.count() > 0)
        {
            // у выбранного военнослужащего уже назначено устройство
            // сообщаем об этом пользователю
            QMessageBox::StandardButton reply;
              reply = QMessageBox::question(this, "Внимание", "Военнослужащему уже был выдан прибор. Назначить новый?", QMessageBox::Yes|QMessageBox::No);
              if (reply == QMessageBox::Yes)
              {
                  // текущее время операции
                  QDateTime timestamp = QDateTime::currentDateTime();
                  QString event_date = timestamp.toString("yyyy-MM-dd hh:mm:ss");
                  // надо записать процедуру возврата текущего выданного прибора
                  // если по id военнослужащего нашли прибор
                  QModelIndex index = modelIndexes.first();
                  // из таблицы Devices сохраняем id, cusingId, (userId нам уже известен)
                  int id = modeldev.data(modeldev.index(index.row(), 0, index.parent())).toInt();
                  int cusingid = modeldev.data(modeldev.index(index.row(), 4, index.parent())).toInt();

                  // сбрасываем поле Devices.cuserId найденной записи
                  modeldev.setData(modeldev.index(index.row(), 3, index.parent()), QVariant(0));
                  // сбрасываем поле Devices.cusingId найденной записи
                  modeldev.setData(modeldev.index(index.row(), 4, index.parent()), QVariant(0));

                  modeldev.submitAll();

                  QSqlDatabase& db = VirtualDB().getDB();
                  bool inTransaction = db.transaction();

                  QSqlQuery query;
                  QString strError;
                  bool ok;
                  // если у прибора был владелец тогда записываем возврат
                  ok = query.exec(QString::fromLatin1("INSERT INTO 'DevEvent' (userId, deviceId, usingId, event_date, event) VALUES (%1, %2, %3, \"%4\", %5)").arg(userID).arg(id).arg(cusingid).arg(event_date).arg(DeviceUnassignedAnon));
                  if(!ok)
                  {
                      QSqlError err = query.lastError();
                      strError = err.text();
                  }
                  db.commit();
              }
              else
              {
                 return;
              }
        }


        // получаем личный номер выбранного военнослужащего
        QModelIndex idx2 = modelUsers.index(idx.row(), 6, idx.parent());       
        QVariant val = modelUsers.data(idx2);
        QByteArray arr = modelUsers.data(idx2).toString().toUtf8();
        arr.append('\0');
        session->send(Transport_D1601::ASSIGN_DEVICE, arr);
        cmdSent = Transport_D1601::ASSIGN_DEVICE;
    }
    else
    {
        // измененяем пользователя
        ui->cmbGroupUser->setEnabled(false);
        modelUsers.setFilter(QString(""));
        modelUsers.select();
        ui->btnSetUser->setText("Назначить пользователя");
        ui->chkGroup->setEnabled(true);
        ui->btnGetBack->setEnabled(true);
        fChangeUser = false;
    }
}

// кнопка "Возврат прибора"
void dlgD16XX::on_btnGetBack_clicked()
{
   // проверка, что последние измерения с этим устройством произодились
   // не позднее 3 минут назад
    QSqlDatabase& db = VirtualDB().getDB();

    QSqlQuery  groupInform(db);
    QString tmpSelect = LoadDoseSelectScript("last_date_measure");
    QString  select = tmpSelect.arg(userID).arg(deviceID).arg(usingID);
    groupInform.exec(select);

    groupInform.next();
    QString maxdate = groupInform.value("maxdate").toString();
    QDateTime timemax = QDateTime::fromString(maxdate, "yyyy-MM-dd hh:mm:ss");
    // текущее время операции
    QDateTime timestamp = QDateTime::currentDateTime();

    if(timemax.secsTo(timestamp) > 180)
    {
       // последний раз измерения производились давно
        // сообщаем об этом пользователю
        QMessageBox::warning(this, "Внимание", "Последний раз измерения производились давно.\nПеред возвратом прибора необходимо провести измерение и сохранить результат.");
    }
    else
    {
        // прибор можно забирать у военнослужащего
        // таблица Devices
        QSqlTableModel modeldev;
        modeldev.setTable("Devices");
        modeldev.select();
        QModelIndexList modelIndexes = modeldev.match(modeldev.index(0, 0, QModelIndex()), Qt::DisplayRole, QVariant(deviceID));
        if(modelIndexes.count() > 0)
        {
            // если нашли прибор
            QModelIndex index = modelIndexes.first();
            // сбрасываем поле Devices.cuserId найденной записи
            modeldev.setData(modeldev.index(index.row(), 3, index.parent()), QVariant(0));
            // сбрасываем поле Devices.cusingId найденной записи
            modeldev.setData(modeldev.index(index.row(), 4, index.parent()), QVariant(0));
            // сохранили в базе
            modeldev.submitAll();

            QSqlDatabase& db = VirtualDB().getDB();
            bool inTransaction = db.transaction();

            QSqlQuery query;
            QString strError;
            bool ok;
            // если у прибора был владелец тогда записываем возврат
            QString ins = QString::fromLatin1("INSERT INTO 'DevEvent' (userId, deviceId, usingId, event_date, event) VALUES (%1, %2, %3, \"%4\", %5)").arg(userID).arg(deviceID).arg(usingID).arg(timestamp.toString("yyyy-MM-dd hh:mm:ss")).arg(DeviceUnassigned);
            ok = query.exec(ins);
            if(!ok)
            {
                QSqlError err = query.lastError();
                strError = err.text();
            }
            db.commit();

            // прописываем поле "Личный номер" в устройстве как "пусто "
            QByteArray arr = QString("пусто").toUtf8();
            arr.append('\0');
            session->send(Transport_D1601::ASSIGN_DEVICE, arr);
            cmdSent = Transport_D1601::ASSIGN_DEVICE;
        }
    }
}

void dlgD16XX::on_btnClose_clicked()
{
    session->close();
    done(1);
}

void dlgD16XX::updateTime()
{
    ui->progressBar->setValue(++tmr_counter);
}

void dlgD16XX::dataUpdate()
{
   const D1601_data* data = session->getTransport()->getData();

    ui->edt_personal->setText( data->personal_number );
    ui->edt_complect->setText( data->complect_number );
    ui->edt_serial->setText( data->serial_number );

    this->data.clear();
    for (const auto& t : qAsConst(data->events).keys())
    {
        QString str =
                t.toString(Qt::SystemLocaleShortDate) + QString("    %1  ").arg(data->events.value(t).first, 4, 'f', 3, '0')
                        + QString(" %1 ").arg((data->events.value(t).second == Neutron) ? " нейтроны" : " гамма");

        this->data.append(str);
    }
    model.setStringList(this->data);

    tmr->stop();
    ui->progressBar->setMaximum(10);
    ui->progressBar->setValue(0);


    switch(cmdSent)
    {
    case Transport_D1601::ASSIGN_DEVICE:
    {
        // произошло назначение устройства. записываем изменения в базу
        // поиск id военнослужащего по личному номеру записанному в "слепыш"
        QModelIndexList modelIndexes = modelUsers.match(modelUsers.index(0, 6, QModelIndex()), Qt::DisplayRole, QVariant(data->personal_number));
        if(modelIndexes.count() > 0)
        {
            // если по личному номеру нашли военнослужащего
            QModelIndex index = modelIndexes.first();
            int idUser = modelUsers.data(modelUsers.index(index.row(), 0, index.parent())).toInt();

            // сохраняем ID военнослужащего найденного по личному номеру из "слепыша"
            userID = idUser;

            // таблица Devices
            QSqlTableModel model;
            model.setTable("Devices");
            model.select();

            // в таблице Devices находим запись со значением поля serial_number совпадающим с data->serial_number
            // для данного устройства в таблице изменяем значения полей:
            // 1. cuserId на выбранного
            // 2. cusingId на текущую метку времени
            // 3. если у устройства был предыдущий владелец в таблицу DevEvent добавляем запись о возврате прибора
            // 4. добавляем в таблицу DevEvent запись о выдаче устройства новому военнослужащему
            modelIndexes = model.match(model.index(0, 1, QModelIndex()), Qt::DisplayRole, QVariant(data->serial_number));
            if(modelIndexes.count() > 0)
            {
                // текущее время операции
                QDateTime timestamp = QDateTime::currentDateTime();
                // метка для всех измерений после выдачи устройства
                uint usingid = timestamp.toTime_t();
                usingID = usingid;

                index = modelIndexes.first();
                int idDevice = model.data(model.index(index.row(), 0, index.parent())).toInt();
                deviceID = idDevice;

                // в найденой записи сохраняем значение поля cuserId
                int cuserId = model.data(model.index(index.row(), 3, index.parent())).toInt();
                // в найденой записи сохраняем значение поля cusingId
                uint cusingId = model.data(model.index(index.row(), 4, index.parent())).toInt();


                // id нового военнослужащего записываем в поле Devices.cuserId найденной записи
                model.setData(model.index(index.row(), 3, index.parent()), QVariant(idUser));
                // теперь все операции в журнале с этим прибором будут отмечаться этой меткой
                model.setData(model.index(index.row(), 4, index.parent()), QVariant(usingid));

                model.submitAll();

                // таблица DevEvent - новые записи пишем прямо в таблицу
                // дата изменения
                /*QDateTime timestamp;
                QDateTime t = QDateTime::currentDateTime();
                QDateTime t2 = QDateTime::currentDateTimeUtc();
                t.setTimeSpec(Qt::UTC);
                qint64 offset = t2.secsTo(t);
                timestamp.setTime_t(data->datetime - offset);*/
                QString event_date = timestamp.toString("yyyy-MM-dd hh:mm:ss");
                // добавляем событие отключения старого военнослужащего от прибора
                QSqlDatabase& db = VirtualDB().getDB();
                bool inTransaction = db.transaction();

                QSqlQuery query;
                QString strError;
                bool ok;
                if(cuserId > 0)
                {
                    // если у прибора был владелец тогда записываем возврат
                    ok = query.exec(QString::fromLatin1("INSERT INTO 'DevEvent' (userId, deviceId, usingId, event_date, event) VALUES (%1, %2, %3, \"%4\", %5)").arg(cuserId).arg(idDevice).arg(cusingId).arg(event_date).arg(DeviceUnassigned));
                    if(!ok)
                    {
                        QSqlError err = query.lastError();
                        strError = err.text();
                    }
                }
                // добавляем событие подключения нового военнослужащего к прибору
                ok = query.exec(QString::fromLatin1("INSERT INTO 'DevEvent' (userId, deviceId, usingId, event_date, event) VALUES (%1, %2, %3, \"%4\", %5)").arg(idUser).arg(idDevice).arg(usingid).arg(event_date).arg(DeviceAssigned));
                if(!ok)
                {
                    QSqlError err = query.lastError();
                    strError = err.text();
                }

                db.commit();

                // обновляем содержимое
                modelDevices.select();
                modelDevices.setFilter(QString("id == %1").arg(deviceID));
                modelEvents.select();
                modelEvents.setFilter(QString("deviceId == %1 AND userId == %2 AND usingId == %2").arg(deviceID).arg(userID).arg(usingid));
            }
        }
    }
        break;
    case Transport_D1601::ASSIGN_COMPLECT:
        break;
    case Transport_D1601::CONTROL_MEASURE_START:
        ui->btnSave->setEnabled(true);
        break;
    case Transport_D1601::SYNC_DATETIME:
    {
        QMessageBox::StandardButton reply;
        if(data->complect_number.contains('-'))
        {
            // если в ответе содержатся символы '-', необходимо вставить бочонок
            // предупреждаем пользователя
            QString msg = QString("Прибор Д-16-01 отсутствует. Измерения невозможны");

            reply = QMessageBox::warning(this, "Внимание", msg, QMessageBox::Yes);

            return;
        }

        // таблица Admin
        QSqlTableModel model;
        model.setTable("Admin");
        model.select();

        // если при опросе устройства его номер комплекта не совпадает с нашим - запрашиваем разрешение на изменение
        if(model.record(0).value("complect_number").toString().compare(data->complect_number) != 0 )
        {
            // предупреждаем пользователя
            QString msg = QString("Номер комплекта в базе (%1) не совпадает с номером устройства (%2).\nПри несовпадении номеров в устройстве и базе сохранение измеренных данных не возможно.\nНеоходимо изменить номер комплекта в устройстве Д-16-01.").arg(model.record(0).value("complect_number").toString()).arg(data->complect_number);

            reply = QMessageBox::warning(this, "Внимание", msg, QMessageBox::Yes);
            ui->btnChangeComplectN->setEnabled(true);
        }
        // если при опросе устройства его серийный номер не обнаружен в базе - запрашиваем внесение
        // таблица Admin
        model.setTable("Devices");
        model.select();

        // поиск серийного номера в базе
        // в таблице Devices находим запись со значением поля совпадающем с data->serial_number
        QModelIndexList modelIndexes = model.match(model.index(0, 1, QModelIndex()), Qt::DisplayRole, QVariant(data->serial_number));
        if(modelIndexes.count() == 0)
        {
            // такой серийный номер в базе отсутствует
            // предупреждаем пользователя
            QString msg = QString("Серийный номер (%1) в базе отсутствует.\nНеоходимо внести серийный номер устройства Д-16-01 в базу.").arg(data->serial_number);

            reply = QMessageBox::warning(this, "Внимание", msg, QMessageBox::Yes);
            ui->btnAddDevice->setEnabled(true);
        }
        else
        {
            // нашли прибор с таким серийным номером
            QModelIndex index = modelIndexes.first();
            int idDevice = model.data(model.index(index.row(), 0, index.parent())).toInt();
            deviceID = idDevice;
            uint cusingId = model.data(model.index(index.row(), 4, index.parent())).toInt();
            usingID = cusingId;
        }
    }
        break;
    default:
        break;
    }

    // поиск военнослужащего по личному номеру
    modelUsers.setFilter(QString("personalN = \"%1\"").arg(data->personal_number));
    if(modelUsers.rowCount() > 0)
    {
        // ID военнослужащего
        userID = modelUsers.record(0).value("id").toInt();

        // показываем военнослужащего - настраиваем подразделение
        QVariant val = modelUsers.record(0).value("groupId");
        QModelIndexList modelIndexes = modelGroupsCmb.match(modelGroupsCmb.index(0, 0, QModelIndex()), Qt::UserRole, val, 1, Qt::MatchRecursive);
        if(modelIndexes.count() > 0)
        {
            // если по личному номеру нашли военнослужащего
            QModelIndex index = modelIndexes.first();
            ui->cmbGroupUser->setRootModelIndex(index.parent());
            ui->cmbGroupUser->setCurrentIndex(index.row());
            ui->chkGroup->setEnabled(false);

            // изменяем работу кнопки BtnSetUser - можно изменить пользователя
            ui->btnSetUser->setText("Изменить пользователя");
            fChangeUser = true;

            // обновляем содержимое
            modelDevices.select();
            modelDevices.setFilter(QString("id == %1").arg(deviceID));
            modelEvents.select();
            modelEvents.setFilter(QString("deviceId == %1 AND userId == %2").arg(deviceID).arg(userID));
            ui->btnGetBack->setEnabled(true);
        }
    }
    else
    {
        // не нашли. показываем окно
        QMessageBox msgBox;
        msgBox.setText("Прибор не назначен.");
        msgBox.exec();
        ui->cmbGroupUser->setEnabled(false);
        modelUsers.setFilter(QString(""));
        modelUsers.select();
        int cnt = modelUsers.rowCount();

        ui->btnGetBack->setEnabled(false);
        // изменяем работу кнопки BtnSetUser - можно изменить пользователя
        ui->btnSetUser->setText("Назначить пользователя");
        fChangeUser = false;
    }

}

// построение фильтра на список военнослужащих
void dlgD16XX::on_cmbGroupUser_currentIndexChanged(int index)
{
    if(ui->chkGroup->isChecked())
    {
        // фильтруем список военнослужащих - по выбранному подразделению
        modelUsers.setFilter(QString("groupId = (%1)").arg(ui->cmbGroupUser->itemData(index, Qt::UserRole).toInt()));
    }

}

void dlgD16XX::on_chkGroup_stateChanged(int arg1)
{
    if(arg1 != 0)
    {
        // разрешено фильтровать
        ui->cmbGroupUser->setEnabled(true);

        // фильтруем список военнослужащих - по выбранному подразделению
        modelUsers.setFilter(QString("groupId = (%1)").arg(ui->cmbGroupUser->itemData(ui->cmbGroupUser->currentIndex(), Qt::UserRole).toInt()));
    }
    else
    {
        ui->cmbGroupUser->setEnabled(false);
        // сбрасываем фильтр по военнослужащим
        modelUsers.setFilter(QString(""));
    }
}


// переключение заладок - типы устройств
void dlgD16XX::on_tabWidget_currentChanged(int index)
{

}

/**********************************************************************
*   16-02 работа с устройством
*
**********************************************************************/
#include <QAbstractSocket>

// закладка IrDA связь с устройством - запрос серийного номера
void dlgD16XX::on_btnRequest_IrDA_clicked()
{
    D1602 PmClock;

    if (!PmClock.connect())
        return;

    DosimeterInfo* deviceCommonInfo = new DosimeterInfo;
    if (PmClock.readInfo(*deviceCommonInfo))
    {
        ui->edt_D1602_serial->setText(QString::number(deviceCommonInfo->serialNum));

        // таблица Admin
        QSqlTableModel model;
        // если при опросе устройства его серийный номер не обнаружен в базе - запрашиваем внесение
        // таблица Admin
        model.setTable("Devices");
        model.select();

        // поиск серийного номера в базе
        // в таблице Devices находим запись со значением поля совпадающем с deviceCommonInfo->serialNum
        QModelIndexList modelIndexes = model.match(model.index(0, 1, QModelIndex()), Qt::DisplayRole, QVariant(deviceCommonInfo->serialNum));
        if(modelIndexes.count() == 0)
        {
            // такой серийный номер в базе отсутствует
            // предупреждаем пользователя
            QString msg = QString("Серийный номер (%1) в базе отсутствует.\nНеоходимо внести серийный номер устройства Д-16-02 в базу.").arg(deviceCommonInfo->serialNum);

            QMessageBox::StandardButton reply;
            reply = QMessageBox::warning(this, "Внимание", msg, QMessageBox::Yes);
            ui->btnAddDeviceIrDA->setEnabled(true);
        }
        else
        {
            // нашли прибор с таким серийным номером
            QModelIndex index = modelIndexes.first();
            int idDevice = model.data(model.index(index.row(), 0, index.parent())).toInt();
            deviceID = idDevice;
            uint cusingId = model.data(model.index(index.row(), 4, index.parent())).toInt();
            usingID = cusingId;
        }
    }

    PmClock.disconnect();
    delete deviceCommonInfo;
}

// закладка IrDA связь с устройством - запрос дозы
void dlgD16XX::on_btnMeasure_IrDA_clicked()
{
    D1602 PmClock;

    if (!PmClock.connect())
        return;

//    double levelED;
    if (PmClock.readAccumulatedED(levelED))
    {
        ui->lblDoseValue->setText(QString::number(levelED) + QString(" мкЗв"));
        ui->btnSaveIrDA->setEnabled(true);
    }

    PmClock.disconnect();
}

// закладка IrDA связь с устройством - сброс дозы
void dlgD16XX::on_btnReset_IrDA_clicked()
{
    D1602 PmClock;

    if (!PmClock.connect())
        return;

    if (PmClock.resetAccumulatedED())
    {
         ui->lblDoseValue->setText(QString("0.0 мкЗв"));
    }

    PmClock.disconnect();
}

// закладка IrDA серийный номер устройства занести в базу
// добавить серийный номер устройства Д-16-02 в базу
void dlgD16XX::on_btnAddDeviceIrDA_clicked()
{
    QSqlDatabase& db = VirtualDB().getDB();
    bool inTransaction = db.transaction();

    QSqlQuery query;
    // добавляем событие измерения
    int serial_number = ui->edt_D1602_serial->text().toInt();

    bool ok = query.exec(QString::fromLatin1("INSERT INTO 'Devices' (serial_number, typeId, cuserId) VALUES (\"%1\", 1, %2)").arg(serial_number).arg(userID));
    if(!ok)
    {
        QSqlError err = query.lastError();
        qDebug() << err.text();
    }
    else
    {
        // получаем id добавленной записи
        deviceID = query.lastInsertId().toInt();
        /*  21/06/2020  назначение прибора должно сопровождаться начальными измерениями с помощью данного комплекта - это отдельная команда
        // если мы добавляем новый прибор в базу, а в приборе уже прописан личный номер нашего военнослужащего, то записываем событие выдачи в таблицу DevEvent
        if(userID > 0)
        {
            bool ok = query.exec(QString::fromLatin1("INSERT INTO 'DevEvent' (userId, deviceId, event_date, event) VALUES (%1, %2, \"%3\", %4)").arg(userID).arg(deviceID).arg(QDateTime::currentDateTime().toString("yyyy-MM-dd hh:mm:ss")).arg(DeviceAssigned));
            if(!ok)
            {
                QSqlError err = query.lastError();
                qDebug() << err.text();
            }
        }
*/
    }

    db.commit();

    // изменения в таблице - отображаем в модель
    modelDevices.select();

    // запрещаем кнопку
    ui->btnAddDeviceIrDA->setEnabled(false);

}

// закладка IrDA
// добавить накопленную дозу из устройства Д-16-02 в базу
void dlgD16XX::on_btnSaveIrDA_clicked()
{
    ui->btnSaveIrDA->setEnabled(false);

    const D1601_data* data = session->getTransport()->getData();

    QSqlDatabase& db = VirtualDB().getDB();
    bool inTransaction = db.transaction();

    QSqlQuery query;
    // добавляем событие измерения
    QDateTime timestamp = QDateTime::currentDateTime();
    QString event_date = timestamp.toString("yyyy-MM-dd hh:mm:ss");

        bool ok = query.exec(QString::fromLatin1("INSERT INTO 'DevEvent' (userId, deviceId, usingId, event_date, event, value, channel) VALUES (%1, %2, %3, \"%4\", %5, %6, %7)")
                                 .arg(userID).arg(deviceID).arg(usingID).arg(event_date).arg(ValueED).arg(levelED, 4, 'f', 3, '0').arg(Gamma));
        if(!ok)
        {
            QSqlError err = query.lastError();
            qDebug() << err.text();
        }

    db.commit();

    modelEvents.select();
    modelEvents.setFilter(QString("deviceId == %1 AND userId == %2 AND usingId == %3").arg(deviceID).arg(userID).arg(usingID));

}

// закладка IrDA
// кнопка назначение пользователя
void dlgD16XX::on_btnSetUserIrDA_clicked()
{
    if(fChangeUser == false)
    {
        ui->btnGetBackIrDA->setEnabled(true);
        // назначаем выбранного военнослужащего
        ui->edt_personal->text().toUtf8();
        QModelIndex idx = ui->tblUser->currentIndex();

        // сохраняем ID выбранного пользователя
        userID = modelUsers.data(modelUsers.index(idx.row(), 0, idx.parent())).toInt();

        // в таблице Devices находим запись со значением поля cuserId совпадающем с userID
        // проверка, что выбранный военнослужащий владеет другим устройством
        // таблица Devices
        QSqlTableModel modeldev;
        modeldev.setTable("Devices");
        modeldev.select();

        QModelIndexList modelIndexes = modeldev.match(modeldev.index(0, 3, QModelIndex()), Qt::DisplayRole, QVariant(userID));
        if(modelIndexes.count() > 0)
        {
            // у выбранного военнослужащего уже назначено устройство
            // сообщаем об этом пользователю
            QMessageBox::StandardButton reply;
            reply = QMessageBox::question(this, "Внимание", "Военнослужащему уже был выдан прибор. Назначить новый?", QMessageBox::Yes|QMessageBox::No);
            if (reply == QMessageBox::Yes)
            {
                // текущее время операции
                QDateTime timestamp = QDateTime::currentDateTime();
                QString event_date = timestamp.toString("yyyy-MM-dd hh:mm:ss");
                // надо записать процедуру возврата текущего выданного прибора
                // если по id военнослужащего нашли прибор
                QModelIndex index = modelIndexes.first();
                // из таблицы Devices сохраняем id, cusingId, (userId нам уже известен)
                int id = modeldev.data(modeldev.index(index.row(), 0, index.parent())).toInt();
                int cusingid = modeldev.data(modeldev.index(index.row(), 4, index.parent())).toInt();

                // сбрасываем поле Devices.cuserId найденной записи
                modeldev.setData(modeldev.index(index.row(), 3, index.parent()), QVariant(0));
                // сбрасываем поле Devices.cusingId найденной записи
                modeldev.setData(modeldev.index(index.row(), 4, index.parent()), QVariant(0));

                modeldev.submitAll();

                QSqlDatabase& db = VirtualDB().getDB();
                bool inTransaction = db.transaction();

                QSqlQuery query;
                QString strError;
                bool ok;
                // если у прибора был владелец тогда записываем возврат
                ok = query.exec(QString::fromLatin1("INSERT INTO 'DevEvent' (userId, deviceId, usingId, event_date, event) VALUES (%1, %2, %3, \"%4\", %5)").arg(userID).arg(id).arg(cusingid).arg(event_date).arg(DeviceUnassignedAnon));
                if(!ok)
                {
                    QSqlError err = query.lastError();
                    strError = err.text();
                }
                db.commit();
            }
            else
            {
                return;
            }
        }
    }
    else
    {
        // измененяем пользователя
        ui->cmbGroupUser->setEnabled(false);
        modelUsers.setFilter(QString(""));
        modelUsers.select();
        ui->btnSetUserIrDA->setText("Назначить пользователя");
        ui->chkGroup->setEnabled(true);
        ui->btnGetBackIrDA->setEnabled(true);
        fChangeUser = false;
    }

}

// закладка IrDA
// кнопка "Возврат прибора"
void dlgD16XX::on_btnGetBackIrDA_clicked()
{
    // проверка, что последние измерения с этим устройством произодились
    // не позднее 3 минут назад
    QSqlDatabase& db = VirtualDB().getDB();

    QSqlQuery  groupInform(db);
    QString tmpSelect = LoadDoseSelectScript("last_date_measure");
    QString  select = tmpSelect.arg(userID).arg(deviceID).arg(usingID);
    groupInform.exec(select);

    groupInform.next();
    QString maxdate = groupInform.value("maxdate").toString();
    QDateTime timemax = QDateTime::fromString(maxdate, "yyyy-MM-dd hh:mm:ss");
    // текущее время операции
    QDateTime timestamp = QDateTime::currentDateTime();

    if(timemax.secsTo(timestamp) > 180)
    {
        // последний раз измерения производились давно
        // сообщаем об этом пользователю
        QMessageBox::warning(this, "Внимание", "Последний раз измерения производились давно.\nПеред возвратом прибора необходимо провести измерение и сохранить результат.");
    }
    else
    {
        // прибор можно забирать у военнослужащего
        // таблица Devices
        QSqlTableModel modeldev;
        modeldev.setTable("Devices");
        modeldev.select();
        QModelIndexList modelIndexes = modeldev.match(modeldev.index(0, 0, QModelIndex()), Qt::DisplayRole, QVariant(deviceID));
        if(modelIndexes.count() > 0)
        {
            // если нашли прибор
            QModelIndex index = modelIndexes.first();
            // сбрасываем поле Devices.cuserId найденной записи
            modeldev.setData(modeldev.index(index.row(), 3, index.parent()), QVariant(0));
            // сбрасываем поле Devices.cusingId найденной записи
            modeldev.setData(modeldev.index(index.row(), 4, index.parent()), QVariant(0));
            // сохранили в базе
            modeldev.submitAll();

            QSqlDatabase& db = VirtualDB().getDB();
            bool inTransaction = db.transaction();

            QSqlQuery query;
            QString strError;
            bool ok;
            // если у прибора был владелец тогда записываем возврат
            QString ins = QString::fromLatin1("INSERT INTO 'DevEvent' (userId, deviceId, usingId, event_date, event) VALUES (%1, %2, %3, \"%4\", %5)").arg(userID).arg(deviceID).arg(usingID).arg(timestamp.toString("yyyy-MM-dd hh:mm:ss")).arg(DeviceUnassigned);
            ok = query.exec(ins);
            if(!ok)
            {
                QSqlError err = query.lastError();
                strError = err.text();
            }
            db.commit();
        }
    }
}

