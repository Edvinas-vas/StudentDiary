#include "PasswordHasher.h"

#include <QCryptographicHash>
#include <QPasswordDigestor>
#include <QRandomGenerator>
#include <QStringList>

namespace
{
    constexpr int Iterations = 120000;
    constexpr int SaltSize = 16;
    constexpr int HashSize = 32;
}

QString PasswordHasher::hash(const QString& password)
{
    QByteArray salt(SaltSize, Qt::Uninitialized);

    for (qsizetype i = 0; i < salt.size(); ++i) {
        salt[i] = static_cast<char>(
            QRandomGenerator::system()->generate() & 0xFF
        );
    }

    const QByteArray derived = QPasswordDigestor::deriveKeyPbkdf2(
        QCryptographicHash::Sha256,
        password.toUtf8(),
        salt,
        Iterations,
        HashSize
    );

    return QString("pbkdf2_sha256$%1$%2$%3")
        .arg(Iterations)
        .arg(QString::fromLatin1(salt.toHex()))
        .arg(QString::fromLatin1(derived.toHex()));
}

bool PasswordHasher::verify(const QString& password, const QString& storedHash)
{
    const QStringList parts = storedHash.split('$');

    if (parts.size() != 4 || parts[0] != "pbkdf2_sha256")
        return false;

    bool validIterations = false;
    const int iterations = parts[1].toInt(&validIterations);

    if (!validIterations || iterations < 10000 || iterations > 1000000)
        return false;

    const QByteArray salt = QByteArray::fromHex(parts[2].toLatin1());
    const QByteArray expected = QByteArray::fromHex(parts[3].toLatin1());

    if (salt.size() != SaltSize || expected.size() != HashSize)
        return false;

    const QByteArray actual = QPasswordDigestor::deriveKeyPbkdf2(
        QCryptographicHash::Sha256,
        password.toUtf8(),
        salt,
        iterations,
        HashSize
    );

    if (actual.size() != expected.size())
        return false;

    // Сравнение без раннего выхода
    unsigned char difference = 0;

    for (qsizetype i = 0; i < actual.size(); ++i) {
        difference |= static_cast<unsigned char>(actual[i] ^ expected[i]);
    }

    return difference == 0;
}
