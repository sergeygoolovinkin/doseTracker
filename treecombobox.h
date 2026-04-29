#ifndef TREECOMBOBOX_H
#define TREECOMBOBOX_H

#include <QComboBox>
#include <QTreeView>
#include <QHeaderView>
#include <QStyledItemDelegate>

class TreeComboBox : public QComboBox
{
public:
    explicit TreeComboBox(QWidget *parent = nullptr) :
        QComboBox(parent){
        m_view = new QTreeView;

        m_view->setFrameShape(QFrame::NoFrame);
        m_view->setEditTriggers(QTreeView::NoEditTriggers);
        m_view->setAlternatingRowColors(true);
        m_view->setSelectionBehavior(QTreeView::SelectRows);
        m_view->setRootIsDecorated(false);
        m_view->setWordWrap(true);
        m_view->setAllColumnsShowFocus(true);
        m_view->setItemsExpandable(false);
        setView(m_view);
        m_view->header()->hide();

        QStyledItemDelegate* itemDelegate = new QStyledItemDelegate();
        setItemDelegate(itemDelegate);
    }

    TreeComboBox();

    void showPopup() override;
    void hidePopup() override;
    void paintEvent(QPaintEvent *) override;

    void hideColumn(int n);
    void expandAll();
    void selectIndex(const QModelIndex &index);

private:
    QTreeView *m_view = nullptr;

public slots:
    // вызывается по обновлению данных в модели, для того чтобы после обновления дерева - раскрыть его
    void onTreeGroupsExpand();


};
#endif // TREECOMBOBOX_H
