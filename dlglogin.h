#ifndef DLGLOGIN_H
#define DLGLOGIN_H

#include <QDialog>
#include "transport_d1601.h"

namespace Ui {
class dlgLogin;
}

class dlgLogin : public QDialog
{
    Q_OBJECT

public:
    explicit dlgLogin(QWidget *parent = nullptr);
    ~dlgLogin();

public slots:
    void processWatch();

private slots:
    void on_pushButton_clicked();
    void dataUpdate();

private:
    Ui::dlgLogin* ui;
    QString password;
    //
    Controller* session;
    Transport_D1601::Command cmdSent;
    QTimer *timer;
};

#endif // DLGLOGIN_H
