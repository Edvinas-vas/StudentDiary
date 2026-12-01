#pragma once

#include <QSqlDatabase>

class DatabaseSeeder
{
public:
    static bool seed(QSqlDatabase& database);
};