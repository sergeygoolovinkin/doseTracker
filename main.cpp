#include "db.h"
#include "mainwindow.h"
#include "dlglogin.h"

#include <QApplication>
#include <QMessageBox>
#include <QDateTime>
#include <QFile>
#include <QTextStream>

static QtMessageHandler originalHandler = nullptr;

void myMessageHandler(QtMsgType type, const QMessageLogContext &context, const QString &msg)
{
    // Открываем файл лога в папке с программой
    static QFile logFile(QCoreApplication::applicationDirPath() + "/debug.log");
    if (!logFile.isOpen()) {
        if (logFile.open(QIODevice::WriteOnly | QIODevice::Append | QIODevice::Text)) {
            QTextStream stream(&logFile);
            stream << "\n=== Log started at " << QDateTime::currentDateTime().toString("yyyy-MM-dd HH:mm:ss") << " ===\n";
        }
    }
    if (logFile.isOpen()) {
        QTextStream stream(&logFile);
        stream << QDateTime::currentDateTime().toString("HH:mm:ss.zzz") << " " << msg << "\n";
        stream.flush(); // сразу сбрасываем на диск
    }

    // Также выводим в консоль (для отладки в IDE)
    if (originalHandler)
        originalHandler(type, context, msg);
    else
        fprintf(stderr, "%s\n", msg.toUtf8().constData());

    // На критических ошибках гарантированно завершаем программу (чтобы лог точно сохранился)
    if (type == QtFatalMsg) {
        abort();
    }
}

bool login()
{
    dlgLogin dlg;
    int ret = dlg.exec();
    return QDialog::Accepted == ret;
}

int main(int argc, char *argv[])
{
    // Устанавливаем наш обработчик сообщений
    QtMessageHandler prevHandler = qInstallMessageHandler(myMessageHandler);
    originalHandler = prevHandler;   // сохраняем оригинальный

    QCoreApplication::setAttribute(Qt::AA_ShareOpenGLContexts);
    QCoreApplication::setAttribute(Qt::AA_EnableHighDpiScaling);

#ifdef Q_OS_LINUX
     #if defined(Q_OS_ANDROID)
     #else
         qputenv("QT_IM_MODULE", QByteArray("qtvirtualkeyboard"));
         qputenv("QT_VIRTUALKEYBOARD_STYLE", QByteArray("retro"));
         qputenv("QT_QPA_EGLFS_PHYSICAL_WIDTH", QByteArray("220"));
         qputenv("QT_QPA_EGLFS_PHYSICAL_HEIGHT", QByteArray("127"));
     #endif
 #endif
// #ifdef Q_OS_WIN
    // qputenv("QT_IM_MODULE", QByteArray("qtvirtualkeyboard"));
     // cliccando sul globo non compare la lista delle lingue. Bisogna andare in modo cirlocare a cercare quella giusta.
     //qputenv("QT_VIRTUALKEYBOARD_STYLE", QByteArray("retro"));
// #endif

    QCoreApplication::setAttribute(Qt::AA_ShareOpenGLContexts);
    QCoreApplication::setAttribute(Qt::AA_EnableHighDpiScaling);
    qRegisterMetaType<Transport_D1601::Command>("Transport_D1601::Command");

    QApplication a(argc, argv);
    QString locale = QLatin1String("ru"); //QLocale::system().name();
    QTranslator qtTranslator;
    if (qtTranslator.load("qt_" + locale, QLibraryInfo::location(QLibraryInfo::TranslationsPath)))
        a.installTranslator(&qtTranslator);
    else if (qtTranslator.load("qt_" + locale))
        a.installTranslator(&qtTranslator);

    // инициализация базы (создание, если ее нет)

    if (!login())
    {
        QMessageBox::warning(nullptr, QString::fromUtf8("Ошибка входа"), QString::fromUtf8("QDialog::Accepted != ret"));

        return -2;
        //retiurn 0;
    }
    else
    {
    }

    MainWindow w;
    //w.setWindowFlags( Qt::Window | Qt::WindowStaysOnTopHint | Qt::FramelessWindowHint);
    //w.setWindowState( Qt::WindowFullScreen | Qt::WindowActive);

    w.show();

    return a.exec();
}
