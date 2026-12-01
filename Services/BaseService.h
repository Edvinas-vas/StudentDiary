#pragma once

#include <QSqlDatabase>
#include <QSqlQuery>
#include <QSqlError>
#include <QString>

// Общая логика всех сервисов: проверка соединения и работа с сообщениями об ошибках
class BaseService
{
protected:
    explicit BaseService(const QSqlDatabase& database)
        : database(database)
    {
    }

    bool ensureOpen(QString* error) const
    {
        if (!database.isOpen()) {
            if (error)
                *error = "Duomenų bazės ryšys nėra atidarytas.";
            return false;
        }
        return true;
    }

    static void clearError(QString* error)
    {
        if (error)
            error->clear();
    }

    static bool fail(QString* error, const QString& message)
    {
        if (error)
            *error = message;
        return false;
    }

    static bool failQuery(const QSqlQuery& query, QString* error)
    {
        return fail(error, query.lastError().text());
    }

    QSqlDatabase database;
};
