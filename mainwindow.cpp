#include "db.h"
#include "dlgd16xx.h"
#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QDataWidgetMapper>
#include <QMessageBox>
#include <QFileDialog>
#include <QDebug>
#include <QDesktopServices>
#include <QPrinter>
#include <QPdfWriter>
#include <QPainter>
#include <QTextDocument>
#include "standardpaths.h"
#include <QDir>
#include <QApplication>
#include <db.h>



//#include <QQuickWidget>

QString MainWindow::LoadDoseSelectScript(QString sql_name)
{
    QString query;

    //загружаем скрипт создания БД из ресурсов
    //QFile script(QString(":/text/resources/data/%1.sql").arg(sql_name));
    QFile script(QString(":/text/%1").arg(sql_name));
    if (!script.open(QIODevice::ReadOnly | QIODevice::Text))
    {
        QString err = script.errorString();
        qDebug() << QString::fromUtf8("Не удалось зачитать скрипт создания базы данных");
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


/*************************************************************************************************************************************/
MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow), modelGroups(QString("Groups")), modelGroupsCmb(QString("Groups")), modelGroupsDose(QString("Groups"))
{
    ui->setupUi(this);
    qDebug() << "==> MainWindow: setupUi completed";

    // ===================== ПОИСК КНОПОК (интерфейс уже загружен) =====================
    // Глобальный поиск кнопок "Показать/Скрыть приборы"
    btnShowDevices = findChild<QPushButton*>("btnShowDevices");
    btnHideDevices = findChild<QPushButton*>("btnHideDevices");
    if (btnShowDevices && btnHideDevices) {
        connect(btnShowDevices, &QPushButton::clicked, this, &MainWindow::on_btnShowDevices_clicked);
        connect(btnHideDevices, &QPushButton::clicked, this, &MainWindow::on_btnHideDevices_clicked);
        btnHideDevices->setVisible(false);
    } else {
        qDebug() << "Кнопки Show/Hide не найдены!";
    }

    // Глобальный поиск кнопки "Перезаписать дозиметр"
    QPushButton* btnReissue = findChild<QPushButton*>("btnReissueDevice");
    if (btnReissue) {
        connect(btnReissue, &QPushButton::clicked, ui->cardUser, &UserView::on_btnReissueDevice_clicked);
    } else {
        qDebug() << "Кнопка Reissue не найдена!";
    }

    // ========== ПЕРВЫМ ДЕЛОМ: ПОДКЛЮЧАЕМ ВТОРУЮ БАЗУ И СОЗДАЁМ ТАБЛИЦУ ==========
    QSqlDatabase& db = VirtualDB().getDB();

    // Присоединяем файл devices.db (если его нет – создастся)
    QString deviceDbPath = StandardPaths::dataLocation() + "devices.db";
    QSqlQuery attachQuery(db);
    attachQuery.exec(QString("ATTACH DATABASE '%1' AS devices").arg(deviceDbPath));

    // Создаём таблицу person_device в присоединённой базе, если её ещё нет
    QSqlQuery createTableQuery(db);
    createTableQuery.exec(
        "CREATE TABLE IF NOT EXISTS devices.person_device ("
        "id INTEGER PRIMARY KEY AUTOINCREMENT,"
        "person_id INTEGER NOT NULL,"
        "device_serial TEXT NOT NULL,"
        "issue_date TEXT,"
        "return_date TEXT,"
        "notes TEXT"
        ");"
    );
    createTableQuery.exec(
        "CREATE INDEX IF NOT EXISTS idx_person_device_person ON devices.person_device(person_id)"
    );
    // =======================================================================

    // ===================== ИНИЦИАЛИЗАЦИЯ ВКЛАДКИ «ИСТОРИЯ ПРИБОРОВ» =====================
    QWidget* pgDeviceHistory = findChild<QWidget*>("pgDeviceHistory");
    if (pgDeviceHistory) {
        tblDeviceHistory = pgDeviceHistory->findChild<QTableView*>("tblDeviceHistory");
        btnRefreshHistory = pgDeviceHistory->findChild<QPushButton*>("btnRefreshHistory");
        if (tblDeviceHistory) {
            // Модель для истории выдач
            modelDeviceHistory.setQuery(
                "SELECT "
                "    u.personalN AS personal_number, "
                "    u.surname || ' ' || u.firstname || ' ' || u.middlename AS fullname, "
                "    pd.device_serial, "
                "    pd.issue_date, "
                "    pd.return_date "
                "FROM main.Users u "
                "JOIN devices.person_device pd ON u.id = pd.person_id "
                "ORDER BY pd.issue_date DESC",
                VirtualDB().getDB()
            );
            // Заголовки столбцов
            modelDeviceHistory.setHeaderData(0, Qt::Horizontal, tr("Личный №"));
            modelDeviceHistory.setHeaderData(1, Qt::Horizontal, tr("ФИО"));
            modelDeviceHistory.setHeaderData(2, Qt::Horizontal, tr("Серийный номер"));
            modelDeviceHistory.setHeaderData(3, Qt::Horizontal, tr("Дата выдачи"));
            modelDeviceHistory.setHeaderData(4, Qt::Horizontal, tr("Дата возврата"));

            // Proxy-модель для сортировки и фильтрации
            proxyDeviceHistory = new QSortFilterProxyModel(this);
            proxyDeviceHistory->setSourceModel(&modelDeviceHistory);

            // Устанавливаем proxy в таблицу
            tblDeviceHistory->setModel(proxyDeviceHistory);
            tblDeviceHistory->setSortingEnabled(true); // включает сортировку по клику на заголовок
            tblDeviceHistory->resizeColumnsToContents();

            // Поле поиска
            QLineEdit* searchEdit = new QLineEdit(pgDeviceHistory);
            searchEdit->setPlaceholderText(tr("Поиск по личному №..."));
            searchEdit->setGeometry(100, 0, 200, 22);
            searchEdit->show();

            // Кнопка поиска
            QPushButton* searchBtn = new QPushButton(tr("Поиск"), pgDeviceHistory);
            searchBtn->setGeometry(310, 0, 80, 22);
            searchBtn->show();

            // Слот для кнопки
            connect(searchBtn, &QPushButton::clicked, this, [this, searchEdit]() {
                proxyDeviceHistory->setFilterKeyColumn(0); // столбец "Личный №"
                proxyDeviceHistory->setFilterFixedString(searchEdit->text().trimmed());
            });
        }
        if (btnRefreshHistory) {
            connect(btnRefreshHistory, &QPushButton::clicked, this, &MainWindow::on_btnRefreshHistory_clicked);
        }
    } else {
        qDebug() << "pgDeviceHistory не найдена!";
    }

    // ===================== ЗАКЛАДКА «НАСТРОЙКИ» =====================
    QSqlQuery  userInform(db);
    qDebug() << "--> Reading Admin...";
    if (userInform.exec("Select * From Admin")) {
        userInform.next();
        this->password = userInform.value("pasword").toString();
        this->complect_number = userInform.value("complect_number").toString();
        this->military_number = userInform.value("military_number").toString();
    }
    ui->password->setText(QString(this->password));
    ui->military_number->setText(this->military_number);
    ui->complect_number->setText(QString("Номер комплекта: %1").arg(this->complect_number));

    timer = new QTimer(this);
    connect(timer, SIGNAL(timeout()), this, SLOT(processWatch()));
    timer->start(1000);

    // ===================== ЗАКЛАДКА «ПОДРАЗДЕЛЕНИЯ» =====================
    ui->treeGroup->setContextMenuPolicy(Qt::CustomContextMenu);
    ui->treeGroup->setModel(&modelGroups);
    ui->treeGroup->expandAll();
    ui->treeGroup->resizeColumnToContents(0);
    connect(&modelGroups, SIGNAL(modelReset()), this, SLOT(onTreeGroupsExpand()));
    connect(&modelGroups, SIGNAL(dataChanged(const QModelIndex&, const QModelIndex&)), &modelGroupsCmb, SLOT(reset_data()));

    pmenuContextTreeView = new QMenu(this);
    pmenuContextTreeView->addAction(ui->actEditName);
    pmenuContextTreeView->addSeparator();
    pmenuContextTreeView->addAction(ui->actDeleteGroup);
    pmenuContextTreeView->addSeparator();
    pmenuContextTreeView->addAction(ui->actNewSubGroup);
    pmenuContextTreeView->addAction(ui->actNewGroup);
    pmenuContextTreeView->addAction(ui->actNewRote);
    connect(ui->treeGroup, SIGNAL(customContextMenuRequested(const QPoint &)), this, SLOT(onTreeCustomContextMenu(const QPoint &)));

    // ===================== ЗАКЛАДКА «ВОЕННОСЛУЖАЩИЕ» =====================
    qDebug() << "--> Init Users model...";
    modelUsers.setTable("Users");
    modelUsers.setEditStrategy(QSqlTableModel::OnRowChange);
    modelUsers.setRelation(12, QSqlRelation("Rank", "id", "name"));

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
    // ui->tblUser->hideColumn(5);  // дата рождения – показываем
    ui->tblUser->hideColumn(6);
    ui->tblUser->hideColumn(7);
    ui->tblUser->hideColumn(8);
    ui->tblUser->hideColumn(9);
    ui->tblUser->hideColumn(10);
    ui->tblUser->hideColumn(11);
    ui->tblUser->hideColumn(13);
    ui->tblUser->hideColumn(14);
    ui->tblUser->horizontalHeader()->moveSection(3, 1);

    ui->cmbGroupUser->setModel(&modelGroupsCmb);
    ui->cmbGroupUser->hideColumn(1);
    ui->cmbGroupUser->hideColumn(2);
    ui->cmbGroupUser->expandAll();

    ui->cardUser->setModel(&modelUsers);
    ui->cardUser->setSelectionModel( ui->tblUser->selectionModel() );

    modelRank.setTable("Rank");
    modelRank.select();
    ui->cmbRank->setModel(&modelRank);
    ui->cmbRank->setModelColumn(1);

    ui->cmbGroup->setModel(&modelGroupsCmb);
    ui->cmbGroup->hideColumn(1);
    ui->cmbGroup->hideColumn(2);
    ui->cmbGroup->expandAll();

    connect(ui->cardUser, SIGNAL(user_move2newgroup()), &modelGroups, SLOT(reset_data()));
    connect(ui->btnAdd, SIGNAL(clicked()), ui->cardUser, SLOT(on_btnAdd_clicked()));
    connect(ui->btnDelete, SIGNAL(clicked()), ui->cardUser, SLOT(on_btnDelete_clicked()));
    connect(ui->btnSave, SIGNAL(clicked()), ui->cardUser, SLOT(on_btnSave_clicked()));
    connect(ui->cardUser, &UserView::deviceChanged, this, [this]() {
        modelDevices.select();
    });

    // ===================== ЗАКЛАДКА «ПРИБОРЫ» =====================
    modelDevices.setTable("Devices");
    modelDevices.setFilter("cuserId IS NOT NULL AND cuserId != 0");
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
    ui->tblEvents->setItemDelegate(&delegateEvents);

    connect(ui->tblDevices->selectionModel(), SIGNAL(selectionChanged(const QItemSelection &, const QItemSelection &)), this, SLOT(on_Select_Devices_Changed(const QItemSelection &, const QItemSelection &)));

    // ===================== ЗАКЛАДКА «ДОЗА» =====================
    ui->cmbGroupDose->setModel(&modelGroupsDose);
    ui->cmbGroupDose->hideColumn(1);
    ui->cmbGroupDose->hideColumn(2);
    ui->cmbGroupDose->expandAll();

    m_isDeviceColumnsShown = false;
    connect(ui->toolBox, &QToolBox::currentChanged, this, &MainWindow::onToolBoxCurrentChanged);
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::processWatch()
{
    QString str = QDateTime::currentDateTime().toString();
    ui->lblMSKtime->setDateTime(QDateTime::currentDateTimeUtc().addSecs(3600*3));
    ui->lblLOCALtime->setDateTime(QDateTime::currentDateTime());
}

// вызов контекстного меню в дереве подразделений ***********************************************************
void MainWindow::onTreeCustomContextMenu(const QPoint &pt)
{
    QModelIndex index = ui->treeGroup->indexAt(pt);






    TreeItem* item = modelGroups.item(index);
    //int id = modelGroup.data(index, 0).Int;

    // определение места для показа контекстного меню
    QRect rect = ui->treeGroup->visualRect(index);
    // высота заголовка
    int h = ui->treeGroup->header()->rect().height();
    rect.moveTop(rect.top() + h);
    // для нод верхнего уровня "Батальон", "Вне подразделения" меню не вызывается



    // проверка можно ли удалять
    if(item->childCount() > 0 || !index.parent().isValid())
    {
        // запретить пункт меню "Удалить" если есть дети
        ui->actDeleteGroup->setEnabled(false);

    }
    else
    {
        // разрешить пункт меню "Удалить"
        ui->actDeleteGroup->setEnabled(true);
    }

    // проверка можно ли добавлять отделение
    if(!index.parent().parent().isValid())
    {
        // мы в роте - запретить пункт меню "Новое отделение"
        ui->actNewRote->setEnabled(true);
        ui->actNewSubGroup->setEnabled(false);

    }
    else
    {
        // разрешить пункт меню "Новое отделение"
        ui->actNewSubGroup->setEnabled(true);

    }

    // проверка можно ли добавлять взвод
    if(!index.parent().parent().isValid() || !index.parent().parent().parent().isValid())
    {
        // мы в роте или взводе - разрешить пункт меню "Новый взвод"
        ui->actNewGroup->setEnabled(true);

    }
    else
    {
        // запретить пункт меню "Новый взвод"
        ui->actNewGroup->setEnabled(false);
        ui->actNewRote->setEnabled(false);


    }
    if(!index.parent().isValid())
    {


        ui->actNewRote->setEnabled(true);
        ui->actNewSubGroup->setEnabled(false);
        ui->actNewGroup->setEnabled(false);


    }


    IdxActiveItem = index;
    pmenuContextTreeView->exec( ui->treeGroup->mapToGlobal(rect.bottomLeft()) );

}

// обработка пунктов контекстного меня в дереве подразделений
// удаление подразделения
void MainWindow::on_actDeleteGroup_triggered()
{
    // удаляем ноду из дерева
    ui->treeGroup->model()->removeRow(IdxActiveItem.row(), IdxActiveItem.parent());
}

// редактирование наименования подразделения
void MainWindow::on_actEditName_triggered()
{
    ui->treeGroup->edit(IdxActiveItem);
}
// добавление новой роты
void MainWindow::on_actNewRote_triggered()
{
    QModelIndex idxParent;
    int row;
    if(!IdxActiveItem.parent().isValid())
    {
        // мы добавляем отделение во взвод, значит текущая нода родительская
        idxParent = IdxActiveItem;
        row = 0;
    }
    else
    {
        // мы в ноде отделение и должны получить родительскую ноду
        idxParent = IdxActiveItem.parent();
        row = IdxActiveItem.row() + 1;
    }

    // добавляем ноду в дерево
    ui->treeGroup->model()->insertRow(row, idxParent);
    // меняем название
    QModelIndex new_idx = ui->treeGroup->model()->index(row, 0, idxParent);
    ui->treeGroup->model()->setData(new_idx, QVariant("Новая рота"), Qt::DisplayRole);
}
// добавление нового отделения
void MainWindow::on_actNewSubGroup_triggered()
{
    QModelIndex idxParent;
    int row;
    if(!IdxActiveItem.parent().parent().parent().isValid())
    {
        // мы добавляем отделение во взвод, значит текущая нода родительская
        idxParent = IdxActiveItem;
        row = 0;
    }
    else
    {
        // мы в ноде отделение и должны получить родительскую ноду
        idxParent = IdxActiveItem.parent();
        row = IdxActiveItem.row() + 1;
    }

    // добавляем ноду в дерево
    ui->treeGroup->model()->insertRow(row, idxParent);
    // меняем название
    QModelIndex new_idx = ui->treeGroup->model()->index(row, 0, idxParent);
    ui->treeGroup->model()->setData(new_idx, QVariant("Новое отделение"), Qt::DisplayRole);
}

// добавление нового взвода
void MainWindow::on_actNewGroup_triggered()
{
    QModelIndex idxParent;
    int row;
    if(!IdxActiveItem.parent().parent().isValid())
    {
        // мы добавляем взвод в роту, значит текущая нода родительская
        idxParent = IdxActiveItem;
        row = 0;
    }
    else
    {
        // мы в ноде отделение и должны получить родительскую ноду
        idxParent = IdxActiveItem.parent();
        row = IdxActiveItem.row() + 1;
    }

    // добавляем ноду в дерево
    ui->treeGroup->model()->insertRow(row, idxParent);
    // меняем название
    QModelIndex new_idx = ui->treeGroup->model()->index(row, 0, idxParent);
    ui->treeGroup->model()->setData(new_idx, QVariant("Новый взвод"), Qt::DisplayRole);
}

// вызывается по обновлению данных в модели, для того чтобы после обновления дерева - раскрыть его
void MainWindow::onTreeGroupsExpand()
{
    ui->treeGroup->expandAll();
}
//*********************************************************************************************************************************

// раздел Настройки **********************************************************************************************************
void MainWindow::on_btnSaveAdmin_clicked()
{
    // чтение административных данных
    QSqlDatabase& db = VirtualDB().getDB();
    qDebug() << "--> Got DB connection";
    QSqlQuery  userInform(db);
    // сохранение настроек в таблице Admin
    qDebug() << "UPDATE Admin номер части, пароль\n";
    // переписываем содержимое базы
    // номер части, пароль
    bool ok = userInform.exec(QString::fromLatin1("UPDATE Admin SET military_number=\"%1\", pasword=\"%2\"").arg(ui->military_number->text()).arg(ui->password->text()));
    if(!ok)
    {
        QSqlError err = userInform.lastError();
        qDebug() << err.text() << "\n";
    }
}

// раздел Военнослужащие **********************************************************************************************************
//   закладка Список **********************************************************************************************************
// выбор подразделения
void MainWindow::on_cmbGroupUser_currentIndexChanged(int index)
{
    if(ui->chkGroup->isChecked())
    {
        // фильтруем список военнослужащих - по выбранному подразделению
        selectUsers(ui->cmbGroupUser->itemData(index, Qt::UserRole).toInt(), "");
    }
}
// checkbox разрешение фильтровать список военнослужащих по выбранному подразделению
void MainWindow::on_chkGroup_stateChanged(int arg1)
{
    if(arg1 != 0)
    {
        // разрешено фильтровать
        ui->cmbGroupUser->setEnabled(true);
        ui->cmbGroupUser->setCurrentIndex(0);
        // выставление фильтра

        selectUsers(ui->cmbGroupUser->itemData(ui->cmbGroupUser->currentIndex(), Qt::UserRole).toInt(), "");
    }
    else
    {
        ui->cmbGroupUser->setEnabled(false);
        // сбрасываем фильтр по военнослужащим
        selectUsers(-1, "");
    }
}

// построение фильтра на список военнослужащих
void MainWindow::selectUsers(int idGroup, QString Alphabet)
{
    QString str_filter = QString("");

    if(ui->chkGroup->isChecked() == 0)
    {
        strFilterGroupId = QString("");
        // фильтр по groupId не применяется
        if(Alphabet.compare(QString("All")) == 0)
            strFilterAlphabet = QString("");
        else
            if(Alphabet.count() > 0)
                strFilterAlphabet = Alphabet;
    }
    else
    {
        // два фильтра
        if(idGroup > 0)
        {
            strFilterGroupId = QString("groupId = (%1)").arg(idGroup);
        }

        if(!Alphabet.isEmpty())
        {
            if(Alphabet.compare(QString("All")) == 0)
                strFilterAlphabet = QString("");
            else
                strFilterAlphabet = Alphabet;
        }
    }

    if(!strFilterGroupId.isEmpty() && !strFilterAlphabet.isEmpty())
    {
        // группируем два условия
        str_filter = QString("(%1) AND (%2)").arg(strFilterAlphabet).arg(strFilterGroupId);
    }
    else
        if(!strFilterGroupId.isEmpty())
        {
           str_filter =  strFilterGroupId;
        }
    else
        if(!strFilterAlphabet.isEmpty())
        {
           str_filter =  strFilterAlphabet;
        }

    modelUsers.setFilter(str_filter);
}

// закладки по алфавиту
void MainWindow::on_tabAlphabet_currentChanged(int index)
{
    switch(index/*ui->tabWidget->currentIndex()*/)
    {
        case 0:
        {
            selectUsers(-1, "All");
        }
            break;
        case 1:
        {
            QString str_filter = QString("Upper(Substr(surname, 1, 1)) >= (%1) AND Upper(Substr(surname, 1, 1)) <= (%2)").arg("'А'").arg("'Д'");
            selectUsers(-1, str_filter);
        }
            break;
        case 2:
        {
            QString str_filter = QString("Upper(Substr(surname, 1, 1)) >= (%1) AND Upper(Substr(surname, 1, 1)) <= (%2)").arg("'Е'").arg("'З'");
            selectUsers(-1, str_filter);
        }
            break;
        case 3:
        {
            QString str_filter = QString("Upper(Substr(surname, 1, 1)) >= (%1) AND Upper(Substr(surname, 1, 1)) <= (%2)").arg("'И'").arg("'Л'");
            selectUsers(-1, str_filter);
        }
            break;
        case 4:
        {
            QString str_filter = QString("Upper(Substr(surname, 1, 1)) >= (%1) AND Upper(Substr(surname, 1, 1)) <= (%2)").arg("'М'").arg("'П'");
            selectUsers(-1, str_filter);
        }
            break;
        case 5:
        {
            QString str_filter = QString("Upper(Substr(surname, 1, 1)) >= (%1) AND Upper(Substr(surname, 1, 1)) <= (%2)").arg("'Р'").arg("'У'");
            selectUsers(-1, str_filter);
        }
            break;
        case 6:
        {
            QString str_filter = QString("Upper(Substr(surname, 1, 1)) >= (%1) AND Upper(Substr(surname, 1, 1)) <= (%2)").arg("'Ф'").arg("'Ч'");
            selectUsers(-1, str_filter);
        }
            break;
        case 7:
        {
            QString str_filter = QString("Upper(Substr(surname, 1, 1)) >= (%1) AND Upper(Substr(surname, 1, 1)) <= (%2)").arg("'Ш'").arg("'Я'");
            selectUsers(-1, str_filter);
        }
            break;
    }

}

// работа кнопки "Показать приборы" (отображение в таблице с военнослужащими приборов каждого из них и даты выдачи прибора)
void MainWindow::on_btnShowDevices_clicked()
{
    QSqlDatabase& mainDb = VirtualDB().getDB();

    QSqlQueryModel* extendedModel = new QSqlQueryModel(this);
    QString queryStr =
        "SELECT "
        "  u.surname, "
        "  u.firstname, "
        "  u.middlename, "
        "  u.birthday, "
        "  r.name AS rank_name, "
        "  pd.device_serial, "
        "  pd.issue_date "
        "FROM main.Users u "
        "LEFT JOIN main.Rank r ON u.rankId = r.id "
        "LEFT JOIN devices.person_device pd ON u.id = pd.person_id "
        "ORDER BY u.surname";

    extendedModel->setQuery(queryStr, mainDb);
    if (extendedModel->lastError().isValid()) {
        QMessageBox::warning(this, tr("Ошибка запроса"), extendedModel->lastError().text());
        delete extendedModel;
        return;
    }

    extendedModel->setHeaderData(0, Qt::Horizontal, tr("Фамилия"));
    extendedModel->setHeaderData(1, Qt::Horizontal, tr("Имя"));
    extendedModel->setHeaderData(2, Qt::Horizontal, tr("Отчество"));
    extendedModel->setHeaderData(3, Qt::Horizontal, tr("Дата рождения"));
    extendedModel->setHeaderData(4, Qt::Horizontal, tr("Звание"));
    extendedModel->setHeaderData(5, Qt::Horizontal, tr("Серийный номер"));
    extendedModel->setHeaderData(6, Qt::Horizontal, tr("Дата выдачи"));

    ui->tblUser->setModel(extendedModel);
    for (int i = 0; i < extendedModel->columnCount(); ++i)
        ui->tblUser->showColumn(i);
    ui->tblUser->resizeColumnsToContents();

    btnShowDevices->setVisible(false);
    btnHideDevices->setVisible(true);
    ui->cardUser->setEnabled(false);

    m_isDeviceColumnsShown = true;
}

// Скрыть приборы и веруть таблицу к первоначальному виду
void MainWindow::on_btnHideDevices_clicked()
{
    ui->tblUser->setModel(&modelUsers);

    ui->tblUser->hideColumn(0);
    ui->tblUser->hideColumn(4);
    // ui->tblUser->hideColumn(5); // birthday показываем
    ui->tblUser->hideColumn(6);
    ui->tblUser->hideColumn(7);
    ui->tblUser->hideColumn(8);
    ui->tblUser->hideColumn(9);
    ui->tblUser->hideColumn(10);
    ui->tblUser->hideColumn(11);
    ui->tblUser->hideColumn(13);
    ui->tblUser->hideColumn(14);
    ui->tblUser->horizontalHeader()->moveSection(3, 1);

    modelUsers.select();

    btnShowDevices->setVisible(true);
    btnHideDevices->setVisible(false);
    ui->cardUser->setEnabled(true);

    m_isDeviceColumnsShown = false;
}

//   закладка Карточка *******************************************************************************************************

void MainWindow::on_btnRecPrev_clicked()
{
    if(ui->tblUser->selectionModel()->hasSelection())
    {
        QModelIndexList idxs = ui->tblUser->selectionModel()->selectedRows();
        int row = idxs.at(0).row();
        if(row > 0)
            ui->tblUser->selectRow(row - 1);

    }
    else
    {
        ui->tblUser->selectRow(0);
    }
}

void MainWindow::on_btnRecNext_clicked()
{
    if(ui->tblUser->selectionModel()->hasSelection())
    {
        QModelIndexList idxs = ui->tblUser->selectionModel()->selectedRows();
        int row = idxs.at(0).row();
        if(row < (ui->tblUser->model()->rowCount() - 1))
            ui->tblUser->selectRow(row + 1);
    }
    else
    {
        ui->tblUser->selectRow(0);
    }
}

void MainWindow::on_btnMilitaryNum_clicked()
{
    ui->edtMilitarynum->setText(military_number);
    ui->edtMilitarynum->setModified(true);
}

// раздел Приборы **********************************************************************************************************
void MainWindow::on_Select_Devices_Changed(const QItemSelection &selected, const QItemSelection &deselected)
{
    QModelIndex idx = selected.indexes().at(0);
    int idDevice = modelDevices.data(modelDevices.index(idx.row(), 0, idx.parent())).toInt();
    modelEvents.setFilter(QString("deviceId=%1").arg(idDevice));
}

// раздел История Приборов***********************************************************************************************
// работа кнопки "Обновить"
void MainWindow::on_btnRefreshHistory_clicked()
{
    if (tblDeviceHistory) {
        modelDeviceHistory.setQuery(modelDeviceHistory.query().lastQuery(), VirtualDB().getDB());
        // Задаём русские заголовки снова
        modelDeviceHistory.setHeaderData(0, Qt::Horizontal, tr("Личный №"));
        modelDeviceHistory.setHeaderData(1, Qt::Horizontal, tr("ФИО"));
        modelDeviceHistory.setHeaderData(2, Qt::Horizontal, tr("Серийный номер"));
        modelDeviceHistory.setHeaderData(3, Qt::Horizontal, tr("Дата выдачи"));
        modelDeviceHistory.setHeaderData(4, Qt::Horizontal, tr("Дата возврата"));
        tblDeviceHistory->resizeColumnsToContents();
    }
}

// автообновление
void MainWindow::onToolBoxCurrentChanged(int index)
{
    QWidget* currentPage = ui->toolBox->widget(index);
    // Проверяем, что это наша страница истории
    if (currentPage && currentPage->objectName() == "pgDeviceHistory") {
        modelDeviceHistory.setQuery(modelDeviceHistory.query().lastQuery(), VirtualDB().getDB());
        // Задаём русские заголовки снова
        modelDeviceHistory.setHeaderData(0, Qt::Horizontal, tr("Личный №"));
        modelDeviceHistory.setHeaderData(1, Qt::Horizontal, tr("ФИО"));
        modelDeviceHistory.setHeaderData(2, Qt::Horizontal, tr("Серийный номер"));
        modelDeviceHistory.setHeaderData(3, Qt::Horizontal, tr("Дата выдачи"));
        modelDeviceHistory.setHeaderData(4, Qt::Horizontal, tr("Дата возврата"));
        if (tblDeviceHistory) {
            tblDeviceHistory->resizeColumnsToContents();
        }
    }
}

// раздел Доза **********************************************************************************************************
void MainWindow::on_chkGroupDose_stateChanged(int arg1)
{
    if(arg1 != 0)
    {
        // разрешено фильтровать
        ui->cmbGroupDose->setEnabled(true);
        ui->cmbGroupDose->setCurrentIndex(0);
        ui->cmbGroupDose->setRootModelIndex(QModelIndex());
    }
    else
    {
        ui->cmbGroupDose->setEnabled(false);
    }
}

void MainWindow::on_chkPeriodDose_stateChanged(int arg1)
{
    if(arg1 != 0)
    {
        // разрешено фильтровать
        ui->edtPeriodFrom->setEnabled(true);
        ui->edtPeriodTo->setEnabled(true);
        ui->edtPeriodTo->setDateTime(QDateTime::currentDateTime());
    }
    else
    {
        ui->edtPeriodFrom->setEnabled(false);
        ui->edtPeriodTo->setEnabled(false);
    }
}

void MainWindow::on_btnCalc_clicked()
{
//   proxyDose.setSourceModel(&modelDose);
//   proxyDose.setDynamicSortFilter(true);

   QString str_select;
   QDateTime from = ui->edtPeriodFrom->dateTime();
   QDateTime to = ui->edtPeriodTo->dateTime();

   if(ui->chkGroupDose->isChecked())
   {
       // работаем по выбранному подразделению
       int idGroup = ui->cmbGroupDose->currentData(Qt::UserRole).toInt();


       // отбор по группе
       if(ui->chkPeriodDose->isChecked())
       {
           // за промежуток
           QString fr = from.toString("yyyy-MM-dd hh:mm:ss");
           QString t = to.toString("yyyy-MM-dd hh:mm:ss");
           str_select = LoadDoseSelectScript("group_btw_dose").arg(fr).arg(t).arg(idGroup);
       }
       else
       {
           // за все время
           str_select = LoadDoseSelectScript("group_dose").arg(idGroup);
       }
   }
   else
   {
        // работаем по общему списку военнослужащих
       if(ui->chkPeriodDose->isChecked())
       {
           // за промежуток
           QString fr = from.toString("yyyy-MM-dd hh:mm:ss");
           QString t = to.toString("yyyy-MM-dd hh:mm:ss");
           str_select = LoadDoseSelectScript("full_btw_dose").arg(fr).arg(t);
       }
       else
       {
           // за все время
           str_select = LoadDoseSelectScript("full_dose");
       }
   }
   qDebug() << str_select;
   // перерасчет дозы
   modelDose.setQuery(str_select);


   modelDose.setHeaderData(0, Qt::Horizontal, QObject::tr("фамилия"));
   modelDose.setHeaderData(1, Qt::Horizontal, QObject::tr("имя"));
   modelDose.setHeaderData(2, Qt::Horizontal, QObject::tr("отчество"));
   modelDose.setHeaderData(3, Qt::Horizontal, QObject::tr("личный №"));
   modelDose.setHeaderData(4, Qt::Horizontal, QObject::tr("звание"));
   modelDose.setHeaderData(5, Qt::Horizontal, QObject::tr("Гамма, мЗв"));
   modelDose.setHeaderData(6, Qt::Horizontal, QObject::tr("Нейтроны, мГр"));
   modelDose.setHeaderData(7, Qt::Horizontal, QObject::tr("Подразделение"));

   ui->tblDose->setModel(&modelDose);
//   ui->tblDose->hideColumn(7);
   ui->tblDose->show();
}

// вывод в pdf файл таблицы набранных доз
void MainWindow::on_btnReport_clicked()
{
    QFileDialog fileDialog(this, tr("Сохранить как PDF"));
    fileDialog.setAcceptMode(QFileDialog::AcceptSave);
    fileDialog.setMimeTypeFilters(QStringList("application/pdf"));
    fileDialog.setDefaultSuffix("pdf");
    if (fileDialog.exec() != QDialog::Accepted)
        return;
    QString fileName = fileDialog.selectedFiles().first();
    QPrinter printer(QPrinter::HighResolution);
    printer.setOutputFormat(QPrinter::PdfFormat);
    printer.setPaperSize(QPrinter::A4);
    printer.setOrientation(QPrinter::Portrait);
    printer.setPageMargins(20, 10, 10, 10, QPrinter::Millimeter);
    printer.setOutputFileName(fileName);

    QTextDocument doc;

    QString text("<html>\
                 <head>\
                 <style>\
                 table, th, td {\
                   border: 2px solid black;\
                 }\
                 \
                 th, td {\
                   padding: 3px;\
                   spacing: 1px;\
                 }\
                 </style>\
                 </head>\
                 <body>\
                 <header>\
                   <h1>ОТЧЕТ: Набранная доза.</h1>\
                   <p>Подразделение: %1</p>\
                   <p>Период: %2</p>\
                   <p>      </p>\
                 </header>\
                 <table border><thead>");
    text.append("<tr>");
    for (int i = 0; i < ui->tblDose->model()->columnCount(); i++) {
        text.append("<th>").append(ui->tblDose->model()->headerData(i, Qt::Orientation::Horizontal).toString()).append("</th>");
    }
    text.append("</tr></thead>");
    text.append("<tbody>");
    for (int i = 0; i < ui->tblDose->model()->rowCount(); i++) {
        text.append("<tr>");
        for (int j = 0; j < ui->tblDose->model()->columnCount(); j++) {
            QModelIndex idx = ui->tblDose->model()->index(i, j);
            QVariant val = ui->tblDose->model()->data(idx);
            if (val.isNull()) {
                text.append("<td>").append(QString(" ")).append("</td>");
            }
            else
                text.append("<td>").append(val.toString()).append("</td>");
        }
        text.append("</tr>");
    }
    text.append("</tbody></table>");
    text.append("</body></html>");

    QString strGroup("Все подразделения");
    QString strPeriod = QString("по %1").arg(QDateTime::currentDateTime().toString("yyyy-MM-dd hh:mm"));
    if(ui->chkGroupDose->isChecked())
        strGroup = ui->cmbGroupDose->currentData(Qt::DisplayRole).toString();

    if(ui->chkPeriodDose->isChecked())
    {
        QDateTime from = ui->edtPeriodFrom->dateTime();
        QDateTime to = ui->edtPeriodTo->dateTime();
        strPeriod = QString("c %1 по %2").arg(from.toString("yyyy-MM-dd hh:mm:ss")).arg(to.toString("yyyy-MM-dd hh:mm:ss"));
    }

    text = text.arg(strGroup).arg(strPeriod);
    doc.setHtml(text);
    QSizeF size = printer.paperSize(QPrinter::Point);
    doc.setPageSize(size);
    //doc.setPageSize(printer.pageRect().size());
    doc.print(&printer);
}

// Главное меню *******************************************************************************************************

// Главное меню "Действие" - выключение
void MainWindow::on_actOff_triggered()
{
    close();
}
// Главное меню "Действие" - чтение данных из прибора
void MainWindow::on_actReadData_triggered()
{
    dlgD16XX dlg;
    int ret = dlg.exec();

    // обновляем содержимое
    modelDevices.select();
    modelEvents.select();
}

// Главное меню "Действие" - копирование базы на другой носитель
void MainWindow::on_actCopyDB_triggered()
{
    // создаем новое имя = ДАТА_dosetracker.db
    QString dir = QFileDialog::getExistingDirectory(this, tr("Выбор пути для сохранения базы"),
                                                    "C:\\",
                                                    QFileDialog::ShowDirsOnly
                                                    | QFileDialog::DontResolveSymlinks);

    if (dir.count() > 0)
    {
        // сохраняем файл
        QString newName = dir + QString("/")+ QDateTime::currentDateTime().toString("yyyy_MM_dd_hh_mm_") + "dosetracker.db";

        QString currFile = qApp->applicationDirPath() + "/dosetracker.db";

        QFile oldName(currFile);
        if(!oldName.copy(newName))
        {
           QMessageBox::warning(this, "Внимание", oldName.errorString(), QMessageBox::Yes);
        }
    }
}

// Главное меню "Справка" - помощь
void MainWindow::on_actHelp_triggered()
{
    QFile HelpFile(":/text/help");
    HelpFile.copy(qApp->applicationDirPath().append("/hlp.pdf"));
    QDesktopServices::openUrl(QUrl::fromLocalFile(qApp->applicationDirPath().append("/hlp.pdf")));
}

// Главное меню "Справка" - о программе
void MainWindow::on_actAbout_triggered()
{
    QMessageBox dlgAbout;

    dlgAbout.about(this, QString("2020(с) СофтЭксперт."), QString("Программа учета накопленной дозы радиактивного излучения личным составом."));
}

// Главное меню "Импорт" - добавление списка военнослужащих
void MainWindow::on_actAddUsers_triggered()
{
    QString filename;
    filename = QFileDialog::getOpenFileName(this, "Файл со списком военнослужащих", "", tr("CSV file (*.csv);;All Files (*)"));
    if(filename.isEmpty())
        return;

    // соответствие номеров полей в csv файле и в таблице
    int fieldN[] = {3, 1, 2, 4, 5, 6, 12, 7, 8, 9, 10};
    QFile f(filename);

    if( f.open( QIODevice::ReadOnly | QFile::Text) )
    {
        QSqlRecord record = modelUsers.record();
        // Create a thread to retrieve data from a file
        QTextStream in(&f);
        //in.setCodec("UTF-8");
        QString line = in.readLine(); // чтение заголовка
        //Reads the data up to the end of file
        while (!in.atEnd())
        {
            QString line = in.readLine();
            QString test = line;
            if(test.remove(';').length() > 0)
            {
                int i = 0;
                // consider that the line separated by semicolons into columns
                for (QString item : line.split(";"))
                {
                    record.setValue(fieldN[i], QVariant(item));
                    ++i;
                }
                modelUsers.insertRecord(modelUsers.rowCount(), record);
            }
        }

        f.close();
        modelUsers.select();
    }
}

// Главное меню "Импорт" - добавление списка серийных номеров устройств
void MainWindow::on_actAddDevices_triggered()
{
    QString filename;
    filename = QFileDialog::getOpenFileName(this, "Файл со списком S/N устройств", "", tr("CSV file (*.csv);;All Files (*)"));
    if(filename.isEmpty())
        return;

    // соответствие номеров полей в csv файле и в таблице
    int fieldN[] = {1, 2};
    QFile f(filename);

    if( f.open( QIODevice::ReadOnly | QFile::Text) )
    {
        QSqlRecord record = modelDevices.record();
        // Create a thread to retrieve data from a file
        QTextStream in(&f);
        //in.setCodec("UTF-8");
        QString line = in.readLine(); // чтение заголовка
        //Reads the data up to the end of file
        while (!in.atEnd())
        {
            QString line = in.readLine();
            QString test = line;
            if(test.remove(';').length() > 0)
            {
                int i = 0;
                // consider that the line separated by semicolons into columns
                for (QString item : line.split(";"))
                {
                    record.setValue(fieldN[i], QVariant(item));
                    ++i;
                }
                record.setValue(13, QVariant(1));
                modelDevices.insertRecord(modelDevices.rowCount(), record);
            }
        }

        f.close();
        modelDevices.select();
    }


}







void MainWindow::on_actDeleteDB_triggered()
{
    QMessageBox::StandardButton reply;
    reply = QMessageBox::question(this, "Внимание", "Вы действильно хотите удалить базу данных?", QMessageBox::Yes|QMessageBox::No);
    if (reply == QMessageBox::Yes)
    {
    QSqlDatabase& db = VirtualDB().getDB();
    QStringList tables = db.tables();
    //загружаем скрипт создания БД из ресурсов
    //QFile script(QLatin1String(":/text/resources/data/create_db.sql"));
    QFile script(QLatin1String(":/text/learn_db_52025"));
    if (!script.open(QIODevice::ReadOnly | QIODevice::Text))
    {
        QString err = script.errorString();
        //return Error(InternalError, QString::fromUtf8("Не удалось зачитать скрипт создания базы данных"));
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
                    //return Error(SqlError, err.text());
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


    VirtualDB().reloadDatabase();
    qApp->quit();
    QProcess::startDetached(qApp->arguments()[0], qApp->arguments());
    }
    else
    {
        return;
    }
}


void MainWindow::on_actLoadDB_triggered()
{
    QSqlDatabase& db = VirtualDB().getDB();
    QString dirTo = QCoreApplication::applicationDirPath() + "/dosetracker.db";
    QString dataPath;
    //QDesktopServices::storageLocation(QDesktopServices::DataLocation);
    dataPath = QCoreApplication::applicationDirPath();
    dataPath.append("/dosetracker.db");
    QFile source( dataPath);


    QString filename = QFileDialog::getOpenFileName(this, "Файл с базой данных", "", tr("SQLite (*.db);;All Files (*)"));

    QFile File(filename);
    if (filename.count() > 0)
    {
    db.close();
    source.remove();
    File.copy(dirTo);
    qApp->quit();
    QProcess::startDetached(qApp->arguments()[0], qApp->arguments());
    }
    if(filename.isEmpty())
        return;

}


void MainWindow::on_btnReport_day_clicked()
{
    QString str_select;
    QString today, yesterday;
    QDateTime to = QDateTime::currentDateTime();
    QDateTime from = to.addDays(-1);
    today = to.toString();
    yesterday = from.toString();

    str_select = LoadDoseSelectScript("full_btw_dose").arg(yesterday).arg(today);


    modelDose.setQuery(str_select);


    modelDose.setHeaderData(0, Qt::Horizontal, QObject::tr("фамилия"));
    modelDose.setHeaderData(1, Qt::Horizontal, QObject::tr("имя"));
    modelDose.setHeaderData(2, Qt::Horizontal, QObject::tr("отчество"));
    modelDose.setHeaderData(3, Qt::Horizontal, QObject::tr("личный №"));
    modelDose.setHeaderData(4, Qt::Horizontal, QObject::tr("звание"));
    modelDose.setHeaderData(5, Qt::Horizontal, QObject::tr("Гамма, мЗв"));
    modelDose.setHeaderData(6, Qt::Horizontal, QObject::tr("Нейтроны, мГр"));
    modelDose.setHeaderData(7, Qt::Horizontal, QObject::tr("Подразделение"));

    ui->tblDose_report->setModel(&modelDose);
    //   ui->tblDose->hideColumn(7);
    ui->tblDose_report->show();

}


void MainWindow::on_btnReport_protocol_clicked()
{
    QFileDialog fileDialog(this, tr("Сохранить как PDF"));
    fileDialog.setAcceptMode(QFileDialog::AcceptSave);
    fileDialog.setMimeTypeFilters(QStringList("application/pdf"));
    fileDialog.setDefaultSuffix("pdf");
    if (fileDialog.exec() != QDialog::Accepted)
        return;
    QString fileName = fileDialog.selectedFiles().first();
    QPrinter printer(QPrinter::HighResolution);
    printer.setOutputFormat(QPrinter::PdfFormat);
    printer.setPaperSize(QPrinter::A4);
    printer.setOrientation(QPrinter::Portrait);
    printer.setPageMargins(20, 10, 10, 10, QPrinter::Millimeter);
    printer.setOutputFileName(fileName);

    QTextDocument doc;

    QString text("<html>\
                     <head>\
                     <style>\
                     table, th, td {\
                         border: 2px solid black;\
                 }\
                 \
                 th, td {\
                         padding: 3px;\
                         spacing: 1px;\
                 }\
                 </style>\
                 </head>\
                 <body>\
                 <header>\
                 <h1>ОТЧЕТ: Набранная доза за один день.</h1>\
                              <p>Подразделение: %1</p>\
                     <p>Период: %2</p>\
                     <p>      </p>\
                     </header>\
                     <table border><thead>");
                               text.append("<tr>");
                 for (int i = 0; i < ui->tblDose_report->model()->columnCount(); i++) {
                     text.append("<th>").append(ui->tblDose_report->model()->headerData(i, Qt::Orientation::Horizontal).toString()).append("</th>");
                 }
                 text.append("</tr></thead>");
                 text.append("<tbody>");
                 for (int i = 0; i < ui->tblDose_report->model()->rowCount(); i++) {
                     text.append("<tr>");
                     for (int j = 0; j < ui->tblDose_report->model()->columnCount(); j++) {
                         QModelIndex idx = ui->tblDose_report->model()->index(i, j);
                         QVariant val = ui->tblDose_report->model()->data(idx);
                         if (val.isNull()) {
                             text.append("<td>").append(QString(" ")).append("</td>");
                         }
                         else
                             text.append("<td>").append(val.toString()).append("</td>");
                     }
                     text.append("</tr>");
                 }
                 text.append("</tbody></table>");
                 text.append("</body></html>");

                 QString strGroup("Все подразделения");
                 QString strPeriod = QString("по %1").arg(QDateTime::currentDateTime().toString("yyyy-MM-dd hh:mm"));
                 if(ui->chkGroupDose->isChecked())
                 strGroup = ui->cmbGroupDose->currentData(Qt::DisplayRole).toString();


                 QDateTime to = QDateTime::currentDateTime();
                 QDateTime from = to.addDays(-1);
                 //today = to.toString();
                 //yesterday = from.toString();
                     strPeriod = QString("c %1 по %2").arg(from.toString("yyyy-MM-dd hh:mm:ss")).arg(to.toString("yyyy-MM-dd hh:mm:ss"));


                 text = text.arg(strGroup).arg(strPeriod);
                 doc.setHtml(text);
                 QSizeF size = printer.paperSize(QPrinter::Point);
                 doc.setPageSize(size);
                 //doc.setPageSize(printer.pageRect().size());
                 doc.print(&printer);
}

