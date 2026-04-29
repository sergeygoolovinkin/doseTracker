#ifndef MILITARYTREEVIEW_H
#define MILITARYTREEVIEW_H

#include <QTreeView>


class MilitaryTreeView : public QTreeView {
    Q_OBJECT
public:
    explicit MilitaryTreeView(QWidget *parent = nullptr) :
        QTreeView(parent){
    }
    ~MilitaryTreeView(){};

protected:
    // функция вызывается кода меняется содержимое ноды
    void commitData(QWidget *editor);

};

#endif // MILITARYTREEVIEW_H
