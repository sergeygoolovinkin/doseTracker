/********************************************************************************
** Form generated from reading UI file 'mainwindow.ui'
**
** Created by: Qt User Interface Compiler version 5.12.12
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_MAINWINDOW_H
#define UI_MAINWINDOW_H

#include <QtCore/QVariant>
#include <QtGui/QIcon>
#include <QtWidgets/QAction>
#include <QtWidgets/QApplication>
#include <QtWidgets/QButtonGroup>
#include <QtWidgets/QCheckBox>
#include <QtWidgets/QComboBox>
#include <QtWidgets/QDateEdit>
#include <QtWidgets/QDateTimeEdit>
#include <QtWidgets/QFormLayout>
#include <QtWidgets/QGridLayout>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QHeaderView>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QMainWindow>
#include <QtWidgets/QMenu>
#include <QtWidgets/QMenuBar>
#include <QtWidgets/QPlainTextEdit>
#include <QtWidgets/QProgressBar>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QRadioButton>
#include <QtWidgets/QScrollArea>
#include <QtWidgets/QSplitter>
#include <QtWidgets/QStatusBar>
#include <QtWidgets/QTabWidget>
#include <QtWidgets/QTableView>
#include <QtWidgets/QTextBrowser>
#include <QtWidgets/QTextEdit>
#include <QtWidgets/QToolBox>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>
#include "militarytreeview.h"
#include "treecombobox.h"
#include "userview.h"

QT_BEGIN_NAMESPACE

class Ui_MainWindow
{
public:
    QAction *actReport;
    QAction *actOff;
    QAction *actDeleteGroup;
    QAction *actNewSubGroup;
    QAction *actEditName;
    QAction *actNewGroup;
    QAction *actReadData;
    QAction *actCopyDB;
    QAction *actHelp;
    QAction *actAbout;
    QAction *actAddUsers;
    QAction *actAddDevices;
    QAction *actNewRote;
    QAction *actDeleteDB;
    QAction *actLoadDB;
    QWidget *centralwidget;
    QGridLayout *gridLayout_3;
    QToolBox *toolBox;
    QWidget *pgSettings;
    QWidget *layoutWidget;
    QFormLayout *formLayout;
    QLabel *complect_number;
    QLabel *label_9;
    QLineEdit *military_number;
    QLabel *label_17;
    QLineEdit *password;
    QPushButton *btnSaveAdmin;
    QLabel *label;
    QDateTimeEdit *lblLOCALtime;
    QDateTimeEdit *lblMSKtime;
    QLabel *label_13;
    QWidget *pgGroups;
    QGridLayout *gridLayout_4;
    MilitaryTreeView *treeGroup;
    QWidget *pgUser;
    QGridLayout *gridLayout_5;
    QTabWidget *tabWidget;
    QWidget *tabList;
    QVBoxLayout *verticalLayout;
    QHBoxLayout *horizontalLayout;
    QCheckBox *chkGroup;
    TreeComboBox *cmbGroupUser;
    QTabWidget *tabAlphabet;
    QWidget *tabAll;
    QWidget *tab1;
    QWidget *tab2;
    QWidget *tab4;
    QWidget *tab3;
    QWidget *tab5;
    QWidget *tab6;
    QWidget *tab7;
    QPushButton *btnHideDevices;
    QPushButton *btnShowDevices;
    QTableView *tblUser;
    QWidget *tabCard;
    QGridLayout *gridLayout_10;
    UserView *cardUser;
    QGridLayout *gridLayout_11;
    QScrollArea *scrollArea;
    QWidget *scrollAreaWidgetContents;
    QPushButton *btnAdd;
    QPushButton *btnDelete;
    QPushButton *btnSave;
    QPushButton *btnDevice;
    QLabel *label_5;
    QDateEdit *edtBirth;
    QLabel *label_7;
    QComboBox *cmbSex;
    QLabel *label_6;
    QPlainTextEdit *edtComment;
    QCheckBox *chkFligthcrew;
    QPushButton *pushButton;
    QProgressBar *prbRecPosition;
    QWidget *layoutWidget1;
    QGridLayout *gridLayout;
    QLabel *label_2;
    QLineEdit *edtSurname;
    QLabel *label_3;
    QLineEdit *edtFirstname;
    QLabel *label_4;
    QLineEdit *edtMiddlename;
    QWidget *layoutWidget2;
    QGridLayout *gridLayout_2;
    QLabel *label_10;
    QLineEdit *edtPost;
    QLabel *label_11;
    QComboBox *cmbRank;
    QLineEdit *edtMilitarynum;
    QLineEdit *edtPersonalnum;
    QLabel *label_12;
    TreeComboBox *cmbGroup;
    QLabel *label_8;
    QPushButton *btnMilitaryNum;
    QWidget *layoutWidget3;
    QVBoxLayout *verticalLayout_2;
    QRadioButton *rdbClassA;
    QRadioButton *rdbClassB;
    QSplitter *splitter;
    QPushButton *btnRecPrev;
    QPushButton *btnRecNext;
    QTextEdit *txtDose;
    QTextBrowser *textBrowser;
    QPushButton *btnReissueDevice;
    QLabel *lblDeviceinfo;
    QWidget *pgDevices;
    QGridLayout *gridLayout_6;
    QSplitter *splitter_2;
    QTableView *tblDevices;
    QTableView *tblEvents;
    QWidget *pgDeviceHistory;
    QTableView *tblDeviceHistory;
    QPushButton *btnRefreshHistory;
    QWidget *pgEvents;
    QGridLayout *gridLayout_9;
    QGridLayout *gridLayout_8;
    QCheckBox *chkGroupDose;
    TreeComboBox *cmbGroupDose;
    QGridLayout *gridLayout_7;
    QCheckBox *chkPeriodDose;
    QDateTimeEdit *edtPeriodFrom;
    QLabel *label_16;
    QDateTimeEdit *edtPeriodTo;
    QPushButton *btnCalc;
    QPushButton *btnReport;
    QTableView *tblDose;
    QWidget *pgReport;
    QPushButton *btnReport_day;
    QPushButton *btnReport_protocol;
    QTableView *tblDose_report;
    QMenuBar *menubar;
    QMenu *menu;
    QMenu *menu_2;
    QMenu *menu_3;
    QStatusBar *statusbar;
    QButtonGroup *btnRadioGroup;

    void setupUi(QMainWindow *MainWindow)
    {
        if (MainWindow->objectName().isEmpty())
            MainWindow->setObjectName(QString::fromUtf8("MainWindow"));
        MainWindow->resize(867, 526);
        MainWindow->setMaximumSize(QSize(2000, 1000));
        QFont font;
        font.setFamily(QString::fromUtf8("DejaVu Sans Mono"));
        font.setPointSize(8);
        MainWindow->setFont(font);
        QIcon icon;
        icon.addFile(QString::fromUtf8(":/icon/resources/appico/windows.ico"), QSize(), QIcon::Normal, QIcon::Off);
        MainWindow->setWindowIcon(icon);
        actReport = new QAction(MainWindow);
        actReport->setObjectName(QString::fromUtf8("actReport"));
        actOff = new QAction(MainWindow);
        actOff->setObjectName(QString::fromUtf8("actOff"));
        actDeleteGroup = new QAction(MainWindow);
        actDeleteGroup->setObjectName(QString::fromUtf8("actDeleteGroup"));
        actNewSubGroup = new QAction(MainWindow);
        actNewSubGroup->setObjectName(QString::fromUtf8("actNewSubGroup"));
        actEditName = new QAction(MainWindow);
        actEditName->setObjectName(QString::fromUtf8("actEditName"));
        actNewGroup = new QAction(MainWindow);
        actNewGroup->setObjectName(QString::fromUtf8("actNewGroup"));
        actReadData = new QAction(MainWindow);
        actReadData->setObjectName(QString::fromUtf8("actReadData"));
        actCopyDB = new QAction(MainWindow);
        actCopyDB->setObjectName(QString::fromUtf8("actCopyDB"));
        actHelp = new QAction(MainWindow);
        actHelp->setObjectName(QString::fromUtf8("actHelp"));
        actAbout = new QAction(MainWindow);
        actAbout->setObjectName(QString::fromUtf8("actAbout"));
        actAddUsers = new QAction(MainWindow);
        actAddUsers->setObjectName(QString::fromUtf8("actAddUsers"));
        QIcon icon1;
        icon1.addFile(QString::fromUtf8(":/icon/resources/icons/group_edit.png"), QSize(), QIcon::Active, QIcon::On);
        actAddUsers->setIcon(icon1);
        actAddDevices = new QAction(MainWindow);
        actAddDevices->setObjectName(QString::fromUtf8("actAddDevices"));
        actNewRote = new QAction(MainWindow);
        actNewRote->setObjectName(QString::fromUtf8("actNewRote"));
        actNewRote->setMenuRole(QAction::TextHeuristicRole);
        actDeleteDB = new QAction(MainWindow);
        actDeleteDB->setObjectName(QString::fromUtf8("actDeleteDB"));
        actDeleteDB->setAutoRepeat(true);
        actLoadDB = new QAction(MainWindow);
        actLoadDB->setObjectName(QString::fromUtf8("actLoadDB"));
        centralwidget = new QWidget(MainWindow);
        centralwidget->setObjectName(QString::fromUtf8("centralwidget"));
        gridLayout_3 = new QGridLayout(centralwidget);
        gridLayout_3->setObjectName(QString::fromUtf8("gridLayout_3"));
        toolBox = new QToolBox(centralwidget);
        toolBox->setObjectName(QString::fromUtf8("toolBox"));
        QSizePolicy sizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
        sizePolicy.setHorizontalStretch(0);
        sizePolicy.setVerticalStretch(0);
        sizePolicy.setHeightForWidth(toolBox->sizePolicy().hasHeightForWidth());
        toolBox->setSizePolicy(sizePolicy);
        toolBox->setSizeIncrement(QSize(1, 1));
        toolBox->setFont(font);
        pgSettings = new QWidget();
        pgSettings->setObjectName(QString::fromUtf8("pgSettings"));
        pgSettings->setGeometry(QRect(0, 0, 849, 275));
        layoutWidget = new QWidget(pgSettings);
        layoutWidget->setObjectName(QString::fromUtf8("layoutWidget"));
        layoutWidget->setGeometry(QRect(20, 20, 261, 85));
        formLayout = new QFormLayout(layoutWidget);
        formLayout->setObjectName(QString::fromUtf8("formLayout"));
        formLayout->setContentsMargins(0, 0, 0, 0);
        complect_number = new QLabel(layoutWidget);
        complect_number->setObjectName(QString::fromUtf8("complect_number"));
        QFont font1;
        font1.setFamily(QString::fromUtf8("DejaVu Sans Mono"));
        font1.setPointSize(11);
        complect_number->setFont(font1);

        formLayout->setWidget(0, QFormLayout::SpanningRole, complect_number);

        label_9 = new QLabel(layoutWidget);
        label_9->setObjectName(QString::fromUtf8("label_9"));
        label_9->setFont(font1);

        formLayout->setWidget(1, QFormLayout::LabelRole, label_9);

        military_number = new QLineEdit(layoutWidget);
        military_number->setObjectName(QString::fromUtf8("military_number"));
        military_number->setFont(font1);

        formLayout->setWidget(1, QFormLayout::FieldRole, military_number);

        label_17 = new QLabel(layoutWidget);
        label_17->setObjectName(QString::fromUtf8("label_17"));
        label_17->setFont(font1);

        formLayout->setWidget(2, QFormLayout::LabelRole, label_17);

        password = new QLineEdit(layoutWidget);
        password->setObjectName(QString::fromUtf8("password"));
        password->setFont(font1);

        formLayout->setWidget(2, QFormLayout::FieldRole, password);

        btnSaveAdmin = new QPushButton(pgSettings);
        btnSaveAdmin->setObjectName(QString::fromUtf8("btnSaveAdmin"));
        btnSaveAdmin->setGeometry(QRect(100, 122, 91, 31));
        QFont font2;
        font2.setFamily(QString::fromUtf8("DejaVu Sans Mono"));
        font2.setPointSize(10);
        btnSaveAdmin->setFont(font2);
        label = new QLabel(pgSettings);
        label->setObjectName(QString::fromUtf8("label"));
        label->setGeometry(QRect(20, 320, 50, 30));
        QFont font3;
        font3.setFamily(QString::fromUtf8("DejaVu Sans Mono"));
        font3.setPointSize(16);
        font3.setBold(false);
        font3.setWeight(50);
        label->setFont(font3);
        lblLOCALtime = new QDateTimeEdit(pgSettings);
        lblLOCALtime->setObjectName(QString::fromUtf8("lblLOCALtime"));
        lblLOCALtime->setEnabled(true);
        lblLOCALtime->setGeometry(QRect(530, 320, 271, 30));
        lblLOCALtime->setFont(font3);
        lblLOCALtime->setCursor(QCursor(Qt::BlankCursor));
        lblLOCALtime->setFrame(true);
        lblLOCALtime->setAlignment(Qt::AlignCenter);
        lblLOCALtime->setReadOnly(true);
        lblLOCALtime->setButtonSymbols(QAbstractSpinBox::NoButtons);
        lblMSKtime = new QDateTimeEdit(pgSettings);
        lblMSKtime->setObjectName(QString::fromUtf8("lblMSKtime"));
        lblMSKtime->setEnabled(true);
        lblMSKtime->setGeometry(QRect(90, 320, 261, 30));
        lblMSKtime->setFont(font3);
        lblMSKtime->setCursor(QCursor(Qt::BlankCursor));
        lblMSKtime->setFrame(true);
        lblMSKtime->setAlignment(Qt::AlignCenter);
        lblMSKtime->setReadOnly(true);
        lblMSKtime->setButtonSymbols(QAbstractSpinBox::NoButtons);
        lblMSKtime->setTimeSpec(Qt::UTC);
        label_13 = new QLabel(pgSettings);
        label_13->setObjectName(QString::fromUtf8("label_13"));
        label_13->setGeometry(QRect(430, 320, 95, 30));
        label_13->setFont(font3);
        toolBox->addItem(pgSettings, QString::fromUtf8("\320\235\320\260\321\201\321\202\321\200\320\276\320\271\320\272\320\270"));
        layoutWidget->raise();
        btnSaveAdmin->raise();
        label->raise();
        lblMSKtime->raise();
        label_13->raise();
        lblLOCALtime->raise();
        pgGroups = new QWidget();
        pgGroups->setObjectName(QString::fromUtf8("pgGroups"));
        pgGroups->setGeometry(QRect(0, 0, 849, 275));
        gridLayout_4 = new QGridLayout(pgGroups);
        gridLayout_4->setObjectName(QString::fromUtf8("gridLayout_4"));
        treeGroup = new MilitaryTreeView(pgGroups);
        treeGroup->setObjectName(QString::fromUtf8("treeGroup"));
        treeGroup->setFont(font1);
        treeGroup->setEditTriggers(QAbstractItemView::EditKeyPressed);
        treeGroup->setSortingEnabled(false);

        gridLayout_4->addWidget(treeGroup, 0, 0, 1, 1);

        toolBox->addItem(pgGroups, QString::fromUtf8("\320\237\320\276\320\264\321\200\320\260\320\267\320\264\320\265\320\273\320\265\320\275\320\270\321\217"));
        pgUser = new QWidget();
        pgUser->setObjectName(QString::fromUtf8("pgUser"));
        pgUser->setGeometry(QRect(0, -77, 835, 381));
        gridLayout_5 = new QGridLayout(pgUser);
        gridLayout_5->setObjectName(QString::fromUtf8("gridLayout_5"));
        tabWidget = new QTabWidget(pgUser);
        tabWidget->setObjectName(QString::fromUtf8("tabWidget"));
        QFont font4;
        font4.setFamily(QString::fromUtf8("DejaVu Sans Mono"));
        font4.setPointSize(8);
        font4.setBold(false);
        font4.setWeight(50);
        tabWidget->setFont(font4);
        tabWidget->setTabPosition(QTabWidget::West);
        tabWidget->setTabShape(QTabWidget::Rounded);
        tabWidget->setUsesScrollButtons(false);
        tabList = new QWidget();
        tabList->setObjectName(QString::fromUtf8("tabList"));
        verticalLayout = new QVBoxLayout(tabList);
        verticalLayout->setObjectName(QString::fromUtf8("verticalLayout"));
        horizontalLayout = new QHBoxLayout();
        horizontalLayout->setObjectName(QString::fromUtf8("horizontalLayout"));
        horizontalLayout->setSizeConstraint(QLayout::SetMaximumSize);
        chkGroup = new QCheckBox(tabList);
        chkGroup->setObjectName(QString::fromUtf8("chkGroup"));

        horizontalLayout->addWidget(chkGroup);

        cmbGroupUser = new TreeComboBox(tabList);
        cmbGroupUser->setObjectName(QString::fromUtf8("cmbGroupUser"));
        cmbGroupUser->setMinimumSize(QSize(250, 0));

        horizontalLayout->addWidget(cmbGroupUser);

        tabAlphabet = new QTabWidget(tabList);
        tabAlphabet->setObjectName(QString::fromUtf8("tabAlphabet"));
        tabAlphabet->setMaximumSize(QSize(16777215, 32));
        tabAll = new QWidget();
        tabAll->setObjectName(QString::fromUtf8("tabAll"));
        tabAlphabet->addTab(tabAll, QString());
        tab1 = new QWidget();
        tab1->setObjectName(QString::fromUtf8("tab1"));
        tabAlphabet->addTab(tab1, QString());
        tab2 = new QWidget();
        tab2->setObjectName(QString::fromUtf8("tab2"));
        tabAlphabet->addTab(tab2, QString());
        tab4 = new QWidget();
        tab4->setObjectName(QString::fromUtf8("tab4"));
        tabAlphabet->addTab(tab4, QString());
        tab3 = new QWidget();
        tab3->setObjectName(QString::fromUtf8("tab3"));
        tabAlphabet->addTab(tab3, QString());
        tab5 = new QWidget();
        tab5->setObjectName(QString::fromUtf8("tab5"));
        tabAlphabet->addTab(tab5, QString());
        tab6 = new QWidget();
        tab6->setObjectName(QString::fromUtf8("tab6"));
        tabAlphabet->addTab(tab6, QString());
        tab7 = new QWidget();
        tab7->setObjectName(QString::fromUtf8("tab7"));
        tabAlphabet->addTab(tab7, QString());

        horizontalLayout->addWidget(tabAlphabet);


        verticalLayout->addLayout(horizontalLayout);

        btnHideDevices = new QPushButton(tabList);
        btnHideDevices->setObjectName(QString::fromUtf8("btnHideDevices"));
        btnHideDevices->setEnabled(false);
        btnHideDevices->setMaximumSize(QSize(100, 16777215));

        verticalLayout->addWidget(btnHideDevices);

        btnShowDevices = new QPushButton(tabList);
        btnShowDevices->setObjectName(QString::fromUtf8("btnShowDevices"));
        btnShowDevices->setMaximumSize(QSize(100, 16777215));

        verticalLayout->addWidget(btnShowDevices);

        tblUser = new QTableView(tabList);
        tblUser->setObjectName(QString::fromUtf8("tblUser"));
        tblUser->setMinimumSize(QSize(0, 245));
        tblUser->setMaximumSize(QSize(16777215, 16777215));
        tblUser->setFont(font4);
        tblUser->setEditTriggers(QAbstractItemView::NoEditTriggers);
        tblUser->setSelectionMode(QAbstractItemView::SingleSelection);
        tblUser->setSelectionBehavior(QAbstractItemView::SelectRows);
        tblUser->setSortingEnabled(true);
        tblUser->horizontalHeader()->setStretchLastSection(true);

        verticalLayout->addWidget(tblUser);

        tabWidget->addTab(tabList, QString());
        tabCard = new QWidget();
        tabCard->setObjectName(QString::fromUtf8("tabCard"));
        gridLayout_10 = new QGridLayout(tabCard);
        gridLayout_10->setObjectName(QString::fromUtf8("gridLayout_10"));
        cardUser = new UserView(tabCard);
        cardUser->setObjectName(QString::fromUtf8("cardUser"));
        gridLayout_11 = new QGridLayout(cardUser);
        gridLayout_11->setObjectName(QString::fromUtf8("gridLayout_11"));
        scrollArea = new QScrollArea(cardUser);
        scrollArea->setObjectName(QString::fromUtf8("scrollArea"));
        QFont font5;
        font5.setFamily(QString::fromUtf8("DejaVu Sans Mono"));
        font5.setPointSize(11);
        font5.setBold(false);
        font5.setWeight(50);
        scrollArea->setFont(font5);
        scrollArea->setWidgetResizable(true);
        scrollAreaWidgetContents = new QWidget();
        scrollAreaWidgetContents->setObjectName(QString::fromUtf8("scrollAreaWidgetContents"));
        scrollAreaWidgetContents->setGeometry(QRect(0, 0, 752, 321));
        btnAdd = new QPushButton(scrollAreaWidgetContents);
        btnAdd->setObjectName(QString::fromUtf8("btnAdd"));
        btnAdd->setGeometry(QRect(620, 210, 121, 21));
        btnDelete = new QPushButton(scrollAreaWidgetContents);
        btnDelete->setObjectName(QString::fromUtf8("btnDelete"));
        btnDelete->setGeometry(QRect(620, 230, 121, 21));
        btnSave = new QPushButton(scrollAreaWidgetContents);
        btnSave->setObjectName(QString::fromUtf8("btnSave"));
        btnSave->setGeometry(QRect(620, 190, 121, 21));
        btnSave->setFont(font5);
        btnSave->setStyleSheet(QString::fromUtf8("color: red"));
        btnDevice = new QPushButton(scrollAreaWidgetContents);
        btnDevice->setObjectName(QString::fromUtf8("btnDevice"));
        btnDevice->setGeometry(QRect(10, 250, 171, 31));
        label_5 = new QLabel(scrollAreaWidgetContents);
        label_5->setObjectName(QString::fromUtf8("label_5"));
        label_5->setGeometry(QRect(9, 118, 121, 16));
        edtBirth = new QDateEdit(scrollAreaWidgetContents);
        edtBirth->setObjectName(QString::fromUtf8("edtBirth"));
        edtBirth->setGeometry(QRect(140, 106, 131, 31));
        label_7 = new QLabel(scrollAreaWidgetContents);
        label_7->setObjectName(QString::fromUtf8("label_7"));
        label_7->setGeometry(QRect(9, 145, 31, 16));
        cmbSex = new QComboBox(scrollAreaWidgetContents);
        cmbSex->addItem(QString());
        cmbSex->addItem(QString());
        cmbSex->setObjectName(QString::fromUtf8("cmbSex"));
        cmbSex->setGeometry(QRect(140, 138, 131, 31));
        label_6 = new QLabel(scrollAreaWidgetContents);
        label_6->setObjectName(QString::fromUtf8("label_6"));
        label_6->setGeometry(QRect(9, 168, 151, 16));
        edtComment = new QPlainTextEdit(scrollAreaWidgetContents);
        edtComment->setObjectName(QString::fromUtf8("edtComment"));
        edtComment->setGeometry(QRect(148, 170, 453, 41));
        chkFligthcrew = new QCheckBox(scrollAreaWidgetContents);
        chkFligthcrew->setObjectName(QString::fromUtf8("chkFligthcrew"));
        chkFligthcrew->setGeometry(QRect(620, 70, 131, 41));
        pushButton = new QPushButton(scrollAreaWidgetContents);
        pushButton->setObjectName(QString::fromUtf8("pushButton"));
        pushButton->setGeometry(QRect(10, 220, 171, 31));
        prbRecPosition = new QProgressBar(scrollAreaWidgetContents);
        prbRecPosition->setObjectName(QString::fromUtf8("prbRecPosition"));
        prbRecPosition->setGeometry(QRect(620, 166, 121, 16));
        prbRecPosition->setValue(0);
        prbRecPosition->setTextVisible(false);
        prbRecPosition->setInvertedAppearance(false);
        prbRecPosition->setTextDirection(QProgressBar::TopToBottom);
        layoutWidget1 = new QWidget(scrollAreaWidgetContents);
        layoutWidget1->setObjectName(QString::fromUtf8("layoutWidget1"));
        layoutWidget1->setGeometry(QRect(10, 10, 264, 92));
        gridLayout = new QGridLayout(layoutWidget1);
        gridLayout->setObjectName(QString::fromUtf8("gridLayout"));
        gridLayout->setContentsMargins(0, 0, 0, 0);
        label_2 = new QLabel(layoutWidget1);
        label_2->setObjectName(QString::fromUtf8("label_2"));

        gridLayout->addWidget(label_2, 0, 0, 1, 1);

        edtSurname = new QLineEdit(layoutWidget1);
        edtSurname->setObjectName(QString::fromUtf8("edtSurname"));

        gridLayout->addWidget(edtSurname, 0, 1, 1, 1);

        label_3 = new QLabel(layoutWidget1);
        label_3->setObjectName(QString::fromUtf8("label_3"));

        gridLayout->addWidget(label_3, 1, 0, 1, 1);

        edtFirstname = new QLineEdit(layoutWidget1);
        edtFirstname->setObjectName(QString::fromUtf8("edtFirstname"));

        gridLayout->addWidget(edtFirstname, 1, 1, 1, 1);

        label_4 = new QLabel(layoutWidget1);
        label_4->setObjectName(QString::fromUtf8("label_4"));

        gridLayout->addWidget(label_4, 2, 0, 1, 1);

        edtMiddlename = new QLineEdit(layoutWidget1);
        edtMiddlename->setObjectName(QString::fromUtf8("edtMiddlename"));

        gridLayout->addWidget(edtMiddlename, 2, 1, 1, 1);

        layoutWidget2 = new QWidget(scrollAreaWidgetContents);
        layoutWidget2->setObjectName(QString::fromUtf8("layoutWidget2"));
        layoutWidget2->setGeometry(QRect(280, 10, 321, 159));
        gridLayout_2 = new QGridLayout(layoutWidget2);
        gridLayout_2->setObjectName(QString::fromUtf8("gridLayout_2"));
        gridLayout_2->setContentsMargins(0, 0, 0, 0);
        label_10 = new QLabel(layoutWidget2);
        label_10->setObjectName(QString::fromUtf8("label_10"));

        gridLayout_2->addWidget(label_10, 0, 0, 1, 1);

        edtPost = new QLineEdit(layoutWidget2);
        edtPost->setObjectName(QString::fromUtf8("edtPost"));

        gridLayout_2->addWidget(edtPost, 0, 1, 1, 1);

        label_11 = new QLabel(layoutWidget2);
        label_11->setObjectName(QString::fromUtf8("label_11"));

        gridLayout_2->addWidget(label_11, 1, 0, 1, 1);

        cmbRank = new QComboBox(layoutWidget2);
        cmbRank->addItem(QString());
        cmbRank->setObjectName(QString::fromUtf8("cmbRank"));
        cmbRank->setModelColumn(0);

        gridLayout_2->addWidget(cmbRank, 1, 1, 1, 1);

        edtMilitarynum = new QLineEdit(layoutWidget2);
        edtMilitarynum->setObjectName(QString::fromUtf8("edtMilitarynum"));

        gridLayout_2->addWidget(edtMilitarynum, 3, 1, 1, 1);

        edtPersonalnum = new QLineEdit(layoutWidget2);
        edtPersonalnum->setObjectName(QString::fromUtf8("edtPersonalnum"));

        gridLayout_2->addWidget(edtPersonalnum, 2, 1, 1, 1);

        label_12 = new QLabel(layoutWidget2);
        label_12->setObjectName(QString::fromUtf8("label_12"));

        gridLayout_2->addWidget(label_12, 4, 0, 1, 1);

        cmbGroup = new TreeComboBox(layoutWidget2);
        cmbGroup->addItem(QString());
        cmbGroup->setObjectName(QString::fromUtf8("cmbGroup"));

        gridLayout_2->addWidget(cmbGroup, 4, 1, 1, 1);

        label_8 = new QLabel(layoutWidget2);
        label_8->setObjectName(QString::fromUtf8("label_8"));

        gridLayout_2->addWidget(label_8, 2, 0, 1, 1);

        btnMilitaryNum = new QPushButton(layoutWidget2);
        btnMilitaryNum->setObjectName(QString::fromUtf8("btnMilitaryNum"));

        gridLayout_2->addWidget(btnMilitaryNum, 3, 0, 1, 1);

        layoutWidget3 = new QWidget(scrollAreaWidgetContents);
        layoutWidget3->setObjectName(QString::fromUtf8("layoutWidget3"));
        layoutWidget3->setGeometry(QRect(620, 10, 124, 58));
        verticalLayout_2 = new QVBoxLayout(layoutWidget3);
        verticalLayout_2->setObjectName(QString::fromUtf8("verticalLayout_2"));
        verticalLayout_2->setContentsMargins(0, 0, 0, 0);
        rdbClassA = new QRadioButton(layoutWidget3);
        btnRadioGroup = new QButtonGroup(MainWindow);
        btnRadioGroup->setObjectName(QString::fromUtf8("btnRadioGroup"));
        btnRadioGroup->addButton(rdbClassA);
        rdbClassA->setObjectName(QString::fromUtf8("rdbClassA"));
        rdbClassA->setChecked(true);
        rdbClassA->setAutoExclusive(false);

        verticalLayout_2->addWidget(rdbClassA);

        rdbClassB = new QRadioButton(layoutWidget3);
        btnRadioGroup->addButton(rdbClassB);
        rdbClassB->setObjectName(QString::fromUtf8("rdbClassB"));
        rdbClassB->setAutoExclusive(false);

        verticalLayout_2->addWidget(rdbClassB);

        splitter = new QSplitter(scrollAreaWidgetContents);
        splitter->setObjectName(QString::fromUtf8("splitter"));
        splitter->setGeometry(QRect(620, 125, 121, 26));
        splitter->setOrientation(Qt::Horizontal);
        btnRecPrev = new QPushButton(splitter);
        btnRecPrev->setObjectName(QString::fromUtf8("btnRecPrev"));
        splitter->addWidget(btnRecPrev);
        btnRecNext = new QPushButton(splitter);
        btnRecNext->setObjectName(QString::fromUtf8("btnRecNext"));
        splitter->addWidget(btnRecNext);
        txtDose = new QTextEdit(scrollAreaWidgetContents);
        txtDose->setObjectName(QString::fromUtf8("txtDose"));
        txtDose->setGeometry(QRect(190, 220, 411, 31));
        txtDose->setReadOnly(true);
        textBrowser = new QTextBrowser(scrollAreaWidgetContents);
        textBrowser->setObjectName(QString::fromUtf8("textBrowser"));
        textBrowser->setGeometry(QRect(190, 250, 411, 31));
        btnReissueDevice = new QPushButton(scrollAreaWidgetContents);
        btnReissueDevice->setObjectName(QString::fromUtf8("btnReissueDevice"));
        btnReissueDevice->setGeometry(QRect(620, 250, 121, 22));
        btnReissueDevice->setFont(font4);
        lblDeviceinfo = new QLabel(scrollAreaWidgetContents);
        lblDeviceinfo->setObjectName(QString::fromUtf8("lblDeviceinfo"));
        lblDeviceinfo->setGeometry(QRect(20, 200, 121, 20));
        scrollArea->setWidget(scrollAreaWidgetContents);
        layoutWidget->raise();
        layoutWidget->raise();
        layoutWidget->raise();
        splitter->raise();
        chkFligthcrew->raise();
        btnDevice->raise();
        btnAdd->raise();
        edtBirth->raise();
        label_5->raise();
        label_7->raise();
        cmbSex->raise();
        label_6->raise();
        edtComment->raise();
        pushButton->raise();
        btnSave->raise();
        btnDelete->raise();
        prbRecPosition->raise();
        txtDose->raise();
        textBrowser->raise();
        btnReissueDevice->raise();
        lblDeviceinfo->raise();

        gridLayout_11->addWidget(scrollArea, 0, 0, 1, 1);


        gridLayout_10->addWidget(cardUser, 0, 0, 1, 1);

        tabWidget->addTab(tabCard, QString());

        gridLayout_5->addWidget(tabWidget, 0, 0, 1, 1);

        toolBox->addItem(pgUser, QString::fromUtf8("\320\222\320\276\320\265\320\275\320\275\320\276\321\201\320\273\321\203\320\266\320\260\321\211\320\270\320\265"));
        pgDevices = new QWidget();
        pgDevices->setObjectName(QString::fromUtf8("pgDevices"));
        pgDevices->setGeometry(QRect(0, 0, 849, 275));
        gridLayout_6 = new QGridLayout(pgDevices);
        gridLayout_6->setObjectName(QString::fromUtf8("gridLayout_6"));
        splitter_2 = new QSplitter(pgDevices);
        splitter_2->setObjectName(QString::fromUtf8("splitter_2"));
        splitter_2->setOrientation(Qt::Horizontal);
        splitter_2->setHandleWidth(15);
        tblDevices = new QTableView(splitter_2);
        tblDevices->setObjectName(QString::fromUtf8("tblDevices"));
        QFont font6;
        font6.setFamily(QString::fromUtf8("DejaVu Sans Mono"));
        font6.setPointSize(9);
        tblDevices->setFont(font6);
        tblDevices->setEditTriggers(QAbstractItemView::NoEditTriggers);
        tblDevices->setSelectionMode(QAbstractItemView::SingleSelection);
        tblDevices->setSelectionBehavior(QAbstractItemView::SelectRows);
        splitter_2->addWidget(tblDevices);
        tblDevices->horizontalHeader()->setStretchLastSection(true);
        tblEvents = new QTableView(splitter_2);
        tblEvents->setObjectName(QString::fromUtf8("tblEvents"));
        tblEvents->setFont(font6);
        tblEvents->setEditTriggers(QAbstractItemView::NoEditTriggers);
        tblEvents->setSelectionMode(QAbstractItemView::SingleSelection);
        tblEvents->setSelectionBehavior(QAbstractItemView::SelectRows);
        splitter_2->addWidget(tblEvents);
        tblEvents->horizontalHeader()->setStretchLastSection(true);

        gridLayout_6->addWidget(splitter_2, 0, 0, 1, 1);

        toolBox->addItem(pgDevices, QString::fromUtf8("\320\237\321\200\320\270\320\261\320\276\321\200\321\213"));
        pgDeviceHistory = new QWidget();
        pgDeviceHistory->setObjectName(QString::fromUtf8("pgDeviceHistory"));
        tblDeviceHistory = new QTableView(pgDeviceHistory);
        tblDeviceHistory->setObjectName(QString::fromUtf8("tblDeviceHistory"));
        tblDeviceHistory->setGeometry(QRect(10, 30, 721, 241));
        btnRefreshHistory = new QPushButton(pgDeviceHistory);
        btnRefreshHistory->setObjectName(QString::fromUtf8("btnRefreshHistory"));
        btnRefreshHistory->setGeometry(QRect(10, 0, 80, 22));
        toolBox->addItem(pgDeviceHistory, QString::fromUtf8("\320\230\321\201\321\202\320\276\321\200\320\270\321\217 \320\277\321\200\320\270\320\261\320\276\321\200\320\276\320\262"));
        pgEvents = new QWidget();
        pgEvents->setObjectName(QString::fromUtf8("pgEvents"));
        pgEvents->setGeometry(QRect(0, 0, 849, 275));
        gridLayout_9 = new QGridLayout(pgEvents);
        gridLayout_9->setObjectName(QString::fromUtf8("gridLayout_9"));
        gridLayout_8 = new QGridLayout();
        gridLayout_8->setObjectName(QString::fromUtf8("gridLayout_8"));
        chkGroupDose = new QCheckBox(pgEvents);
        chkGroupDose->setObjectName(QString::fromUtf8("chkGroupDose"));

        gridLayout_8->addWidget(chkGroupDose, 0, 0, 1, 1);

        cmbGroupDose = new TreeComboBox(pgEvents);
        cmbGroupDose->addItem(QString());
        cmbGroupDose->setObjectName(QString::fromUtf8("cmbGroupDose"));
        cmbGroupDose->setEnabled(false);

        gridLayout_8->addWidget(cmbGroupDose, 0, 1, 1, 1);


        gridLayout_9->addLayout(gridLayout_8, 0, 0, 1, 2);

        gridLayout_7 = new QGridLayout();
        gridLayout_7->setObjectName(QString::fromUtf8("gridLayout_7"));
        chkPeriodDose = new QCheckBox(pgEvents);
        chkPeriodDose->setObjectName(QString::fromUtf8("chkPeriodDose"));

        gridLayout_7->addWidget(chkPeriodDose, 0, 0, 1, 1);

        edtPeriodFrom = new QDateTimeEdit(pgEvents);
        edtPeriodFrom->setObjectName(QString::fromUtf8("edtPeriodFrom"));
        edtPeriodFrom->setEnabled(false);
        edtPeriodFrom->setFont(font1);
        edtPeriodFrom->setCalendarPopup(true);

        gridLayout_7->addWidget(edtPeriodFrom, 0, 1, 1, 1);

        label_16 = new QLabel(pgEvents);
        label_16->setObjectName(QString::fromUtf8("label_16"));

        gridLayout_7->addWidget(label_16, 1, 0, 1, 1);

        edtPeriodTo = new QDateTimeEdit(pgEvents);
        edtPeriodTo->setObjectName(QString::fromUtf8("edtPeriodTo"));
        edtPeriodTo->setEnabled(false);
        edtPeriodTo->setFont(font1);
        edtPeriodTo->setCalendarPopup(true);

        gridLayout_7->addWidget(edtPeriodTo, 1, 1, 1, 1);


        gridLayout_9->addLayout(gridLayout_7, 0, 2, 2, 1);

        btnCalc = new QPushButton(pgEvents);
        btnCalc->setObjectName(QString::fromUtf8("btnCalc"));
        QFont font7;
        font7.setFamily(QString::fromUtf8("DejaVu Sans Mono"));
        font7.setPointSize(8);
        font7.setBold(true);
        font7.setWeight(75);
        btnCalc->setFont(font7);

        gridLayout_9->addWidget(btnCalc, 1, 0, 1, 1);

        btnReport = new QPushButton(pgEvents);
        btnReport->setObjectName(QString::fromUtf8("btnReport"));

        gridLayout_9->addWidget(btnReport, 1, 1, 1, 1);

        tblDose = new QTableView(pgEvents);
        tblDose->setObjectName(QString::fromUtf8("tblDose"));
        tblDose->setEditTriggers(QAbstractItemView::NoEditTriggers);
        tblDose->setSelectionMode(QAbstractItemView::SingleSelection);
        tblDose->setSelectionBehavior(QAbstractItemView::SelectRows);
        tblDose->horizontalHeader()->setStretchLastSection(true);

        gridLayout_9->addWidget(tblDose, 2, 0, 1, 3);

        toolBox->addItem(pgEvents, QString::fromUtf8("\320\224\320\276\320\267\320\260"));
        pgReport = new QWidget();
        pgReport->setObjectName(QString::fromUtf8("pgReport"));
        pgReport->setGeometry(QRect(0, 0, 849, 275));
        btnReport_day = new QPushButton(pgReport);
        btnReport_day->setObjectName(QString::fromUtf8("btnReport_day"));
        btnReport_day->setGeometry(QRect(10, 10, 273, 21));
        btnReport_protocol = new QPushButton(pgReport);
        btnReport_protocol->setObjectName(QString::fromUtf8("btnReport_protocol"));
        btnReport_protocol->setGeometry(QRect(300, 10, 273, 21));
        tblDose_report = new QTableView(pgReport);
        tblDose_report->setObjectName(QString::fromUtf8("tblDose_report"));
        tblDose_report->setGeometry(QRect(10, 50, 831, 224));
        tblDose_report->setEditTriggers(QAbstractItemView::NoEditTriggers);
        tblDose_report->setSelectionMode(QAbstractItemView::SingleSelection);
        tblDose_report->setSelectionBehavior(QAbstractItemView::SelectRows);
        tblDose_report->horizontalHeader()->setStretchLastSection(true);
        toolBox->addItem(pgReport, QString::fromUtf8("\320\224\320\276\320\275\320\265\321\201\320\265\320\275\320\270\320\265"));

        gridLayout_3->addWidget(toolBox, 0, 0, 1, 1);

        MainWindow->setCentralWidget(centralwidget);
        menubar = new QMenuBar(MainWindow);
        menubar->setObjectName(QString::fromUtf8("menubar"));
        menubar->setGeometry(QRect(0, 0, 867, 19));
        menu = new QMenu(menubar);
        menu->setObjectName(QString::fromUtf8("menu"));
        menu_2 = new QMenu(menubar);
        menu_2->setObjectName(QString::fromUtf8("menu_2"));
        menu_3 = new QMenu(menubar);
        menu_3->setObjectName(QString::fromUtf8("menu_3"));
        MainWindow->setMenuBar(menubar);
        statusbar = new QStatusBar(MainWindow);
        statusbar->setObjectName(QString::fromUtf8("statusbar"));
        statusbar->setFont(font);
        statusbar->setSizeGripEnabled(false);
        MainWindow->setStatusBar(statusbar);
#ifndef QT_NO_SHORTCUT
#endif // QT_NO_SHORTCUT

        menubar->addAction(menu->menuAction());
        menubar->addAction(menu_2->menuAction());
        menubar->addAction(menu_3->menuAction());
        menu->addAction(actReadData);
        menu->addSeparator();
        menu->addAction(actCopyDB);
        menu->addSeparator();
        menu->addAction(actLoadDB);
        menu->addSeparator();
        menu->addAction(actDeleteDB);
        menu->addSeparator();
        menu->addAction(actOff);
        menu->addSeparator();
        menu->addSeparator();
        menu_2->addSeparator();
        menu_2->addAction(actHelp);
        menu_2->addSeparator();
        menu_2->addAction(actAbout);
        menu_3->addSeparator();
        menu_3->addAction(actAddUsers);
        menu_3->addSeparator();
        menu_3->addAction(actAddDevices);

        retranslateUi(MainWindow);

        toolBox->setCurrentIndex(2);
        toolBox->layout()->setSpacing(6);
        tabWidget->setCurrentIndex(1);
        tabAlphabet->setCurrentIndex(0);


        QMetaObject::connectSlotsByName(MainWindow);
    } // setupUi

    void retranslateUi(QMainWindow *MainWindow)
    {
        MainWindow->setWindowTitle(QApplication::translate("MainWindow", "\320\243\321\207\320\265\321\202 \320\275\320\260\320\272\320\276\320\277\320\273\320\265\320\275\320\275\320\276\320\271 \320\264\320\276\320\267\321\213", nullptr));
        actReport->setText(QApplication::translate("MainWindow", "\320\236\321\202\321\207\320\265\321\202", nullptr));
        actOff->setText(QApplication::translate("MainWindow", "\320\222\321\213\320\272\320\273\321\216\321\207\320\265\320\275\320\270\320\265", nullptr));
        actDeleteGroup->setText(QApplication::translate("MainWindow", "\320\243\320\264\320\260\320\273\320\270\321\202\321\214", nullptr));
        actNewSubGroup->setText(QApplication::translate("MainWindow", "\320\235\320\276\320\262\320\276\320\265 \320\276\321\202\320\264\320\265\320\273\320\265\320\275\320\270\320\265", nullptr));
#ifndef QT_NO_TOOLTIP
        actNewSubGroup->setToolTip(QApplication::translate("MainWindow", "\320\235\320\276\320\262\320\276\320\265 \320\277\320\276\320\264\321\200\320\260\320\267\320\264\320\265\320\273\320\265\320\275\320\270\320\265", nullptr));
#endif // QT_NO_TOOLTIP
        actEditName->setText(QApplication::translate("MainWindow", "\320\235\320\260\320\267\320\262\320\260\320\275\320\270\320\265", nullptr));
        actNewGroup->setText(QApplication::translate("MainWindow", "\320\235\320\276\320\262\321\213\320\271 \320\262\320\267\320\262\320\276\320\264", nullptr));
        actReadData->setText(QApplication::translate("MainWindow", "\320\241\321\207\320\270\321\202\320\260\321\202\321\214 \320\264\320\260\320\275\320\275\321\213\320\265", nullptr));
        actCopyDB->setText(QApplication::translate("MainWindow", "\320\240\320\265\320\267\320\265\321\200\320\262\320\275\320\276\320\265 \320\272\320\276\320\277\320\270\321\200\320\276\320\262\320\260\320\275\320\270\320\265", nullptr));
        actHelp->setText(QApplication::translate("MainWindow", "\320\237\320\276\320\274\320\276\321\211\321\214", nullptr));
        actAbout->setText(QApplication::translate("MainWindow", "\320\236 \320\277\321\200\320\276\320\263\321\200\320\260\320\274\320\274\320\265", nullptr));
        actAddUsers->setText(QApplication::translate("MainWindow", "\320\222\320\276\320\265\320\275\320\275\320\276\321\201\320\273\321\203\320\266\320\260\321\211\320\270\320\265", nullptr));
        actAddDevices->setText(QApplication::translate("MainWindow", " \320\241\320\265\321\200\320\270\320\271\320\275\321\213\320\265 \320\275\320\276\320\274\320\265\321\200\320\260", nullptr));
        actNewRote->setText(QApplication::translate("MainWindow", "\320\235\320\276\320\262\320\260\321\217 \321\200\320\276\321\202\320\260", nullptr));
        actDeleteDB->setText(QApplication::translate("MainWindow", "\320\243\320\264\320\260\320\273\320\265\320\275\320\270\320\265 \320\221\320\224", nullptr));
        actLoadDB->setText(QApplication::translate("MainWindow", "\320\227\320\260\320\263\321\200\321\203\320\267\320\270\321\202\321\214 \320\221\320\224", nullptr));
        complect_number->setText(QApplication::translate("MainWindow", "\320\235\320\276\320\274\320\265\321\200 \320\272\320\276\320\274\320\277\320\273\320\265\320\272\321\202\320\260: 1000032", nullptr));
        label_9->setText(QApplication::translate("MainWindow", "\320\235\320\276\320\274\320\265\321\200 \320\222\320\247:", nullptr));
        label_17->setText(QApplication::translate("MainWindow", "\320\237\320\260\321\200\320\276\320\273\321\214:", nullptr));
        btnSaveAdmin->setText(QApplication::translate("MainWindow", "\320\241\320\276\321\205\321\200\320\260\320\275\320\270\321\202\321\214", nullptr));
        label->setText(QApplication::translate("MainWindow", "\320\234\320\241\320\232", nullptr));
        lblLOCALtime->setDisplayFormat(QApplication::translate("MainWindow", "dd.MM.yyyy HH:mm:ss", nullptr));
        lblMSKtime->setDisplayFormat(QApplication::translate("MainWindow", "dd.MM.yyyy HH:mm:ss", nullptr));
        label_13->setText(QApplication::translate("MainWindow", "\320\234\320\265\321\201\321\202\320\275\320\276\320\265", nullptr));
        toolBox->setItemText(toolBox->indexOf(pgSettings), QApplication::translate("MainWindow", "\320\235\320\260\321\201\321\202\321\200\320\276\320\271\320\272\320\270", nullptr));
        toolBox->setItemText(toolBox->indexOf(pgGroups), QApplication::translate("MainWindow", "\320\237\320\276\320\264\321\200\320\260\320\267\320\264\320\265\320\273\320\265\320\275\320\270\321\217", nullptr));
        chkGroup->setText(QString());
        tabAlphabet->setTabText(tabAlphabet->indexOf(tabAll), QApplication::translate("MainWindow", "\320\222\321\201\320\265", nullptr));
        tabAlphabet->setTabText(tabAlphabet->indexOf(tab1), QApplication::translate("MainWindow", "\320\220..\320\224", nullptr));
        tabAlphabet->setTabText(tabAlphabet->indexOf(tab2), QApplication::translate("MainWindow", "\320\225..\320\227", nullptr));
        tabAlphabet->setTabText(tabAlphabet->indexOf(tab4), QApplication::translate("MainWindow", "\320\230..\320\233", nullptr));
        tabAlphabet->setTabText(tabAlphabet->indexOf(tab3), QApplication::translate("MainWindow", "\320\234..\320\237", nullptr));
        tabAlphabet->setTabText(tabAlphabet->indexOf(tab5), QApplication::translate("MainWindow", "\320\240..\320\243", nullptr));
        tabAlphabet->setTabText(tabAlphabet->indexOf(tab6), QApplication::translate("MainWindow", "\320\244..\320\247", nullptr));
        tabAlphabet->setTabText(tabAlphabet->indexOf(tab7), QApplication::translate("MainWindow", "\320\250..\320\257", nullptr));
        btnHideDevices->setText(QApplication::translate("MainWindow", "\320\241\320\272\321\200\321\213\321\202\321\214 \320\277\321\200\320\270\320\261\320\276\321\200\321\213", nullptr));
        btnShowDevices->setText(QApplication::translate("MainWindow", "\320\237\320\276\320\272\320\260\320\267\320\260\321\202\321\214 \320\277\321\200\320\270\320\261\320\276\321\200\321\213", nullptr));
        tabWidget->setTabText(tabWidget->indexOf(tabList), QApplication::translate("MainWindow", "\320\241\320\277\320\270\321\201\320\276\320\272", nullptr));
        btnAdd->setText(QApplication::translate("MainWindow", "\320\235\320\276\320\262\321\213\320\271", nullptr));
        btnDelete->setText(QApplication::translate("MainWindow", "\320\243\320\264\320\260\320\273\320\270\321\202\321\214", nullptr));
        btnSave->setText(QApplication::translate("MainWindow", "\320\241\320\276\321\205\321\200\320\260\320\275\320\270\321\202\321\214", nullptr));
        btnDevice->setText(QApplication::translate("MainWindow", "\320\264\320\276\320\267\320\270\320\274\320\265\321\202\321\200", nullptr));
        label_5->setText(QApplication::translate("MainWindow", "\320\224\320\260\321\202\320\260 \321\200\320\276\320\266\320\264\320\265\320\275\320\270\321\217", nullptr));
        label_7->setText(QApplication::translate("MainWindow", "\320\237\320\276\320\273", nullptr));
        cmbSex->setItemText(0, QApplication::translate("MainWindow", "\320\234\321\203\320\266", nullptr));
        cmbSex->setItemText(1, QApplication::translate("MainWindow", "\320\226\320\265\320\275", nullptr));

        label_6->setText(QApplication::translate("MainWindow", "\320\224\320\276\320\277. \320\270\320\275\321\204\320\276\321\200\320\274\320\260\321\206\320\270\321\217", nullptr));
        edtComment->setPlaceholderText(QApplication::translate("MainWindow", "\320\264\320\276\320\277\320\276\320\273\320\275\320\270\321\202\320\265\320\273\321\214\320\275\321\213\320\265 \321\201\320\262\320\265\320\264\320\265\320\275\320\270\321\217...", nullptr));
        chkFligthcrew->setText(QApplication::translate("MainWindow", "\320\247\320\273\320\265\320\275 \320\273\320\265\321\202\320\275\320\276\320\263\320\276\n"
"\321\215\320\272\320\270\320\277\320\260\320\266\320\260", nullptr));
        pushButton->setText(QApplication::translate("MainWindow", "\320\235\320\260\320\272\320\276\320\277. \320\264\320\276\320\267\320\260 (\320\274\320\227\320\262)", nullptr));
        label_2->setText(QApplication::translate("MainWindow", "\320\244\320\260\320\274\320\270\320\273\320\270\321\217", nullptr));
        edtSurname->setPlaceholderText(QApplication::translate("MainWindow", "\321\204\320\260\320\274\320\270\320\273\320\270\321\217...", nullptr));
        label_3->setText(QApplication::translate("MainWindow", "\320\230\320\274\321\217", nullptr));
        edtFirstname->setPlaceholderText(QApplication::translate("MainWindow", "\320\270\320\274\321\217...", nullptr));
        label_4->setText(QApplication::translate("MainWindow", "\320\236\321\202\321\207\320\265\321\201\321\202\320\262\320\276", nullptr));
        edtMiddlename->setPlaceholderText(QApplication::translate("MainWindow", "\320\276\321\202\321\207\320\265\321\201\321\202\320\262\320\276...", nullptr));
        label_10->setText(QApplication::translate("MainWindow", "\320\224\320\276\320\273\320\266\320\275\320\276\321\201\321\202\321\214", nullptr));
        label_11->setText(QApplication::translate("MainWindow", "\320\227\320\262\320\260\320\275\320\270\320\265", nullptr));
        cmbRank->setItemText(0, QApplication::translate("MainWindow", "qweqeqew", nullptr));

        label_12->setText(QApplication::translate("MainWindow", "\320\237\320\276\320\264\321\200\320\260\320\267\320\264\320\265\320\273\320\265\320\275\320\270\320\265", nullptr));
        cmbGroup->setItemText(0, QApplication::translate("MainWindow", "11111", nullptr));

        label_8->setText(QApplication::translate("MainWindow", "\320\233\320\270\321\207\320\275\321\213\320\271 \342\204\226", nullptr));
        btnMilitaryNum->setText(QApplication::translate("MainWindow", "\342\204\226 \320\222\320\247", nullptr));
        rdbClassA->setText(QApplication::translate("MainWindow", "\320\232\320\260\321\202\320\265\320\263\320\276\321\200\320\270\321\217 \320\220", nullptr));
        rdbClassB->setText(QApplication::translate("MainWindow", "\320\232\320\260\321\202\320\265\320\263\320\276\321\200\320\270\321\217 \320\221", nullptr));
        btnRecPrev->setText(QApplication::translate("MainWindow", "<", nullptr));
        btnRecNext->setText(QApplication::translate("MainWindow", ">", nullptr));
        textBrowser->setHtml(QApplication::translate("MainWindow", "<!DOCTYPE HTML PUBLIC \"-//W3C//DTD HTML 4.0//EN\" \"http://www.w3.org/TR/REC-html40/strict.dtd\">\n"
"<html><head><meta name=\"qrichtext\" content=\"1\" /><style type=\"text/css\">\n"
"p, li { white-space: pre-wrap; }\n"
"</style></head><body style=\" font-family:'DejaVu Sans Mono','DejaVu Sans Mono','DejaVu Sans Mono','DejaVu Sans Mono'; font-size:11pt; font-weight:400; font-style:normal;\">\n"
"<p style=\" margin-top:0px; margin-bottom:0px; margin-left:0px; margin-right:0px; -qt-block-indent:0; text-indent:0px;\">\320\222\321\213\320\264\320\260\320\275 <span style=\" color:#0000ff;\">21.08.2019</span> \342\204\226 <span style=\" color:#0000ff;\">1000032</span> \320\242\320\270\320\277 <span style=\" color:#0000ff;\">\320\224-16-01</span></p></body></html>", nullptr));
        btnReissueDevice->setText(QApplication::translate("MainWindow", "\320\237\320\265\321\200\320\265\320\267\320\260\320\277\320\270\321\201\320\260\321\202\321\214 \320\264\320\276\320\267\320\270\320\274\320\265\321\202\321\200", nullptr));
        lblDeviceinfo->setText(QString());
        tabWidget->setTabText(tabWidget->indexOf(tabCard), QApplication::translate("MainWindow", "\320\232\320\260\321\200\321\202\320\276\321\207\320\272\320\260", nullptr));
        toolBox->setItemText(toolBox->indexOf(pgUser), QApplication::translate("MainWindow", "\320\222\320\276\320\265\320\275\320\275\320\276\321\201\320\273\321\203\320\266\320\260\321\211\320\270\320\265", nullptr));
        toolBox->setItemText(toolBox->indexOf(pgDevices), QApplication::translate("MainWindow", "\320\237\321\200\320\270\320\261\320\276\321\200\321\213", nullptr));
        btnRefreshHistory->setText(QApplication::translate("MainWindow", "\320\236\320\261\320\275\320\276\320\262\320\270\321\202\321\214", nullptr));
        toolBox->setItemText(toolBox->indexOf(pgDeviceHistory), QApplication::translate("MainWindow", "\320\230\321\201\321\202\320\276\321\200\320\270\321\217 \320\277\321\200\320\270\320\261\320\276\321\200\320\276\320\262", nullptr));
        chkGroupDose->setText(QApplication::translate("MainWindow", "\320\237\320\276\320\264\321\200\320\260\320\267\320\264\320\265\320\273\320\265\320\275\320\270\320\265", nullptr));
        cmbGroupDose->setItemText(0, QApplication::translate("MainWindow", "\320\235\320\276\320\262\321\213\320\271 \321\215\320\273\320\265\320\274\320\265\320\275\321\202/\320\235\320\276\320\262\321\213\320\271 \321\215\320\273\320\265\320\274\320\265\320\275\321\202", nullptr));

        chkPeriodDose->setText(QApplication::translate("MainWindow", "\320\237\320\265\321\200\320\270\320\276\320\264 \321\201:", nullptr));
        edtPeriodFrom->setDisplayFormat(QApplication::translate("MainWindow", "dd.MM.yyyy HH:mm", nullptr));
        label_16->setText(QApplication::translate("MainWindow", "     \320\277\320\276:", nullptr));
        edtPeriodTo->setDisplayFormat(QApplication::translate("MainWindow", "dd.MM.yyyy HH:mm", nullptr));
        btnCalc->setText(QApplication::translate("MainWindow", "\320\237\320\265\321\200\320\265\321\201\321\207\320\270\321\202\320\260\321\202\321\214", nullptr));
        btnReport->setText(QApplication::translate("MainWindow", "\320\236\321\202\321\207\320\265\321\202", nullptr));
        toolBox->setItemText(toolBox->indexOf(pgEvents), QApplication::translate("MainWindow", "\320\224\320\276\320\267\320\260", nullptr));
        btnReport_day->setText(QApplication::translate("MainWindow", "\320\225\320\266\320\265\321\201\321\203\321\202\320\276\321\207\320\275\320\276\320\265 \320\264\320\276\320\275\320\265\321\201\320\265\320\275\320\270\320\265", nullptr));
        btnReport_protocol->setText(QApplication::translate("MainWindow", "\320\236\321\202\321\207\320\265\321\202", nullptr));
        toolBox->setItemText(toolBox->indexOf(pgReport), QApplication::translate("MainWindow", "\320\224\320\276\320\275\320\265\321\201\320\265\320\275\320\270\320\265", nullptr));
        menu->setTitle(QApplication::translate("MainWindow", "\320\224\320\265\320\271\321\201\321\202\320\262\320\270\321\217", nullptr));
        menu_2->setTitle(QApplication::translate("MainWindow", "\320\241\320\277\321\200\320\260\320\262\320\272\320\260", nullptr));
        menu_3->setTitle(QApplication::translate("MainWindow", "\320\230\320\274\320\277\320\276\321\200\321\202", nullptr));
#ifndef QT_NO_STATUSTIP
        statusbar->setStatusTip(QString());
#endif // QT_NO_STATUSTIP
    } // retranslateUi

};

namespace Ui {
    class MainWindow: public Ui_MainWindow {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_MAINWINDOW_H
