/********************************************************************************
** Form generated from reading UI file 'dlglogin.ui'
**
** Created by: Qt User Interface Compiler version 5.12.5
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_DLGLOGIN_H
#define UI_DLGLOGIN_H

#include <QtCore/QVariant>
#include <QtGui/QIcon>
#include <QtWidgets/QApplication>
#include <QtWidgets/QDateTimeEdit>
#include <QtWidgets/QDialog>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QPushButton>

QT_BEGIN_NAMESPACE

class Ui_dlgLogin
{
public:
    QDateTimeEdit *lblLOCALtime;
    QLabel *label;
    QLabel *label_2;
    QLabel *lbl_military;
    QDateTimeEdit *lblMSKtime;
    QLabel *lbl_complect;
    QLabel *label_3;
    QLineEdit *edtPassword;
    QPushButton *pushButton;

    void setupUi(QDialog *dlgLogin)
    {
        if (dlgLogin->objectName().isEmpty())
            dlgLogin->setObjectName(QString::fromUtf8("dlgLogin"));
        dlgLogin->resize(800, 480);
        QFont font;
        font.setFamily(QString::fromUtf8("DejaVu Sans Mono"));
        font.setPointSize(11);
        dlgLogin->setFont(font);
        QIcon icon;
        icon.addFile(QString::fromUtf8(":/icon/resources/icons/exclamation.png"), QSize(), QIcon::Normal, QIcon::Off);
        dlgLogin->setWindowIcon(icon);
        lblLOCALtime = new QDateTimeEdit(dlgLogin);
        lblLOCALtime->setObjectName(QString::fromUtf8("lblLOCALtime"));
        lblLOCALtime->setEnabled(true);
        lblLOCALtime->setGeometry(QRect(520, 10, 271, 30));
        QFont font1;
        font1.setFamily(QString::fromUtf8("DejaVu Sans Mono"));
        font1.setPointSize(16);
        font1.setBold(false);
        font1.setWeight(50);
        lblLOCALtime->setFont(font1);
        lblLOCALtime->setCursor(QCursor(Qt::BlankCursor));
        lblLOCALtime->setFrame(true);
        lblLOCALtime->setAlignment(Qt::AlignCenter);
        lblLOCALtime->setReadOnly(true);
        lblLOCALtime->setButtonSymbols(QAbstractSpinBox::NoButtons);
        label = new QLabel(dlgLogin);
        label->setObjectName(QString::fromUtf8("label"));
        label->setGeometry(QRect(10, 10, 50, 30));
        label->setFont(font1);
        label_2 = new QLabel(dlgLogin);
        label_2->setObjectName(QString::fromUtf8("label_2"));
        label_2->setGeometry(QRect(420, 10, 95, 30));
        label_2->setFont(font1);
        lbl_military = new QLabel(dlgLogin);
        lbl_military->setObjectName(QString::fromUtf8("lbl_military"));
        lbl_military->setGeometry(QRect(130, 170, 551, 51));
        QFont font2;
        font2.setFamily(QString::fromUtf8("DejaVu Sans Mono"));
        font2.setPointSize(26);
        font2.setBold(false);
        font2.setWeight(50);
        lbl_military->setFont(font2);
        lbl_military->setAlignment(Qt::AlignCenter);
        lblMSKtime = new QDateTimeEdit(dlgLogin);
        lblMSKtime->setObjectName(QString::fromUtf8("lblMSKtime"));
        lblMSKtime->setEnabled(true);
        lblMSKtime->setGeometry(QRect(80, 10, 261, 30));
        lblMSKtime->setFont(font1);
        lblMSKtime->setCursor(QCursor(Qt::BlankCursor));
        lblMSKtime->setFrame(true);
        lblMSKtime->setAlignment(Qt::AlignCenter);
        lblMSKtime->setReadOnly(true);
        lblMSKtime->setButtonSymbols(QAbstractSpinBox::NoButtons);
        lblMSKtime->setTimeSpec(Qt::UTC);
        lbl_complect = new QLabel(dlgLogin);
        lbl_complect->setObjectName(QString::fromUtf8("lbl_complect"));
        lbl_complect->setGeometry(QRect(120, 130, 571, 31));
        lbl_complect->setFont(font2);
        lbl_complect->setAlignment(Qt::AlignCenter);
        label_3 = new QLabel(dlgLogin);
        label_3->setObjectName(QString::fromUtf8("label_3"));
        label_3->setGeometry(QRect(226, 250, 161, 35));
        label_3->setFont(font1);
        label_3->setTextFormat(Qt::PlainText);
        edtPassword = new QLineEdit(dlgLogin);
        edtPassword->setObjectName(QString::fromUtf8("edtPassword"));
        edtPassword->setGeometry(QRect(410, 250, 109, 35));
        QFont font3;
        font3.setFamily(QString::fromUtf8("DejaVu Sans Mono"));
        font3.setPointSize(18);
        font3.setBold(false);
        font3.setWeight(50);
        edtPassword->setFont(font3);
        edtPassword->setMaxLength(4);
        edtPassword->setCursorPosition(4);
        edtPassword->setAlignment(Qt::AlignCenter);
        pushButton = new QPushButton(dlgLogin);
        pushButton->setObjectName(QString::fromUtf8("pushButton"));
        pushButton->setGeometry(QRect(340, 360, 91, 61));
        QFont font4;
        font4.setPointSize(16);
        pushButton->setFont(font4);
        pushButton->setAutoDefault(false);

        retranslateUi(dlgLogin);

        QMetaObject::connectSlotsByName(dlgLogin);
    } // setupUi

    void retranslateUi(QDialog *dlgLogin)
    {
        dlgLogin->setWindowTitle(QApplication::translate("dlgLogin", "\320\222\321\205\320\276\320\264", nullptr));
        lblLOCALtime->setDisplayFormat(QApplication::translate("dlgLogin", "dd.MM.yyyy HH:mm:ss", nullptr));
        label->setText(QApplication::translate("dlgLogin", "\320\234\320\241\320\232", nullptr));
        label_2->setText(QApplication::translate("dlgLogin", "\320\234\320\265\321\201\321\202\320\275\320\276\320\265", nullptr));
        lbl_military->setText(QString());
        lblMSKtime->setDisplayFormat(QApplication::translate("dlgLogin", "dd.MM.yyyy HH:mm:ss", nullptr));
        lbl_complect->setText(QString());
        label_3->setText(QApplication::translate("dlgLogin", "\320\222\320\262\320\265\320\264\320\270\321\202\320\265 \320\272\320\276\320\264:", nullptr));
        edtPassword->setText(QApplication::translate("dlgLogin", "1111", nullptr));
        pushButton->setText(QApplication::translate("dlgLogin", "OK", nullptr));
    } // retranslateUi

};

namespace Ui {
    class dlgLogin: public Ui_dlgLogin {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_DLGLOGIN_H
