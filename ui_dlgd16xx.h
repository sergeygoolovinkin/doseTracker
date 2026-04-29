/********************************************************************************
** Form generated from reading UI file 'dlgd16xx.ui'
**
** Created by: Qt User Interface Compiler version 5.12.5
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_DLGD16XX_H
#define UI_DLGD16XX_H

#include <QtCore/QVariant>
#include <QtGui/QIcon>
#include <QtWidgets/QApplication>
#include <QtWidgets/QCheckBox>
#include <QtWidgets/QDialog>
#include <QtWidgets/QGridLayout>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QHeaderView>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QListView>
#include <QtWidgets/QProgressBar>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QSplitter>
#include <QtWidgets/QTabWidget>
#include <QtWidgets/QTableView>
#include <QtWidgets/QWidget>
#include "treecombobox.h"

QT_BEGIN_NAMESPACE

class Ui_dlgD16XX
{
public:
    QPushButton *btnClose;
    TreeComboBox *cmbGroupUser;
    QCheckBox *chkGroup;
    QSplitter *splitter;
    QWidget *layoutWidget_8;
    QGridLayout *gridLayout;
    QTableView *tblUser;
    QTableView *tblDevices;
    QTableView *tblEvents;
    QTabWidget *tabWidget;
    QWidget *tab;
    QPushButton *btnSave;
    QWidget *layoutWidget_7;
    QHBoxLayout *horizontalLayout_2;
    QLabel *label;
    QLineEdit *edt_complect;
    QPushButton *btnAddDevice;
    QWidget *layoutWidget_6;
    QHBoxLayout *horizontalLayout;
    QLabel *label_4;
    QLabel *label_5;
    QLabel *label_6;
    QPushButton *btnGetBack;
    QPushButton *btnRequest;
    QListView *listView;
    QWidget *layoutWidget;
    QHBoxLayout *horizontalLayout_3;
    QLabel *label_2;
    QLineEdit *edt_serial;
    QWidget *layoutWidget_4;
    QHBoxLayout *horizontalLayout_5;
    QPushButton *btnMeasure;
    QProgressBar *progressBar;
    QWidget *layoutWidget_5;
    QHBoxLayout *horizontalLayout_4;
    QLabel *label_3;
    QLineEdit *edt_personal;
    QPushButton *btnSetUser;
    QPushButton *btnChangeComplectN;
    QWidget *tab_2;
    QPushButton *btnRequest_IrDA;
    QWidget *layoutWidget_2;
    QHBoxLayout *horizontalLayout_6;
    QLabel *label_7;
    QLineEdit *edt_D1602_serial;
    QPushButton *btnAddDeviceIrDA;
    QPushButton *btnGetBackIrDA;
    QPushButton *btnSetUserIrDA;
    QWidget *layoutWidget_3;
    QHBoxLayout *horizontalLayout_7;
    QPushButton *btnMeasure_IrDA;
    QProgressBar *progressBar_2;
    QPushButton *btnSaveIrDA;
    QPushButton *btnReset_IrDA;
    QLabel *lblDoseValue;

    void setupUi(QDialog *dlgD16XX)
    {
        if (dlgD16XX->objectName().isEmpty())
            dlgD16XX->setObjectName(QString::fromUtf8("dlgD16XX"));
        dlgD16XX->setEnabled(true);
        dlgD16XX->resize(800, 480);
        dlgD16XX->setMaximumSize(QSize(800, 480));
        QFont font;
        font.setFamily(QString::fromUtf8("DejaVu Sans Mono"));
        font.setPointSize(10);
        dlgD16XX->setFont(font);
        QIcon icon;
        icon.addFile(QString::fromUtf8(":/icon/resources/icons/link.png"), QSize(), QIcon::Normal, QIcon::Off);
        dlgD16XX->setWindowIcon(icon);
        dlgD16XX->setModal(true);
        btnClose = new QPushButton(dlgD16XX);
        btnClose->setObjectName(QString::fromUtf8("btnClose"));
        btnClose->setGeometry(QRect(110, 440, 75, 23));
        QFont font1;
        font1.setFamily(QString::fromUtf8("DejaVu Sans Mono"));
        font1.setPointSize(10);
        font1.setBold(true);
        btnClose->setFont(font1);
        cmbGroupUser = new TreeComboBox(dlgD16XX);
        cmbGroupUser->setObjectName(QString::fromUtf8("cmbGroupUser"));
        cmbGroupUser->setGeometry(QRect(350, 10, 441, 22));
        chkGroup = new QCheckBox(dlgD16XX);
        chkGroup->setObjectName(QString::fromUtf8("chkGroup"));
        chkGroup->setGeometry(QRect(330, 10, 16, 17));
        splitter = new QSplitter(dlgD16XX);
        splitter->setObjectName(QString::fromUtf8("splitter"));
        splitter->setGeometry(QRect(330, 40, 461, 431));
        splitter->setOrientation(Qt::Vertical);
        layoutWidget_8 = new QWidget(splitter);
        layoutWidget_8->setObjectName(QString::fromUtf8("layoutWidget_8"));
        gridLayout = new QGridLayout(layoutWidget_8);
        gridLayout->setObjectName(QString::fromUtf8("gridLayout"));
        gridLayout->setContentsMargins(0, 0, 0, 0);
        tblUser = new QTableView(layoutWidget_8);
        tblUser->setObjectName(QString::fromUtf8("tblUser"));
        tblUser->setFont(font);
        tblUser->setEditTriggers(QAbstractItemView::NoEditTriggers);
        tblUser->setSelectionMode(QAbstractItemView::SingleSelection);
        tblUser->setSelectionBehavior(QAbstractItemView::SelectRows);
        tblUser->horizontalHeader()->setStretchLastSection(true);

        gridLayout->addWidget(tblUser, 0, 0, 1, 1);

        tblDevices = new QTableView(layoutWidget_8);
        tblDevices->setObjectName(QString::fromUtf8("tblDevices"));
        tblDevices->setEditTriggers(QAbstractItemView::NoEditTriggers);
        tblDevices->setSelectionMode(QAbstractItemView::SingleSelection);
        tblDevices->setSelectionBehavior(QAbstractItemView::SelectRows);
        tblDevices->horizontalHeader()->setStretchLastSection(true);

        gridLayout->addWidget(tblDevices, 1, 0, 1, 1);

        tblEvents = new QTableView(layoutWidget_8);
        tblEvents->setObjectName(QString::fromUtf8("tblEvents"));
        tblEvents->horizontalHeader()->setStretchLastSection(true);

        gridLayout->addWidget(tblEvents, 2, 0, 1, 1);

        splitter->addWidget(layoutWidget_8);
        tabWidget = new QTabWidget(dlgD16XX);
        tabWidget->setObjectName(QString::fromUtf8("tabWidget"));
        tabWidget->setGeometry(QRect(0, 10, 331, 421));
        tab = new QWidget();
        tab->setObjectName(QString::fromUtf8("tab"));
        btnSave = new QPushButton(tab);
        btnSave->setObjectName(QString::fromUtf8("btnSave"));
        btnSave->setEnabled(false);
        btnSave->setGeometry(QRect(10, 360, 311, 23));
        layoutWidget_7 = new QWidget(tab);
        layoutWidget_7->setObjectName(QString::fromUtf8("layoutWidget_7"));
        layoutWidget_7->setGeometry(QRect(10, 40, 311, 26));
        horizontalLayout_2 = new QHBoxLayout(layoutWidget_7);
        horizontalLayout_2->setObjectName(QString::fromUtf8("horizontalLayout_2"));
        horizontalLayout_2->setContentsMargins(0, 0, 0, 0);
        label = new QLabel(layoutWidget_7);
        label->setObjectName(QString::fromUtf8("label"));

        horizontalLayout_2->addWidget(label);

        edt_complect = new QLineEdit(layoutWidget_7);
        edt_complect->setObjectName(QString::fromUtf8("edt_complect"));
        edt_complect->setReadOnly(false);

        horizontalLayout_2->addWidget(edt_complect);

        btnAddDevice = new QPushButton(tab);
        btnAddDevice->setObjectName(QString::fromUtf8("btnAddDevice"));
        btnAddDevice->setEnabled(false);
        btnAddDevice->setGeometry(QRect(10, 130, 311, 23));
        layoutWidget_6 = new QWidget(tab);
        layoutWidget_6->setObjectName(QString::fromUtf8("layoutWidget_6"));
        layoutWidget_6->setGeometry(QRect(10, 290, 311, 18));
        horizontalLayout = new QHBoxLayout(layoutWidget_6);
        horizontalLayout->setObjectName(QString::fromUtf8("horizontalLayout"));
        horizontalLayout->setContentsMargins(0, 0, 0, 0);
        label_4 = new QLabel(layoutWidget_6);
        label_4->setObjectName(QString::fromUtf8("label_4"));

        horizontalLayout->addWidget(label_4);

        label_5 = new QLabel(layoutWidget_6);
        label_5->setObjectName(QString::fromUtf8("label_5"));

        horizontalLayout->addWidget(label_5);

        label_6 = new QLabel(layoutWidget_6);
        label_6->setObjectName(QString::fromUtf8("label_6"));

        horizontalLayout->addWidget(label_6);

        btnGetBack = new QPushButton(tab);
        btnGetBack->setObjectName(QString::fromUtf8("btnGetBack"));
        btnGetBack->setEnabled(false);
        btnGetBack->setGeometry(QRect(10, 220, 311, 23));
        btnRequest = new QPushButton(tab);
        btnRequest->setObjectName(QString::fromUtf8("btnRequest"));
        btnRequest->setGeometry(QRect(10, 10, 311, 23));
        listView = new QListView(tab);
        listView->setObjectName(QString::fromUtf8("listView"));
        listView->setGeometry(QRect(10, 310, 311, 51));
        listView->setFont(font);
        listView->setEditTriggers(QAbstractItemView::NoEditTriggers);
        listView->setSelectionBehavior(QAbstractItemView::SelectRows);
        layoutWidget = new QWidget(tab);
        layoutWidget->setObjectName(QString::fromUtf8("layoutWidget"));
        layoutWidget->setGeometry(QRect(10, 100, 311, 26));
        horizontalLayout_3 = new QHBoxLayout(layoutWidget);
        horizontalLayout_3->setObjectName(QString::fromUtf8("horizontalLayout_3"));
        horizontalLayout_3->setContentsMargins(0, 0, 0, 0);
        label_2 = new QLabel(layoutWidget);
        label_2->setObjectName(QString::fromUtf8("label_2"));

        horizontalLayout_3->addWidget(label_2);

        edt_serial = new QLineEdit(layoutWidget);
        edt_serial->setObjectName(QString::fromUtf8("edt_serial"));
        edt_serial->setReadOnly(false);

        horizontalLayout_3->addWidget(edt_serial);

        layoutWidget_4 = new QWidget(tab);
        layoutWidget_4->setObjectName(QString::fromUtf8("layoutWidget_4"));
        layoutWidget_4->setGeometry(QRect(10, 260, 311, 26));
        horizontalLayout_5 = new QHBoxLayout(layoutWidget_4);
        horizontalLayout_5->setObjectName(QString::fromUtf8("horizontalLayout_5"));
        horizontalLayout_5->setContentsMargins(0, 0, 0, 0);
        btnMeasure = new QPushButton(layoutWidget_4);
        btnMeasure->setObjectName(QString::fromUtf8("btnMeasure"));

        horizontalLayout_5->addWidget(btnMeasure);

        progressBar = new QProgressBar(layoutWidget_4);
        progressBar->setObjectName(QString::fromUtf8("progressBar"));
        progressBar->setValue(24);
        progressBar->setTextVisible(false);

        horizontalLayout_5->addWidget(progressBar);

        layoutWidget_5 = new QWidget(tab);
        layoutWidget_5->setObjectName(QString::fromUtf8("layoutWidget_5"));
        layoutWidget_5->setGeometry(QRect(10, 160, 311, 26));
        horizontalLayout_4 = new QHBoxLayout(layoutWidget_5);
        horizontalLayout_4->setObjectName(QString::fromUtf8("horizontalLayout_4"));
        horizontalLayout_4->setContentsMargins(0, 0, 0, 0);
        label_3 = new QLabel(layoutWidget_5);
        label_3->setObjectName(QString::fromUtf8("label_3"));

        horizontalLayout_4->addWidget(label_3);

        edt_personal = new QLineEdit(layoutWidget_5);
        edt_personal->setObjectName(QString::fromUtf8("edt_personal"));

        horizontalLayout_4->addWidget(edt_personal);

        btnSetUser = new QPushButton(tab);
        btnSetUser->setObjectName(QString::fromUtf8("btnSetUser"));
        btnSetUser->setGeometry(QRect(10, 190, 311, 23));
        btnChangeComplectN = new QPushButton(tab);
        btnChangeComplectN->setObjectName(QString::fromUtf8("btnChangeComplectN"));
        btnChangeComplectN->setEnabled(false);
        btnChangeComplectN->setGeometry(QRect(10, 70, 311, 23));
        tabWidget->addTab(tab, QString());
        tab_2 = new QWidget();
        tab_2->setObjectName(QString::fromUtf8("tab_2"));
        btnRequest_IrDA = new QPushButton(tab_2);
        btnRequest_IrDA->setObjectName(QString::fromUtf8("btnRequest_IrDA"));
        btnRequest_IrDA->setGeometry(QRect(10, 10, 311, 23));
        layoutWidget_2 = new QWidget(tab_2);
        layoutWidget_2->setObjectName(QString::fromUtf8("layoutWidget_2"));
        layoutWidget_2->setGeometry(QRect(10, 100, 311, 26));
        horizontalLayout_6 = new QHBoxLayout(layoutWidget_2);
        horizontalLayout_6->setObjectName(QString::fromUtf8("horizontalLayout_6"));
        horizontalLayout_6->setContentsMargins(0, 0, 0, 0);
        label_7 = new QLabel(layoutWidget_2);
        label_7->setObjectName(QString::fromUtf8("label_7"));

        horizontalLayout_6->addWidget(label_7);

        edt_D1602_serial = new QLineEdit(layoutWidget_2);
        edt_D1602_serial->setObjectName(QString::fromUtf8("edt_D1602_serial"));
        edt_D1602_serial->setReadOnly(false);

        horizontalLayout_6->addWidget(edt_D1602_serial);

        btnAddDeviceIrDA = new QPushButton(tab_2);
        btnAddDeviceIrDA->setObjectName(QString::fromUtf8("btnAddDeviceIrDA"));
        btnAddDeviceIrDA->setEnabled(false);
        btnAddDeviceIrDA->setGeometry(QRect(10, 130, 311, 23));
        btnGetBackIrDA = new QPushButton(tab_2);
        btnGetBackIrDA->setObjectName(QString::fromUtf8("btnGetBackIrDA"));
        btnGetBackIrDA->setEnabled(false);
        btnGetBackIrDA->setGeometry(QRect(10, 250, 311, 23));
        btnSetUserIrDA = new QPushButton(tab_2);
        btnSetUserIrDA->setObjectName(QString::fromUtf8("btnSetUserIrDA"));
        btnSetUserIrDA->setGeometry(QRect(10, 220, 311, 23));
        layoutWidget_3 = new QWidget(tab_2);
        layoutWidget_3->setObjectName(QString::fromUtf8("layoutWidget_3"));
        layoutWidget_3->setGeometry(QRect(10, 290, 311, 26));
        horizontalLayout_7 = new QHBoxLayout(layoutWidget_3);
        horizontalLayout_7->setObjectName(QString::fromUtf8("horizontalLayout_7"));
        horizontalLayout_7->setContentsMargins(0, 0, 0, 0);
        btnMeasure_IrDA = new QPushButton(layoutWidget_3);
        btnMeasure_IrDA->setObjectName(QString::fromUtf8("btnMeasure_IrDA"));

        horizontalLayout_7->addWidget(btnMeasure_IrDA);

        progressBar_2 = new QProgressBar(layoutWidget_3);
        progressBar_2->setObjectName(QString::fromUtf8("progressBar_2"));
        progressBar_2->setValue(24);
        progressBar_2->setTextVisible(false);

        horizontalLayout_7->addWidget(progressBar_2);

        btnSaveIrDA = new QPushButton(tab_2);
        btnSaveIrDA->setObjectName(QString::fromUtf8("btnSaveIrDA"));
        btnSaveIrDA->setEnabled(false);
        btnSaveIrDA->setGeometry(QRect(10, 360, 311, 23));
        btnReset_IrDA = new QPushButton(tab_2);
        btnReset_IrDA->setObjectName(QString::fromUtf8("btnReset_IrDA"));
        btnReset_IrDA->setGeometry(QRect(230, 330, 90, 24));
        btnReset_IrDA->setStyleSheet(QString::fromUtf8("color: rgb(255, 0, 0);"));
        lblDoseValue = new QLabel(tab_2);
        lblDoseValue->setObjectName(QString::fromUtf8("lblDoseValue"));
        lblDoseValue->setGeometry(QRect(10, 330, 211, 16));
        QFont font2;
        font2.setFamily(QString::fromUtf8("Segoe UI"));
        font2.setPointSize(12);
        font2.setBold(true);
        lblDoseValue->setFont(font2);
        lblDoseValue->setTextFormat(Qt::PlainText);
        lblDoseValue->setAlignment(Qt::AlignRight|Qt::AlignTrailing|Qt::AlignVCenter);
        tabWidget->addTab(tab_2, QString());

        retranslateUi(dlgD16XX);

        tabWidget->setCurrentIndex(0);


        QMetaObject::connectSlotsByName(dlgD16XX);
    } // setupUi

    void retranslateUi(QDialog *dlgD16XX)
    {
        dlgD16XX->setWindowTitle(QApplication::translate("dlgD16XX", "\320\240\320\260\320\261\320\276\321\202\320\260 \321\201 \321\203\321\201\321\202\321\200\320\276\320\271\321\201\321\202\320\262\320\276\320\274", nullptr));
        btnClose->setText(QApplication::translate("dlgD16XX", "\320\227\320\260\320\272\321\200\321\213\321\202\321\214", nullptr));
        chkGroup->setText(QString());
        btnSave->setText(QApplication::translate("dlgD16XX", "\320\241\320\276\321\205\321\200\320\260\320\275\320\270\321\202\321\214 \321\200\320\265\320\267\321\203\320\273\321\214\321\202\320\260\321\202 \320\270\320\267\320\274\320\265\321\200\320\265\320\275\320\270\320\271", nullptr));
        label->setText(QApplication::translate("dlgD16XX", "\342\204\226 \320\272\320\276\320\274\320\277\320\273\320\265\320\272\321\202", nullptr));
        btnAddDevice->setText(QApplication::translate("dlgD16XX", "\320\224\320\276\320\261\320\260\320\262\320\270\321\202\321\214 \321\201\320\265\321\200\320\270\320\271\320\275\321\213\320\271 \320\275\320\276\320\274\320\265\321\200 \320\262 \320\261\320\260\320\267\321\203", nullptr));
        label_4->setText(QApplication::translate("dlgD16XX", "\320\224\320\260\321\202\320\260", nullptr));
        label_5->setText(QApplication::translate("dlgD16XX", "\320\224\320\276\320\267\320\260 (\320\274\320\227\320\262)", nullptr));
        label_6->setText(QApplication::translate("dlgD16XX", "\320\242\320\270\320\277", nullptr));
        btnGetBack->setText(QApplication::translate("dlgD16XX", "\320\222\320\276\320\267\320\262\321\200\320\260\321\202 \321\203\321\201\321\202\321\200\320\276\320\271\321\201\321\202\320\262\320\260", nullptr));
        btnRequest->setText(QApplication::translate("dlgD16XX", "\320\267\320\260\320\277\321\200\320\276\321\201 \320\270\320\275\321\204\320\276\321\200\320\274\320\260\321\206\320\270\320\270", nullptr));
        label_2->setText(QApplication::translate("dlgD16XX", "\342\204\226 \321\201\320\265\321\200\320\270\320\271\320\275\321\213\320\271", nullptr));
        btnMeasure->setText(QApplication::translate("dlgD16XX", "\320\230\320\267\320\274\320\265\321\200\320\265\320\275\320\270\320\265", nullptr));
        progressBar->setFormat(QApplication::translate("dlgD16XX", "%p%", nullptr));
        label_3->setText(QApplication::translate("dlgD16XX", "\342\204\226 \320\277\320\265\321\200\321\201\320\276\320\275\320\260\320\273\321\214\320\275\321\213\320\271", nullptr));
        btnSetUser->setText(QApplication::translate("dlgD16XX", "\320\235\320\260\320\267\320\275\320\260\321\207\320\270\321\202\321\214", nullptr));
        btnChangeComplectN->setText(QApplication::translate("dlgD16XX", "\320\230\320\267\320\274\320\265\320\275\320\270\321\202\321\214 \320\275\320\276\320\274\320\265\321\200 \320\272\320\276\320\274\320\277\320\273\320\265\320\272\321\202\320\260", nullptr));
        tabWidget->setTabText(tabWidget->indexOf(tab), QApplication::translate("dlgD16XX", "\320\224-16-01", nullptr));
        btnRequest_IrDA->setText(QApplication::translate("dlgD16XX", "\320\267\320\260\320\277\321\200\320\276\321\201 \320\270\320\275\321\204\320\276\321\200\320\274\320\260\321\206\320\270\320\270", nullptr));
        label_7->setText(QApplication::translate("dlgD16XX", "\342\204\226 \321\201\320\265\321\200\320\270\320\271\320\275\321\213\320\271", nullptr));
        btnAddDeviceIrDA->setText(QApplication::translate("dlgD16XX", "\320\224\320\276\320\261\320\260\320\262\320\270\321\202\321\214 \321\201\320\265\321\200\320\270\320\271\320\275\321\213\320\271 \320\275\320\276\320\274\320\265\321\200 \320\262 \320\261\320\260\320\267\321\203", nullptr));
        btnGetBackIrDA->setText(QApplication::translate("dlgD16XX", "\320\222\320\276\320\267\320\262\321\200\320\260\321\202 \321\203\321\201\321\202\321\200\320\276\320\271\321\201\321\202\320\262\320\260", nullptr));
        btnSetUserIrDA->setText(QApplication::translate("dlgD16XX", "\320\235\320\260\320\267\320\275\320\260\321\207\320\270\321\202\321\214", nullptr));
        btnMeasure_IrDA->setText(QApplication::translate("dlgD16XX", "\320\224\320\276\320\267\320\260", nullptr));
        progressBar_2->setFormat(QApplication::translate("dlgD16XX", "%p%", nullptr));
        btnSaveIrDA->setText(QApplication::translate("dlgD16XX", "\320\241\320\276\321\205\321\200\320\260\320\275\320\270\321\202\321\214 \321\200\320\265\320\267\321\203\320\273\321\214\321\202\320\260\321\202", nullptr));
        btnReset_IrDA->setText(QApplication::translate("dlgD16XX", "  \320\241\320\261\321\200\320\276\321\201 \320\264\320\276\320\267\321\213  ", nullptr));
        lblDoseValue->setText(QApplication::translate("dlgD16XX", "634 \320\274\320\272\320\227\320\262", nullptr));
        tabWidget->setTabText(tabWidget->indexOf(tab_2), QApplication::translate("dlgD16XX", "\320\224-16-02", nullptr));
    } // retranslateUi

};

namespace Ui {
    class dlgD16XX: public Ui_dlgD16XX {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_DLGD16XX_H
