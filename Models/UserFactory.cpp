#include "UserFactory.h"

#include "Models/Student.h"
#include "Models/Teacher.h"
#include "Models/Guest.h"

UserPtr UserFactory::create(
    Role role,
    int id,
    const QString& username,
    int profileId,
    const QString& firstName,
    const QString& lastName,
    int classId
)
{
    switch (role) {
    case Role::Student:
        return std::make_shared<Student>(
            id, username, profileId, firstName, lastName, classId);

    case Role::Teacher:
        return std::make_shared<Teacher>(
            id, username, profileId, firstName, lastName);

    case Role::Guest:
        return createGuest();
    }

    return createGuest();
}

UserPtr UserFactory::createGuest()
{
    return std::make_shared<Guest>();
}
