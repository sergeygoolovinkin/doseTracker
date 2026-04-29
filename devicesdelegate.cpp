#include "devicesdelegate.h"
#include <QPainter>
#include <QApplication>
#include <QSqlQuery>
#include "db.h"

DevicesDelegate::DevicesDelegate(QObject *parent)
    : QStyledItemDelegate(parent)
{
}

void DevicesDelegate::paint(QPainter *painter, const QStyleOptionViewItem &option,
                         const QModelIndex &index) const
{
    QStyleOptionViewItem option_new = option;
    switch(index.column())
    {
        case 2:
        {
            initStyleOption(&option_new, index);

            switch(index.data().toInt())
            {
            case 0:
                option_new.text = QString("Д-16-01");
                break;
            case 1:
                option_new.text = QString("Д-16-02");
                break;
            }

            if (option.state & QStyle::State_Selected)
                painter->fillRect(option.rect, option.palette.highlight());

            const QWidget *widget = option.widget;
            QStyle *style = widget ? widget->style() : QApplication::style();
            style->drawControl(QStyle::CE_ItemViewItem, &option_new, painter, widget);

        }
            break;

        case 3:
        {
            initStyleOption(&option_new, index);

            // поиск военнослужащего
            int id = index.data().toInt();
            if(id > 0)
            {
                // по id вщеннослужащего вытягиваем по SQL запросу его параметры для отображения
                QSqlDatabase& db = VirtualDB().getDB();
                QSqlQuery  userInform(db);
                QString device2User("Select firstname, middlename, surname, personalN FROM Users WHERE id = ?");
                userInform.prepare(device2User);
                userInform.addBindValue(id);


                if (userInform.exec())
                {
                    userInform.next();

                    option_new.text = userInform.value("personalN").toString() + QString(" ") + userInform.value("surname").toString() + QString(" ") + userInform.value("firstname").toString() + QString(" ") + userInform.value("middlename").toString() + QString(" ");
                }
            }
            else
                option_new.text = QString("");

            if (option.state & QStyle::State_Selected)
                painter->fillRect(option.rect, option.palette.highlight());

            const QWidget *widget = option.widget;
            QStyle *style = widget ? widget->style() : QApplication::style();
            style->drawControl(QStyle::CE_ItemViewItem, &option_new, painter, widget);

        }
            break;

        default:
            QStyledItemDelegate::paint(painter, option, index);
    }
}
