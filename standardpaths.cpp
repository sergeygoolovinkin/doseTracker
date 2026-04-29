#include "standardpaths.h"

#if QT_VERSION >= 0x050000
#  include <QStandardPaths>
#else
#  include <QDesktopServices>
#endif
#include <QDir>
#include <QApplication>


StandardPaths::StandardPaths()
{

}

QString StandardPaths::dataLocation()
{
    QString dataPath;
#if QT_VERSION >= 0x050000
    dataPath = QStandardPaths::writableLocation(QStandardPaths::RuntimeLocation);
#else
    dataPath = QDesktopServices::storageLocation(QDesktopServices::RuntimeLocation);
#endif

    dataPath = QCoreApplication::applicationDirPath();

    QDir dataDir;
    if (!dataDir.mkpath(dataPath))
        return QLatin1String("");
    dataPath.append(QDir::separator());
    return dataPath;
}
