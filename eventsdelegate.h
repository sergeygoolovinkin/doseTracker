#ifndef EVENTSDELEGATE_H
#define EVENTSDELEGATE_H

#include <QStyledItemDelegate>

class EventsDelegate : public QStyledItemDelegate
{
    Q_OBJECT
public:
    EventsDelegate(QObject *parent = nullptr);

    // Typically these two functions are needed to override if custom display rendering is desired
    void paint(QPainter* painter, const QStyleOptionViewItem& option,
               const QModelIndex& index) const override;
//    QSize sizeHint(const QStyleOptionViewItem& option,
//                   const QModelIndex& index) const override;

    // Typically these four functions are needed to override if custom editing is desired
    QWidget *createEditor(QWidget* parent, const QStyleOptionViewItem& option,
                          const QModelIndex &index) const override;

//    void setEditorData(QWidget* editor, const QModelIndex& index) const override;
//    void setModelData(QWidget* editor, QAbstractItemModel* model,
//                      const QModelIndex& index) const override;

//    void updateEditorGeometry(QWidget* editor, const QStyleOptionViewItem& option,
//                              const QModelIndex& index) const override;
//private slots:
//    void commitAndCloseEditor();
};

#endif // EVENTSDELEGATE_H
