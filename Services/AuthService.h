#pragma once

#include <QSqlDatabase>

#include "Services/BaseService.h"
#include "Services/Interfaces/IAuthService.h"

class AuthService : public IAuthService, protected BaseService
{
public:
    explicit AuthService(const QSqlDatabase& database);

    bool login(
        const QString& username,
        const QString& password,
        UserPtr& authenticatedUser,
        QString* errorMessage = nullptr
    ) const override;

private:
    UserPtr loadStudent(int userId, const QString& username, QString* error) const;
    UserPtr loadTeacher(int userId, const QString& username, QString* error) const;
};
