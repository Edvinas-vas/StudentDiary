#include <QFile>
#include <QDebug>
#include <QApplication>
#include <QSqlDatabase>

#include "Database/DatabaseManager.h"
#include "Database/DatabaseInitializer.h"
#include "Database/DatabaseSeeder.h"
#include "Services/ServiceFactory.h"
#include "Views/MainWindow.h"


int main(int argc, char *argv[])
{
    QApplication app(argc, argv);

    auto& databaseManager = DatabaseManager::instance();

    if (!databaseManager.connect()) {
        qDebug() << "Nepavyko prisijungti prie duomenų bazės";
        return -1;
    }

    if (!DatabaseInitializer::initialize(databaseManager.getDatabase())) {
        qDebug() << "Duomenų bazės inicijavimas nepavyko";
        return -1;
    }

    QSqlDatabase database = databaseManager.getDatabase();

    if (!DatabaseSeeder::seed(database)) {
        qDebug() << "Nepavyko užpildyti duomenų bazės pradiniais duomenimis";
        return -1;
    }

    // QSS
    QFile styleFile(":/styles/style.qss");

    if (styleFile.open(QFile::ReadOnly | QFile::Text)) {
        app.setStyleSheet(QString::fromUtf8(styleFile.readAll()));
    } else {
        qDebug() << "Nepavyko įkelti QSS failo"
                 << styleFile.errorString();
    }

    // Composition root: здесь создаются конкретные сервисы
    const ServiceRegistry services = createSqliteServices(database);

    MainWindow mainWindow(services);
    mainWindow.show();

    return app.exec();
}
