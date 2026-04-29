#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QtSql>
#include <QPushButton>
#include <QTableView>
#include "treeitem.h"
#include "treemodel.h"
#include "devicesdelegate.h"
#include "eventsdelegate.h"
#include "userview.h"
#include "transport_d1601.h"

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private:
    // загрузка запроса из ресурсов для вычисления накопленной дозы
    QString LoadDoseSelectScript(QString sql_name);

private slots:

    // Вспомогательные функции ************************************************************************
    // кнопка для автообновления таблицы "История приборов"
    void onToolBoxCurrentChanged(int index);

    // раздел Подразделения ******************************************************************************
    // вызов контекстного меню в дереве подразделений
    void onTreeCustomContextMenu(const QPoint &pt);
    // вызывается по обновлению данных в модели, для того чтобы после обновления дерева - раскрыть его
    void onTreeGroupsExpand();

    // обработка пунктов контекстного меню в дереве подразделений
    void on_actDeleteGroup_triggered();
    void on_actEditName_triggered();
    void on_actNewSubGroup_triggered();
    void on_actNewGroup_triggered();
    void on_actNewRote_triggered();

    // раздел Настройки **********************************************************************************
    // кнопка "Сохранить"
    void on_btnSaveAdmin_clicked();
    // обновление времени в закладке "Настройки"
    void processWatch();

    // раздел Военнослужащие *****************************************************************************
    //     закладка Список *******************************************************************************
    // установка фильтра на список военнослужащих по выбранной группе
    void selectUsers(int idGroup, QString Alhabet);
    // Controls
    // выпадающий список Подразделений
    void on_cmbGroupUser_currentIndexChanged(int index);
    // chechbox разрешение фильтровать по подразделениям
    void on_chkGroup_stateChanged(int arg1);
    // закладки по алфавиту
    void on_tabAlphabet_currentChanged(int index);
    // подтягивание таблицы с актуальными приборами у военнослужащих
    void on_btnShowDevices_clicked();
    // возвращение к обычному виду таблицы (без актуальных приборов)
    void on_btnHideDevices_clicked();
    //     закладка Карточка******************************************************************************
    // переход на предыдущую запись
    void on_btnRecPrev_clicked();
    // переход на следующую запись
    void on_btnRecNext_clicked();

    //     закладка Карточка******************************************************************************
    // переход на другую запись - фильтр на события по данному прибору
    void on_Select_Devices_Changed(const QItemSelection &selected, const QItemSelection &deselected);
    // запись в карточку военнослужащего номера части, которой приписан данный комплект
    void on_btnMilitaryNum_clicked();

    //раздел История приборов*********************************************************************
    void on_btnRefreshHistory_clicked();

    // раздел Доза *****************************************************************************
    // кнопка "отчет"
    void on_btnReport_clicked();
    // кнопка "пересчитать"
    void on_btnCalc_clicked();
    // разрешение выбора по группам
    void on_chkGroupDose_stateChanged(int arg1);
    // разрешение выбора отчетного периода
    void on_chkPeriodDose_stateChanged(int arg1);


    // пункты главного меню
    // чтение данных из устройства
    void on_actReadData_triggered();
    // сохранение файла базы в выбранную директорию
    void on_actCopyDB_triggered();
    // удаление базы данных
    void on_actDeleteDB_triggered();
    // выключение
    void on_actOff_triggered();

    // отображение файла помощи help.pdf
    void on_actHelp_triggered();
    // окно о разработчиках
    void on_actAbout_triggered();

    //испорт базы данных
    void on_actLoadDB_triggered();
    // импорт списка военнослужащих из csv файла
    void on_actAddUsers_triggered();
    // импорт списка серийных номеров устройств из csv файла
    void on_actAddDevices_triggered();










    void on_btnReport_day_clicked();

    void on_btnReport_protocol_clicked();

private:
    Ui::MainWindow *ui;

    DevicesDelegate          delegateDevices;
    EventsDelegate           delegateEvents;
    GroupsModel              modelGroups;
    GroupsModel              modelGroupsCmb;
    GroupsModel              modelGroupsDose;
    QSqlTableModel           modelRank;
    QModelIndex              IdxActiveItem;
    QMenu*                   pmenuContextTreeView;  // контекстное меню в дереве подразделений

    // время местное и московское - отображение в закладке "Настройки"
    QTimer*                  timer;

    // выражения для построения фильтра для таблицы Users по выбранной ноде в дереве подразделений и алфавиту
    QString                  strFilterGroupId;
    QString                  strFilterAlphabet;
    // строка запроса
    QString                  queryStr;

    // указатели на кнопки "Показать//Скрыть приборы"
    QPushButton *btnShowDevices;
    QPushButton *btnHideDevices;

    //указатели на виджеты вкладки "История приборов"
    QTableView* tblDeviceHistory;
    QPushButton* btnRefreshHistory;

    // Флаг для отображения кнопок "Показать//Скрыть приборы"
    bool m_isDeviceColumnsShown;

    // Поиск и сортировка в "История приборов"
    QSortFilterProxyModel* proxyDeviceHistory;

public:
    // Административные данные
    QString                 military_number;
    QString                 complect_number;
    QString                 password;

    QSqlRelationalTableModel modelUsers;
    QSqlTableModel           modelDevices;
    QSqlTableModel           modelEvents;
    QSqlQueryModel modelDeviceHistory;
    QSqlQueryModel           modelDose;
    QSortFilterProxyModel    proxyDose;

    friend class UserView;

};
#endif // MAINWINDOW_H
