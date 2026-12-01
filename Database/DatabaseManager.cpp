#include "DatabaseManager.h"

#include <QSqlError>
#include <QDebug>
#include <QCoreApplication>
#include <QDir>

DatabaseManager& DatabaseManager::instance()
{
    static DatabaseManager instance;
    return instance;
}

bool DatabaseManager::connect()
{
    if (database.isOpen())
        return true;

    if (!QSqlDatabase::isDriverAvailable("QSQLITE")) {
        qDebug() << "SQLite tvarkyklė nepasiekiama";
        return false;
    }

    database = QSqlDatabase::addDatabase("QSQLITE");

    QString dataDir = QDir(
        QCoreApplication::applicationDirPath()
    ).filePath("Data");

    QDir dir;

    if (!dir.exists(dataDir)) {
        if (!dir.mkpath(dataDir)) {
            qDebug() << "Nepavyko sukurti Data katalogo";
            return false;
        }
    }

    QString dbPath = QDir(dataDir).filePath("student_diary.db");

    database.setDatabaseName(dbPath);

    if (!database.open()) {
        qDebug() << "Duomenų bazės prisijungimo klaida"
                 << database.lastError().text();
        return false;
    }

    return true;
}

void DatabaseManager::disconnect()
{
    if (database.isOpen())
        database.close();
}

QSqlDatabase DatabaseManager::getDatabase() const
{
    return database;
}

bool DatabaseManager::isConnected() const
{
    return database.isOpen();
}

DatabaseManager::~DatabaseManager()
{
    disconnect();
}