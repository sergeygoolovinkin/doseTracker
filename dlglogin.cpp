#include "db.h"
#include "dlglogin.h"
#include "ui_dlglogin.h"
#include <QTimer>
#include <QMessageBox>
#include <QSettings>
#include <QDir>
#include <QFileInfo>
#include <QDebug>

dlgLogin::dlgLogin(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::dlgLogin), password("")
{
    ui->setupUi(this);

    timer = new QTimer(this);
    connect(timer, SIGNAL(timeout()), this, SLOT(processWatch()));

    ui->setupUi(this);
    connect(ui->pushButton, SIGNAL(clicked()), this, SLOT(on_pushButton_clicked()));

    // чтение ini файла
/*
    QString inifile(QCoreApplication::applicationDirPath() + "/config.ini");
    QFileInfo check_file(inifile);
    if (check_file.exists() && check_file.isFile())
    {
        QSettings settings(inifile, QSettings::IniFormat);

        password = settings.value("admin/password", "").toString();
    }
*/
    // запрос параметров считывателя "слепыша"
    // создаем сессию работы с COM портом
    session = new Controller(this);
    connect(session, SIGNAL(data_Updated()), this, SLOT(dataUpdate()));

    auto tr = session->getTransport();
    session->open();
    QByteArray data;
    cmdSent = Transport_D1601::READ_INFO_PARAMS;
    session->send(Transport_D1601::READ_INFO_PARAMS, data);

    timer->start(1000);

}

dlgLogin::~dlgLogin()
{
    delete ui;
    delete session;
    delete timer;
}

void dlgLogin::processWatch()
{
    QString str = QDateTime::currentDateTime().toString();
    //ui->lblMSKtime->setDateTime(QDateTime::currentDateTime());
    //ui->lblLOCALtime->setDateTime(QDateTime::currentDateTime().addSecs(3600*4));
    ui->lblMSKtime->setDateTime(QDateTime::currentDateTimeUtc().addSecs(3600*3));
    ui->lblLOCALtime->setDateTime(QDateTime::currentDateTime());
}


void dlgLogin::on_pushButton_clicked()
{
    bool ret = 0;

    if(password.length() == 4)
    {
        if(QString::compare(ui->edtPassword->text(), password) == 0)
                ret = 1;

        if (ret)
        {
            session->close();
            done(QDialog::Accepted);
        }
        else
        {
            QMessageBox::critical(this, QString::fromUtf8("Ошибка входа"), QString::fromUtf8("Некорректное сочетание логина и пароля"));
            done(QDialog::Rejected);
        }
    }
    else
    {
        session->close();
        // пароль пустой надо показать окно инициализации данных
        done(QDialog::Accepted);
    }
}

void dlgLogin::dataUpdate()
{
   const D1601_data* data = session->getTransport()->getData();
   switch(cmdSent)
   {
       case Transport_D1601::READ_INFO_PARAMS:
       {
           // сверяем номер комплекта у считывателя "слепыша" и номер комплекта в базе
           // чтение административных данных
           QSqlDatabase& db = VirtualDB().getDB();
           QSqlQuery  userInform(db);

           if (userInform.exec("Select * From Admin"))
           {
               userInform.next();
               password = userInform.value("pasword").toString();
               QString military_number = userInform.value("military_number").toString();

               if(userInform.value("complect_number").toString().compare(data->complect_number) == 0)
               {
                   // совпадение
               }
               else
               {
                   // в базе другой номер комплекта
                   // предупреждаем пользователя
                   QMessageBox::StandardButton reply;
                   QString msg = QString("Номер комплекта в базе (%1) не совпадает с номером устройства чтения (%2).\nПри несовпадении номеров в устройстве чтения и базе работа комплекса не возможна.\nИзменить содержимое базы?").arg(userInform.value("complect_number").toString()).arg(data->complect_number);

                   reply = QMessageBox::question(this, "Внимание", msg, QMessageBox::Yes|QMessageBox::No);
                    if (reply == QMessageBox::Yes)
                    {
                        qDebug() << "UPDATE Admin complect_number\n";
                        // переписываем содержимое базы
                        bool ok = userInform.exec(QString::fromLatin1("UPDATE Admin SET complect_number = \"%1\" WHERE pasword=\"%2\"").arg(data->complect_number).arg(password));
                        if(!ok)
                        {
                            QSqlError err = userInform.lastError();
                            qDebug() << err.text() << "\n";
                        }
                    }
                    else
                    {
                        qDebug() << "Close Application\n";
                        QApplication::quit();
                    }
               }
               // отображение данных для пользователя
               ui->lbl_complect->setText(QString("Д16-3 комплект № %1").arg(data->complect_number));
               ui->lbl_military->setText(QString("Войсковая часть № %1").arg(military_number));
           }
       }
        break;

       default:
        break;
   }
}
