#include "militarytreeview.h"
#include "db.h"
#include <QtSql>
#include "treeitem.h"
#include "treemodel.h"

void MilitaryTreeView::commitData(QWidget *editor)
{
    qDebug("my closeEditor was called!");
    // call the real implementation so that the base class continues to work properly
    QTreeView::commitData(editor);
}
