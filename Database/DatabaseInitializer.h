#pragma once

#include <QSqlDatabase>

class DatabaseInitializer
{
public:
    static bool initialize(const QSqlDatabase& database);
};