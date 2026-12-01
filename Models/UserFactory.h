#pragma once

#include <QString>

#include "Models/User.h"

// Фабрика: единственное место, где выбирается конкретный класс пользователя
class UserFactory
{
public:
    static UserPtr create(
        Role role,
        int id,
        const QString& username,
        int profileId,
        const QString& firstName,
        const QString& lastName,
        int classId = -1
    );

    static UserPtr createGuest();
};
