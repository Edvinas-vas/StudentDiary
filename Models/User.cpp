#include "User.h"

User::User(
    int id,
    const QString& username,
    int profileId,
    const QString& firstName,
    const QString& lastName
)
    : id(id),
      username(username),
      profileId(profileId),
      firstName(firstName),
      lastName(lastName)
{
}

QString User::displayName() const
{
    return (firstName + " " + lastName).trimmed();
}

int User::getId() const { return id; }
QString User::getUsername() const { return username; }
int User::getProfileId() const { return profileId; }
QString User::getFirstName() const { return firstName; }
QString User::getLastName() const { return lastName; }

bool User::canAccess(PageId page) const
{
    return availablePages().contains(page);
}
