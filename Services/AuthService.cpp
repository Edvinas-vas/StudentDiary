#include "AuthService.h"

#include <QDebug>

#include "Models/UserFactory.h"
#include "Services/PasswordHasher.h"

AuthService::AuthService(const QSqlDatabase& database)
    : BaseService(database)
{
}

bool AuthService::login(
    const QString& username,
    const QString& password,
    UserPtr& authenticatedUser,
    QString* errorMessage
) const
{
    if (username.trimmed().isEmpty() || password.isEmpty())
        return fail(errorMessage, "Įveskite vartotojo vardą ir slaptažodį.");

    if (!ensureOpen(errorMessage))
        return false;

    QSqlQuery query(database);

    query.prepare(R"SQL(
        SELECT id, username, password_hash, role
        FROM Users
        WHERE username = ?;
    )SQL");

    query.addBindValue(username.trimmed());

    if (!query.exec()) {
        qDebug() << "Prisijungimo užklausos klaida:" << query.lastError().text();
        return fail(errorMessage, "Duomenų bazės užklausa nepavyko.");
    }

    const QString invalidCredentials =
        "Neteisingas vartotojo vardas arba slaptažodis.";

    if (!query.next())
        return fail(errorMessage, invalidCredentials);

    const int userId = query.value("id").toInt();
    const QString storedUsername = query.value("username").toString();
    const QString storedHash = query.value("password_hash").toString();
    const QString roleText = query.value("role").toString();

    if (!PasswordHasher::verify(password, storedHash))
        return fail(errorMessage, invalidCredentials);

    Role role = Role::Guest;

    if (!roleFromString(roleText, role) || role == Role::Guest)
        return fail(errorMessage, "Nežinomas vartotojo vaidmuo.");

    UserPtr user = (role == Role::Student)
        ? loadStudent(userId, storedUsername, errorMessage)
        : loadTeacher(userId, storedUsername, errorMessage);

    if (!user)
        return false;

    authenticatedUser = user;
    clearError(errorMessage);
    return true;
}

UserPtr AuthService::loadStudent(
    int userId, const QString& username, QString* error) const
{
    QSqlQuery query(database);

    query.prepare(R"SQL(
        SELECT id, first_name, last_name, class_id
        FROM Students
        WHERE user_id = ?;
    )SQL");

    query.addBindValue(userId);

    if (!query.exec() || !query.next()) {
        fail(error, "Mokinio profilis nerastas.");
        return nullptr;
    }

    const int classId = query.value("class_id").isNull()
        ? -1
        : query.value("class_id").toInt();

    return UserFactory::create(
        Role::Student,
        userId,
        username,
        query.value("id").toInt(),
        query.value("first_name").toString(),
        query.value("last_name").toString(),
        classId
    );
}

UserPtr AuthService::loadTeacher(
    int userId, const QString& username, QString* error) const
{
    QSqlQuery query(database);

    query.prepare(R"SQL(
        SELECT id, first_name, last_name
        FROM Teachers
        WHERE user_id = ?;
    )SQL");

    query.addBindValue(userId);

    if (!query.exec() || !query.next()) {
        fail(error, "Mokytojo profilis nerastas.");
        return nullptr;
    }

    return UserFactory::create(
        Role::Teacher,
        userId,
        username,
        query.value("id").toInt(),
        query.value("first_name").toString(),
        query.value("last_name").toString()
    );
}
