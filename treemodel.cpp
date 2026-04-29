/****************************************************************************
**
** Copyright (C) 2016 The Qt Company Ltd.
** Contact: https://www.qt.io/licensing/
**
** This file is part of the examples of the Qt Toolkit.
**
** $QT_BEGIN_LICENSE:BSD$
** Commercial License Usage
** Licensees holding valid commercial Qt licenses may use this file in
** accordance with the commercial license agreement provided with the
** Software or, alternatively, in accordance with the terms contained in
** a written agreement between you and The Qt Company. For licensing terms
** and conditions see https://www.qt.io/terms-conditions. For further
** information use the contact form at https://www.qt.io/contact-us.
**
** BSD License Usage
** Alternatively, you may use this file under the terms of the BSD license
** as follows:
**
** "Redistribution and use in source and binary forms, with or without
** modification, are permitted provided that the following conditions are
** met:
**   * Redistributions of source code must retain the above copyright
**     notice, this list of conditions and the following disclaimer.
**   * Redistributions in binary form must reproduce the above copyright
**     notice, this list of conditions and the following disclaimer in
**     the documentation and/or other materials provided with the
**     distribution.
**   * Neither the name of The Qt Company Ltd nor the names of its
**     contributors may be used to endorse or promote products derived
**     from this software without specific prior written permission.
**
**
** THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS
** "AS IS" AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT
** LIMITED TO, THE IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR
** A PARTICULAR PURPOSE ARE DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT
** OWNER OR CONTRIBUTORS BE LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL,
** SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT
** LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES; LOSS OF USE,
** DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON ANY
** THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT
** (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE
** OF THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE."
**
** $QT_END_LICENSE$
**
****************************************************************************/

/*
    treemodel.cpp

    Provides a simple tree model to show how to create and use hierarchical
    models.
*/

#include "treeitem.h"
#include "treemodel.h"
#include "db.h"

#include <QSqlTableModel>
#include <QSqlQuery>
#include <QSqlRecord>
#include <QDebug>
#include <QTextStream>
#include <QMessageBox>

//! [0]
GroupsModel::GroupsModel(const QString &sql_query, QObject *parent)
    : QAbstractItemModel(parent)
{
    QList<QVariant> rootData;
    rootData << "Подразделение" << "Кол-во" << "Доза";
    rootItem = new TreeItem(rootData);
    setupModelData(sql_query);
}
//! [0]

//! [1]
GroupsModel::~GroupsModel()
{
    delete rootItem;
}
//! [1]

//! [2]
int GroupsModel::columnCount(const QModelIndex &parent) const
{
    if (parent.isValid())
        return static_cast<TreeItem*>(parent.internalPointer())->columnCount();
    else
        return rootItem->columnCount();
}
//! [2]

//! [3]
QVariant GroupsModel::data(const QModelIndex &index, int role) const
{
    QVariant result;

    if (!index.isValid())
        return QVariant();

    TreeItem *item = static_cast<TreeItem*>(index.internalPointer());
    switch( role )
    {
        case Qt::UserRole+6:
            result = item->data(6); // return rid
            break;
        case Qt::UserRole+2:
            result = item->path(); // return путь по дереву
            break;
        case Qt::UserRole:
            result = item->data(3); // return Id
            break;
        case Qt::DisplayRole:
            result = item->data(index.column()); // return Name
            break;
        default:
            break;
    }

    return result;
}

bool GroupsModel::setData(const QModelIndex &index, const QVariant &value, int role)
{
    bool result = false;

    if (!index.isValid())
        return result;

    TreeItem *item = static_cast<TreeItem*>(index.internalPointer());
    switch( role )
    {
        case Qt::UserRole+6:
            item->setData(6, value);
            result = true; // set rid
            break;
         case Qt::UserRole+2:
            result = false; // return путь по дереву
            break;
        case Qt::UserRole:
            item->setData(3, value);
            result = true; // set Id
            break;
        case Qt::EditRole:
        case Qt::DisplayRole:
            item->setData(index.column(), value); // set Name, count, dose
            if(index.column() == 0)
            {
                // если меняют название ноды - надо сохранить в таблицу
                QSqlDatabase& db = VirtualDB().getDB();
                bool inTransaction = db.transaction();

                QSqlQuery query;
                QString strError;
                bool ok = query.exec(QString::fromLatin1("UPDATE 'Groups' SET name = \"%1\" WHERE id = %2").arg(value.toString()).arg(item->data(3).toInt()));
                if(!ok)
                {
                    QSqlError err = query.lastError();
                    strError = err.text();
                }
                db.commit();
            }
            result = true; // set fields
            break;
        default:
            break;
    }

    return result;

}

TreeItem* GroupsModel::item(const QModelIndex &index) const
{
    if (!index.isValid())
        return nullptr;

    TreeItem *item = static_cast<TreeItem*>(index.internalPointer());

    return item;
}
//! [3]

//! [4]
Qt::ItemFlags GroupsModel::flags(const QModelIndex &index) const
{
    if (!index.isValid())
        return 0;
    if(index.column() == 0)
        return QAbstractItemModel::flags(index) | Qt::ItemIsEditable;


    return QAbstractItemModel::flags(index);
}
//! [4]

//! [5]
QVariant GroupsModel::headerData(int section, Qt::Orientation orientation,
                               int role) const
{
    if (orientation == Qt::Horizontal && role == Qt::DisplayRole)
        return rootItem->data(section);

    return QVariant();
}
//! [5]

//! [6]
QModelIndex GroupsModel::index(int row, int column, const QModelIndex &parent)
            const
{
    if (!hasIndex(row, column, parent))
        return QModelIndex();

    TreeItem *parentItem;

    if (!parent.isValid())
        parentItem = rootItem;
    else
        parentItem = static_cast<TreeItem*>(parent.internalPointer());

    TreeItem *childItem = parentItem->child(row);
    if (childItem)
        return createIndex(row, column, childItem);
    else
        return QModelIndex();
}
//! [6]

//! [7]
QModelIndex GroupsModel::parent(const QModelIndex &index) const
{
    if (!index.isValid())
        return QModelIndex();

    TreeItem *childItem = static_cast<TreeItem*>(index.internalPointer());
    TreeItem *parentItem = childItem->parentItem();

    if (parentItem == rootItem)
        return QModelIndex();

    return createIndex(parentItem->row(), 0, parentItem);
}
//! [7]

//! [8]
int GroupsModel::rowCount(const QModelIndex &parent) const
{
    TreeItem *parentItem;
    if (parent.column() > 0)
        return 0;

    if (!parent.isValid())
        parentItem = rootItem;
    else
        parentItem = static_cast<TreeItem*>(parent.internalPointer());

    return parentItem->childCount();
}
//! [8]

bool GroupsModel::removeRows(int row, int count, const QModelIndex &parent)
{
    TreeItem *parentItem;

    // id удаляемой записи
    int id = data(index(row, 0, parent), Qt::UserRole).toInt();

    beginRemoveRows(parent, row, (row + count - 1));

    if (parent.column() > 0)
        return false;

    if (!parent.isValid())
        parentItem = rootItem;
    else
        parentItem = static_cast<TreeItem*>(parent.internalPointer());

    if((row + count) > parentItem->childCount())
    {
        endRemoveRows();
        return false;
    }
        parentItem->removeRows(row, count);

    endRemoveRows();

    // удаляем запись из таблицы "Groups" по значению id
    QSqlDatabase& db = VirtualDB().getDB();
    bool inTransaction = db.transaction();

    QSqlQuery query;
    bool ok = query.exec(QString::fromLatin1("DELETE FROM 'Groups' WHERE id = %1").arg(id));

    db.commit();

    return true;
}

bool GroupsModel::insertRows(int row, int count, const QModelIndex &parent)
{
    TreeItem *parentItem, *newItem;

    beginInsertRows(parent, row, (row + count - 1));

    if (!parent.isValid())
        parentItem = rootItem;
    else
        parentItem = static_cast<TreeItem*>(parent.internalPointer());

    // вставляем ноду
    parentItem->insertRows(row, count);
    endInsertRows();

    // работа с таблицей
    // добавляем запись в таблицу "Groups"
    QSqlDatabase& db = VirtualDB().getDB();
    bool inTransaction = db.transaction();

    QSqlQuery query;
    QString strError;
    bool ok = query.exec(QString::fromLatin1("INSERT INTO 'Groups' (pid, rid, name, description, ro) VALUES( %1, %2, \"%3\", \"\", 0 )").arg(parentItem->data(3).toInt()).arg(row+1).arg("Новое подразделение"));
    if(ok == false)
        strError = query.lastError().text();
    // получаем id записи
    int id = query.lastInsertId().toInt();

    // указатель на добавленную
    newItem = parentItem->child(row);
    // запоминаем pid родителя
    newItem->setData(4, parentItem->data(3));
    // запоминаем id ноды
    newItem->setData(3, id);

    // перенумеровываем порядковый номер у всех нод донного уровня
    // переназначить rid у всех последующих соседей
    for(int i = 0; i < parentItem->childCount(); ++i)
    {
        parentItem->child(i)->setData(6, QVariant(i+1));
        int id = parentItem->child(i)->data(3).toInt();  // получить id данной записи
        // изменяем поле rid в таблице
        bool ok = query.exec(QString::fromLatin1("UPDATE 'Groups' SET rid = %1 WHERE id = %2").arg(i+1).arg(id));
    }
    db.commit();

    return true;
}

QString GroupsModel::LoadDoseSelectScript(QString sql_name)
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

void GroupsModel::setupModelData(const QString &table)
{
    qDebug() << ">>> setupModelData started, table:" << table;
    QSqlTableModel Groups;
    Groups.setTable(table);
    Groups.setSort(2, Qt::SortOrder::AscendingOrder);
    Groups.select();

    // очистка дерева, если оно есть
    if(rootItem->childCount() > 0)
    {
        delete rootItem;
        QList<QVariant> rootData;
        rootData << QVariant("Подразделение") << QVariant("Кол-во") << QVariant("Доза, мЗв");
        rootItem = new TreeItem(rootData);
    }

    QHash<int, TreeItem*> sortedItems;
    QSqlDatabase& db = VirtualDB().getDB();

    QSqlQuery  groupInform(db);
    QString usersInGroups = LoadDoseSelectScript("bygroup_dose");
    qDebug() << ">>> Query executed, rows:" << groupInform.size();

    while(groupInform.next())
    {
        QString name = groupInform.value("name").toString();
        int id = groupInform.value("gid").toInt();
        int pid = groupInform.value("pid").toInt();
        int rid = groupInform.value("rid").toInt();
        int ro = groupInform.value("ro").toInt();
        int cnt = groupInform.value("cnt").toInt();
        float dose = groupInform.value("dose").toFloat();
        QList<QVariant> dataItem;
        dataItem << QVariant(name) << QVariant(cnt) << QVariant(dose) << QVariant(id) << QVariant(pid) << QVariant(ro) << QVariant(rid);
        TreeItem *item = new TreeItem(dataItem);
        sortedItems[id] = item;
    }
    qDebug() << ">>> Reading rows done, building tree...";


    int cnt = 0;
    groupInform.first();
    do
    {
        try {
            int pid = groupInform.value("pid").toInt();
            int id  = groupInform.value("gid").toInt();
            cnt     += groupInform.value("cnt").toInt();
            if(pid != 0)
            {
                sortedItems[id]->setParentItem(sortedItems[pid]);
                sortedItems[pid]->appendChild(sortedItems[id]);
            }
            else
            {
                sortedItems[id]->setParentItem(rootItem);
                rootItem->appendChild(sortedItems[id]);
            }

        } catch (...) {
            return;
        }

    } while(groupInform.next());

    // общее число военнослужащих
    rootItem->setData(1, QString("Кол-во: %1").arg(cnt));
    rootItem->setData(2, QString("Доза, мЗв"));
}

void GroupsModel::reset_data()
{
  beginResetModel();
  setupModelData("Groups");
  endResetModel();
}
