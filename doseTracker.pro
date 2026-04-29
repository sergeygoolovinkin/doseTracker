QT       += core gui sql printsupport network


greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

CONFIG += c++11

# The following define makes your compiler emit warnings if you use
# any Qt feature that has been marked deprecated (the exact warnings
# depend on your compiler). Please consult the documentation of the
# deprecated API in order to know how to port your code away from it.
DEFINES += QT_DEPRECATED_WARNINGS

# You can also make your code fail to compile if it uses deprecated APIs.
# In order to do so, uncomment the following line.
# You can also select to disable deprecated APIs only up to a certain version of Qt.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0

include(qext_sp/qextserialport.pri)

SOURCES += \
    db.cpp \
    devicedatabase.cpp \
    devicesdelegate.cpp \
    dlgd16xx.cpp \
    dlglogin.cpp \
    eventsdelegate.cpp \
    main.cpp \
    mainwindow.cpp \
    militarytreeview.cpp \
    standardpaths.cpp \
    transport_d1601.cpp \
    treecombobox.cpp \
    treeitem.cpp \
    treemodel.cpp \
    treemodel.cpp \
    userview.cpp \
    transport\\irda\\irdatransport.cpp \
    D1602.cpp

HEADERS += \
    db.h \
    devicedatabase.h \
    devicesdelegate.h \
    dlgd16xx.h \
    dlglogin.h \
    eventsdelegate.h \
    mainwindow.h \
    militarytreeview.h \
    standardpaths.h \
    transport_d1601.h \
    treecombobox.h \
    treeitem.h \
    treemodel.h \
    userview.h \
    transport\\transport.h \
    transport\\irda\\irdatransport.h \
    D1602.h

FORMS += \
    dlgd16xx.ui \
    dlglogin.ui \
    mainwindow.ui

# Default rules for deployment.
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /home/pi/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target

RESOURCES += \
    resource.qrc

win32:RC_ICONS += resources/appico/windows.ico

unix {
    target.path = /usr/lib
    INSTALLS += target
    !mac:DEFINES += OS_UNIX
}

win32 {
    LIBS += Ws2_32.lib
    DEFINES += OS_WIN
}
