#pragma once

#include <QString>

#include "Models/User.h"

class IAuthService
{
public:
    virtual ~IAuthService() = default;

    virtual bool login(
        const QString& username,
        const QString& password,
        UserPtr& authenticatedUser,
        QString* errorMessage = nullptr
    ) const = 0;
};
