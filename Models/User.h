#pragma once

#include <QString>
#include <QList>
#include <QMetaType>
#include <memory>

#include "Models/Role.h"
#include "Models/PageId.h"

// Абстрактный пользователь системы.
// Конкретное поведение (роль, доступные страницы) определяют наследники.
class User
{
public:
    User(
        int id,
        const QString& username,
        int profileId,
        const QString& firstName,
        const QString& lastName
    );

    virtual ~User() = default;

    virtual Role role() const = 0;
    virtual QList<PageId> availablePages() const = 0;
    virtual QString displayName() const;

    int getId() const;
    QString getUsername() const;
    int getProfileId() const;
    QString getFirstName() const;
    QString getLastName() const;

    bool isStudent() const { return role() == Role::Student; }
    bool isTeacher() const { return role() == Role::Teacher; }
    bool isGuest() const { return role() == Role::Guest; }

    bool canAccess(PageId page) const;

private:
    int id;
    QString username;
    int profileId;
    QString firstName;
    QString lastName;
};

using UserPtr = std::shared_ptr<User>;

