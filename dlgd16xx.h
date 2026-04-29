#ifndef DLGD16XX_H
#define DLGD16XX_H

#include <QDialog>
#include <QStringListModel>
#include <QTimer>
#include "transport_d1601.h"
#include "treemodel.h"
#include <QtSql>
#include "devicesdelegate.h"
#include "eventsdelegate.h"

namespace Ui {
class dlgD16XX;
}

class dlgD16XX : public QDialog
{
    Q_OBJECT

public:
    explicit dlgD16XX(QWidget *parent = nullptr);
    ~dlgD16XX();

private slots:
    // кнопка Запрос информации
    void onbtnRequest_clicked();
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

    void on_btnRequest_IrDA_clicked();

    void on_btnMeasure_IrDA_clicked();

    void on_btnAddDeviceIrDA_clicked();


    void on_btnReset_IrDA_clicked();

    void on_btnSaveIrDA_clicked();

    void on_btnSetUserIrDA_clicked();

    void on_btnGetBackIrDA_clicked();

private:
    QString LoadDoseSelectScript(QString sql_name);

    Ui::dlgD16XX *ui;

    int userID, deviceID;
    uint usingID;

    QTimer *tmr;
    int tmr_counter;
    QStringListModel    model;
    QStringList         data;

    Controller* session;
    Transport_D1601::Command cmdSent;

    GroupsModel  modelGroupsCmb;
    QSqlRelationalTableModel modelUsers;
    QSqlTableModel modelAdmin;
    QSqlTableModel modelDevices;
    QSqlTableModel modelEvents;
    DevicesDelegate          delegateDevices;
    EventsDelegate           delegateEvents;

    bool fChangeUser;
    // доза считанная из устройства Д-16-02
    double levelED;


};

#endif // DLGD16XX_H
