#include "DatabaseInitializer.h"

#include <QSqlQuery>
#include <QSqlError>
#include <QDebug>
#include <QStringList>

bool DatabaseInitializer::initialize(const QSqlDatabase& database)
{
    if (!database.isOpen()) {
        qDebug() << "Nepavyko inicijuoti duomenų bazės";
        return false;
    }

    QSqlQuery query(database);

    // Включаем поддержку внешних ключей SQLite
    if (!query.exec("PRAGMA foreign_keys = ON;")) {
        qDebug() << "Išorinių raktų klaida" << query.lastError().text();
        return false;
    }

    const QStringList tables = {

        // 1. Аккаунты и роли
        QString::fromUtf8(R"SQL(
            CREATE TABLE IF NOT EXISTS Users (
                id INTEGER PRIMARY KEY AUTOINCREMENT,
                username TEXT NOT NULL UNIQUE,
                password_hash TEXT NOT NULL,
                role TEXT NOT NULL
                    CHECK (role IN ('student', 'teacher')),
                created_at TEXT NOT NULL DEFAULT CURRENT_TIMESTAMP
            );
        )SQL"),

        // 2. Учителя
        QString::fromUtf8(R"SQL(
            CREATE TABLE IF NOT EXISTS Teachers (
                id INTEGER PRIMARY KEY AUTOINCREMENT,
                user_id INTEGER NOT NULL UNIQUE,
                first_name TEXT NOT NULL,
                last_name TEXT NOT NULL,

                FOREIGN KEY (user_id)
                    REFERENCES Users(id)
                    ON DELETE CASCADE
            );
        )SQL"),

        // 3. Школьные классы
        QString::fromUtf8(R"SQL(
            CREATE TABLE IF NOT EXISTS Classes (
                id INTEGER PRIMARY KEY AUTOINCREMENT,
                name TEXT NOT NULL UNIQUE,
                homeroom_teacher_id INTEGER,

                FOREIGN KEY (homeroom_teacher_id)
                    REFERENCES Teachers(id)
                    ON DELETE SET NULL
            );
        )SQL"),

        // 4. Ученики
        QString::fromUtf8(R"SQL(
            CREATE TABLE IF NOT EXISTS Students (
                id INTEGER PRIMARY KEY AUTOINCREMENT,
                user_id INTEGER NOT NULL UNIQUE,
                class_id INTEGER,
                first_name TEXT NOT NULL,
                last_name TEXT NOT NULL,

                FOREIGN KEY (user_id)
                    REFERENCES Users(id)
                    ON DELETE CASCADE,

                FOREIGN KEY (class_id)
                    REFERENCES Classes(id)
                    ON DELETE SET NULL
            );
        )SQL"),

        // 5. Предметы
        QString::fromUtf8(R"SQL(
            CREATE TABLE IF NOT EXISTS Subjects (
                id INTEGER PRIMARY KEY AUTOINCREMENT,
                name TEXT NOT NULL UNIQUE
            );
        )SQL"),

        // 6. Предметы учителей
        QString::fromUtf8(R"SQL(
            CREATE TABLE IF NOT EXISTS TeacherSubjects (
                teacher_id INTEGER NOT NULL,
                subject_id INTEGER NOT NULL,
                class_id INTEGER NOT NULL,

                PRIMARY KEY (teacher_id, subject_id, class_id),

                FOREIGN KEY (teacher_id)
                    REFERENCES Teachers(id)
                    ON DELETE CASCADE,

                FOREIGN KEY (subject_id)
                    REFERENCES Subjects(id)
                    ON DELETE CASCADE,

                FOREIGN KEY (class_id)
                    REFERENCES Classes(id)
                    ON DELETE CASCADE
            );
        )SQL"),

        // 7. Оценки
        QString::fromUtf8(R"SQL(
            CREATE TABLE IF NOT EXISTS Grades (
                id INTEGER PRIMARY KEY AUTOINCREMENT,
                student_id INTEGER NOT NULL,
                teacher_id INTEGER NOT NULL,
                subject_id INTEGER NOT NULL,
                grade INTEGER NOT NULL CHECK (grade BETWEEN 1 AND 10),
                description TEXT,
                created_at TEXT NOT NULL DEFAULT CURRENT_TIMESTAMP,

                FOREIGN KEY (student_id)
                    REFERENCES Students(id)
                    ON DELETE CASCADE,

                FOREIGN KEY (teacher_id)
                    REFERENCES Teachers(id)
                    ON DELETE RESTRICT,

                FOREIGN KEY (subject_id)
                    REFERENCES Subjects(id)
                    ON DELETE RESTRICT
            );
        )SQL"),

        // 8. Посещаемость
        QString::fromUtf8(R"SQL(
            CREATE TABLE IF NOT EXISTS Attendance (
                id INTEGER PRIMARY KEY AUTOINCREMENT,
                student_id INTEGER NOT NULL,
                teacher_id INTEGER NOT NULL,
                subject_id INTEGER NOT NULL,
                lesson_date TEXT NOT NULL,
                status TEXT NOT NULL
                    CHECK (status IN ('present', 'absent', 'late', 'excused')),
                note TEXT,

                FOREIGN KEY (student_id)
                    REFERENCES Students(id)
                    ON DELETE CASCADE,

                FOREIGN KEY (teacher_id)
                    REFERENCES Teachers(id)
                    ON DELETE RESTRICT,

                FOREIGN KEY (subject_id)
                    REFERENCES Subjects(id)
                    ON DELETE RESTRICT
            );
        )SQL"),

        // 9. Домашние задания
        QString::fromUtf8(R"SQL(
            CREATE TABLE IF NOT EXISTS Homework (
                id INTEGER PRIMARY KEY AUTOINCREMENT,
                teacher_id INTEGER NOT NULL,
                subject_id INTEGER NOT NULL,
                class_id INTEGER NOT NULL,
                title TEXT NOT NULL,
                description TEXT,
                assigned_at TEXT NOT NULL DEFAULT CURRENT_TIMESTAMP,
                due_date TEXT,

                FOREIGN KEY (teacher_id)
                    REFERENCES Teachers(id)
                    ON DELETE RESTRICT,

                FOREIGN KEY (subject_id)
                    REFERENCES Subjects(id)
                    ON DELETE RESTRICT,

                FOREIGN KEY (class_id)
                    REFERENCES Classes(id)
                    ON DELETE CASCADE
            );
        )SQL"),
        // 10. Расписание занятий
QString::fromUtf8(R"SQL(
            CREATE TABLE IF NOT EXISTS Lessons (
                id INTEGER PRIMARY KEY AUTOINCREMENT,
                teacher_id INTEGER NOT NULL,
                subject_id INTEGER NOT NULL,
                class_id INTEGER NOT NULL,
                room TEXT,
                day_of_week INTEGER NOT NULL
                    CHECK (day_of_week BETWEEN 1 AND 7),
                start_time TEXT NOT NULL,
                end_time TEXT NOT NULL,

                FOREIGN KEY (teacher_id)
                    REFERENCES Teachers(id)
                    ON DELETE RESTRICT,

                FOREIGN KEY (subject_id)
                    REFERENCES Subjects(id)
                    ON DELETE RESTRICT,

                FOREIGN KEY (class_id)
                    REFERENCES Classes(id)
                    ON DELETE CASCADE
            );
        )SQL"),

        // 11. Одна отметка посещаемости на ученика, предмет и дату
        QString::fromUtf8(R"SQL(
            CREATE UNIQUE INDEX IF NOT EXISTS idx_attendance_unique
            ON Attendance (student_id, subject_id, lesson_date);
        )SQL")
    };

    // Создаём таблицы по очереди
    for (const QString& sql : tables) {
        if (!query.exec(sql)) {
            qDebug() << "Lentelės kūrimo klaida"
                     << query.lastError().text();
            return false;
        }
    }


    return true;
}