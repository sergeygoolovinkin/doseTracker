#include "eventsdelegate.h"
#include <QPainter>
#include <QApplication>
#include <QSqlQuery>
#include <QSqlTableModel>
#include <QSqlRecord>
#include "db.h"

EventsDelegate::EventsDelegate(QObject *parent)
    : QStyledItemDelegate(parent)
{
}

void EventsDelegate::paint(QPainter *painter, const QStyleOptionViewItem &option,
                         const QModelIndex &index) const
{
    QStyleOptionViewItem option_new = option;
    switch(index.column())
    {
        case 4:  // тип события
        {
            initStyleOption(&option_new, index);

            switch(index.data().toInt())
            {
            case DeviceAssigned:
                option_new.text = QString("выдан");
                break;
            case DeviceUnassigned:
                option_new.text = QString("сдан");
                break;
            case DeviceUnassignedAnon:
                option_new.text = QString("сдан; без измерений");
                break;
            case ValueED:
                option_new.text = QString("Доза");
                break;
            case ValueMED:
                option_new.text = QString("Мощность");
                break;
            }

            if (option.state & QStyle::State_Selected)
                painter->fillRect(option.rect, option.palette.highlight());

            const QWidget *widget = option.widget;
            QStyle *style = widget ? widget->style() : QApplication::style();
            style->drawControl(QStyle::CE_ItemViewItem, &option_new, painter, widget);

        }
            break;

        case 5:    // величина
        {
            initStyleOption(&option_new, index);

            // величина события
            qreal value = index.data().toReal();
            QSqlRecord rec = dynamic_cast<const QSqlTableModel* >(index.model())->record(index.row());
            if(rec.value("event").toInt() == DeviceAssigned || rec.value("event").toInt() == DeviceUnassigned)
            {
                // по id вщеннослужащего вытягиваем по SQL запросу его параметры для отображения
                QSqlDatabase& db = VirtualDB().getDB();
                QSqlQuery  userInform(db);
                QString device2User("Select firstname, middlename, surname, personalN FROM Users WHERE id = ?");
                userInform.prepare(device2User);
                userInform.addBindValue(rec.value("userId").toInt());


                if (userInform.exec())
                {
                    userInform.next();

                    option_new.text = userInform.value("personalN").toString() + QString(" ") + userInform.value("surname").toString() + QString(" ") + userInform.value("firstname").toString() + QString(" ") + userInform.value("middlename").toString() + QString(" ");
                }
            }
            else
                if(rec.value("event").toInt() == ValueED)
                {
                    switch(rec.value("channel").toInt())
                    {
                    case Gamma:
                        option_new.text = QString("Гамма: ") + index.data().toString() + QString(" мЗв");
                         break;
                   case Neutron:
                        option_new.text = QString("Нейтроны: ") + index.data().toString() + QString(" мГр");
                        break;
                    }
                }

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

QWidget* EventsDelegate::createEditor(QWidget* parent, const QStyleOptionViewItem& option,
                      const QModelIndex &index) const
{
    if(index.column() != 7)
    {
      return nullptr;
    }
    else
        return QStyledItemDelegate::createEditor(parent, option, index);
}
