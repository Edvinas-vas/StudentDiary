#include "DatabaseSeeder.h"

#include <QSqlQuery>
#include <QSqlError>
#include <QVariantList>
#include <QStringList>
#include <QHash>
#include <QDebug>

#include "Services/PasswordHasher.h"

namespace
{
    // ---------------------------------------------------------- helpers

    bool run(QSqlQuery& query, const QString& description)
    {
        if (!query.exec()) {
            qDebug() << description << query.lastError().text();
            return false;
        }
        return true;
    }

    // Возвращает первое значение первой строки или -1
    int scalarInt(
        const QSqlDatabase& database,
        const QString& sql,
        const QVariantList& binds = {}
    )
    {
        QSqlQuery query(database);
        query.prepare(sql);

        for (const QVariant& value : binds)
            query.addBindValue(value);

        if (!query.exec() || !query.next() || query.value(0).isNull())
            return -1;

        return query.value(0).toInt();
    }

    // Хэш считается только при реальной вставке и кэшируется
    QString hashFor(const QString& password)
    {
        static QHash<QString, QString> cache;

        if (!cache.contains(password))
            cache.insert(password, PasswordHasher::hash(password));

        return cache.value(password);
    }

    int insertAndGetId(QSqlQuery& query, const QString& description)
    {
        if (!run(query, description))
            return -1;

        return query.lastInsertId().toInt();
    }

    int ensureUser(
        const QSqlDatabase& database,
        const QString& username,
        const QString& role,
        const QString& password
    )
    {
        const int existing = scalarInt(
            database, "SELECT id FROM Users WHERE username = ?", { username });

        if (existing >= 0)
            return existing;

        QSqlQuery query(database);
        query.prepare(
            "INSERT INTO Users (username, password_hash, role) VALUES (?, ?, ?)");
        query.addBindValue(username);
        query.addBindValue(hashFor(password));
        query.addBindValue(role);

        return insertAndGetId(query, "Paskyros kūrimo klaida");
    }

    int ensureTeacher(
        const QSqlDatabase& database,
        const QString& username,
        const QString& firstName,
        const QString& lastName
    )
    {
        const int userId = ensureUser(database, username, "teacher", "Teacher123!");

        if (userId < 0)
            return -1;

        const int existing = scalarInt(
            database, "SELECT id FROM Teachers WHERE user_id = ?", { userId });

        if (existing >= 0)
            return existing;

        QSqlQuery query(database);
        query.prepare(
            "INSERT INTO Teachers (user_id, first_name, last_name) VALUES (?, ?, ?)");
        query.addBindValue(userId);
        query.addBindValue(firstName);
        query.addBindValue(lastName);

        return insertAndGetId(query, "Mokytojo profilio klaida");
    }

    int ensureStudent(
        const QSqlDatabase& database,
        const QString& username,
        const QString& firstName,
        const QString& lastName,
        int classId
    )
    {
        const int userId = ensureUser(database, username, "student", "Student123!");

        if (userId < 0)
            return -1;

        const int existing = scalarInt(
            database, "SELECT id FROM Students WHERE user_id = ?", { userId });

        if (existing >= 0)
            return existing;

        QSqlQuery query(database);
        query.prepare(
            "INSERT INTO Students (user_id, class_id, first_name, last_name) "
            "VALUES (?, ?, ?, ?)");
        query.addBindValue(userId);
        query.addBindValue(classId);
        query.addBindValue(firstName);
        query.addBindValue(lastName);

        return insertAndGetId(query, "Mokinio profilio klaida");
    }

    int ensureClass(
        const QSqlDatabase& database, const QString& name, int homeroomTeacherId)
    {
        const int existing = scalarInt(
            database, "SELECT id FROM Classes WHERE name = ?", { name });

        if (existing >= 0)
            return existing;

        QSqlQuery query(database);
        query.prepare(
            "INSERT INTO Classes (name, homeroom_teacher_id) VALUES (?, ?)");
        query.addBindValue(name);
        query.addBindValue(homeroomTeacherId);

        return insertAndGetId(query, "Klasės kūrimo klaida");
    }

    int ensureSubject(const QSqlDatabase& database, const QString& name)
    {
        const int existing = scalarInt(
            database, "SELECT id FROM Subjects WHERE name = ?", { name });

        if (existing >= 0)
            return existing;

        QSqlQuery query(database);
        query.prepare("INSERT INTO Subjects (name) VALUES (?)");
        query.addBindValue(name);

        return insertAndGetId(query, "Dalyko kūrimo klaida");
    }

    bool ensureTeacherSubject(
        const QSqlDatabase& database, int teacherId, int subjectId, int classId)
    {
        QSqlQuery query(database);
        query.prepare(
            "INSERT OR IGNORE INTO TeacherSubjects "
            "(teacher_id, subject_id, class_id) VALUES (?, ?, ?)");
        query.addBindValue(teacherId);
        query.addBindValue(subjectId);
        query.addBindValue(classId);

        return run(query, "Mokytojo dalykų susiejimo klaida:");
    }

    int tableCount(const QSqlDatabase& database, const QString& table)
    {
        return scalarInt(database, "SELECT COUNT(*) FROM " + table);
    }

    // ---------------------------------------------------------- seeding

    struct SeedContext
    {
        int classId = -1;
        int teacherId = -1;
        QList<int> studentIds;
        QList<int> subjectIds;
    };

    bool seedBase(const QSqlDatabase& database, SeedContext& context)
    {
        context.teacherId =
            ensureTeacher(database, "teacher", "Test", "Teacher");

        context.classId = ensureClass(database, "PI25", context.teacherId);

        const int mainStudent = ensureStudent(
            database, "student", "Test", "Student", context.classId);

        const int student2 = ensureStudent(
            database, "student2", "Jonas", "Jonaitis", context.classId);

        const int student3 = ensureStudent(
            database, "student3", "Ona", "Onaitė", context.classId);

        if (context.teacherId < 0 || context.classId < 0
            || mainStudent < 0 || student2 < 0 || student3 < 0)
            return false;

        context.studentIds = { mainStudent, student2, student3 };

        const QStringList subjects = {
            "Mathematics", "Programming", "English"
        };

        for (const QString& subject : subjects) {
            const int subjectId = ensureSubject(database, subject);

            if (subjectId < 0)
                return false;

            context.subjectIds.append(subjectId);

            if (!ensureTeacherSubject(
                    database, context.teacherId, subjectId, context.classId))
                return false;
        }

        return true;
    }

    struct LessonSeed
    {
        const char* subject;
        const char* teacherKey;
        const char* room;
        int day;
        const char* start;
        const char* end;
    };

    struct TeacherSeed
    {
        const char* key;
        const char* username;
        const char* firstName;
        const char* lastName;
    };

    bool seedTimetable(const QSqlDatabase& database, const SeedContext& context)
    {
        if (tableCount(database, "Lessons") != 0)
            return true;

        const TeacherSeed teachers[] = {
            { "liogiene",   "liogiene",   "T.", "Liogienė" },
            { "valukonis",  "valukonis",  "V.", "Valukonis" },
            { "katin",      "katin",      "I.", "Katin" },
            { "vasaityte",  "vasaityte",  "J.", "Vasaitytė" },
            { "mikoniene",  "mikoniene",  "R.", "Mikonienė" },
            { "liubinas",   "liubinas",   "V.", "Liubinas" },
            { "slimaneviciene", "slimaneviciene", "A.", "Šlimanavičienė" }
        };

        QHash<QString, int> teacherIds;

        for (const TeacherSeed& seed : teachers) {
            const int id = ensureTeacher(
                database,
                QString::fromUtf8(seed.username),
                QString::fromUtf8(seed.firstName),
                QString::fromUtf8(seed.lastName));

            if (id < 0)
                return false;

            teacherIds.insert(QString::fromUtf8(seed.key), id);
        }

        const char* S1s = "08:30"; const char* S1e = "10:00";
        const char* S2s = "10:15"; const char* S2e = "11:45";
        const char* S3s = "12:30"; const char* S3e = "14:00";

        const LessonSeed lessons[] = {
            // Pirmadienis
            { "Informacijos sistemos", "liogiene", "321", 1, S2s, S2e },
            { "Kibernetinis saugumas ir informacijos apsauga", "valukonis", "203", 1, S3s, S3e },
            // Antradienis
            { "Objektinis programavimas", "katin", "326", 2, S1s, S1e },
            { "Informacijos sistemos", "liogiene", "416", 2, S2s, S2e },
            { "Statistika", "vasaityte", "422", 2, S3s, S3e },
            // Trečiadienis
            { "Objektinis programavimas", "katin", "321", 3, S1s, S1e },
            { "Objektinis programavimas", "katin", "202", 3, S2s, S2e },
            { "Teisė", "mikoniene", "320", 3, S3s, S3e },
            // Ketvirtadienis
            { "Statistika", "vasaityte", "422", 4, S1s, S1e },
            { "Kibernetinis saugumas ir informacijos apsauga", "valukonis", "203", 4, S2s, S2e },
            { "Nerelacinės duomenų bazės", "liubinas", "207", 4, S3s, S3e },
            // Penktadienis
            { "Taikomųjų tyrimų metodologija", "slimaneviciene", "207", 5, S3s, S3e }
        };

        for (const LessonSeed& lesson : lessons) {
            const int teacherId =
                teacherIds.value(QString::fromUtf8(lesson.teacherKey), -1);

            const int subjectId =
                ensureSubject(database, QString::fromUtf8(lesson.subject));

            if (teacherId < 0 || subjectId < 0)
                return false;

            if (!ensureTeacherSubject(
                    database, teacherId, subjectId, context.classId))
                return false;

            QSqlQuery query(database);
            query.prepare(
                "INSERT INTO Lessons (teacher_id, subject_id, class_id, room, "
                "day_of_week, start_time, end_time) VALUES (?, ?, ?, ?, ?, ?, ?)");
            query.addBindValue(teacherId);
            query.addBindValue(subjectId);
            query.addBindValue(context.classId);
            query.addBindValue(QString::fromUtf8(lesson.room));
            query.addBindValue(lesson.day);
            query.addBindValue(QString::fromUtf8(lesson.start));
            query.addBindValue(QString::fromUtf8(lesson.end));

            if (!run(query, "Pamokos kūrimo klaida:"))
                return false;
        }

        return true;
    }

    bool seedGrades(const QSqlDatabase& database, const SeedContext& context)
    {
        if (tableCount(database, "Grades") != 0)
            return true;

        const int values[] = { 9, 8, 10, 7, 9, 10, 8, 6, 9 };

        for (int si = 0; si < context.studentIds.size(); ++si) {
            for (int sj = 0; sj < context.subjectIds.size(); ++sj) {
                for (int k = 0; k < 2; ++k) {
                    QSqlQuery query(database);
                    query.prepare(
                        "INSERT INTO Grades (student_id, teacher_id, subject_id, "
                        "grade, description, created_at) "
                        "VALUES (?, ?, ?, ?, ?, datetime('now', ?, 'localtime'))");

                    query.addBindValue(context.studentIds[si]);
                    query.addBindValue(context.teacherId);
                    query.addBindValue(context.subjectIds[sj]);
                    query.addBindValue(values[(si * 3 + sj + k * 4) % 9]);
                    query.addBindValue(k == 0 ? "Kontrolinis darbas" : "Namų darbas");
                    query.addBindValue(
                        QString("-%1 days").arg(3 + si + sj * 4 + k * 9));

                    if (!run(query, "Pažymio kūrimo klaida:"))
                        return false;
                }
            }
        }

        return true;
    }

    bool seedAttendance(const QSqlDatabase& database, const SeedContext& context)
    {
        if (tableCount(database, "Attendance") != 0)
            return true;

        for (int si = 0; si < context.studentIds.size(); ++si) {
            for (int sj = 0; sj < context.subjectIds.size(); ++sj) {
                for (int d = 1; d <= 6; ++d) {
                    QString status = "present";
                    const int mix = si + sj + d;

                    if (mix % 7 == 0)       status = "absent";
                    else if (mix % 5 == 0)  status = "late";
                    else if (mix % 11 == 0) status = "excused";

                    QSqlQuery query(database);
                    query.prepare(
                        "INSERT INTO Attendance (student_id, teacher_id, subject_id, "
                        "lesson_date, status, note) "
                        "VALUES (?, ?, ?, date('now', ?, 'localtime'), ?, ?)");

                    query.addBindValue(context.studentIds[si]);
                    query.addBindValue(context.teacherId);
                    query.addBindValue(context.subjectIds[sj]);
                    query.addBindValue(QString("-%1 days").arg(d * 2 + sj));
                    query.addBindValue(status);
                    query.addBindValue(status == "present" ? "" : "Demo įrašas");

                    if (!run(query, "Lankomumo kūrimo klaida:"))
                        return false;
                }
            }
        }

        return true;
    }

    bool seedHomework(const QSqlDatabase& database, const SeedContext& context)
    {
        if (tableCount(database, "Homework") != 0)
            return true;

        struct HomeworkSeed
        {
            int subjectIndex;
            const char* title;
            const char* description;
            const char* dueOffset;
        };

        const HomeworkSeed items[] = {
            { 0, "Uždavinių sprendimas", "Išspręskite 1-10 uždavinius.", "+5 days" },
            { 1, "Projekto ataskaita", "Paruoškite projekto ataskaitą.", "+10 days" },
            { 2, "Esė", "Parašykite esė tema „My future“.", "-2 days" }
        };

        for (const HomeworkSeed& item : items) {
            QSqlQuery query(database);
            query.prepare(
                "INSERT INTO Homework (teacher_id, subject_id, class_id, title, "
                "description, assigned_at, due_date) "
                "VALUES (?, ?, ?, ?, ?, datetime('now', '-7 days', 'localtime'), "
                "date('now', ?, 'localtime'))");

            query.addBindValue(context.teacherId);
            query.addBindValue(context.subjectIds[item.subjectIndex]);
            query.addBindValue(context.classId);
            query.addBindValue(QString::fromUtf8(item.title));
            query.addBindValue(QString::fromUtf8(item.description));
            query.addBindValue(item.dueOffset);

            if (!run(query, "Namų darbo kūrimo klaida:"))
                return false;
        }

        return true;
    }
}

bool DatabaseSeeder::seed(QSqlDatabase& database)
{
    if (!database.isOpen()) {
        qDebug() << "Nepavyko užpildyti duomenų bazės: ryšys uždarytas!";
        return false;
    }

    if (!database.transaction()) {
        qDebug() << "Nepavyko pradėti operacijos:"
                 << database.lastError().text();
        return false;
    }

    SeedContext context;

    const bool success =
        seedBase(database, context)
        && seedTimetable(database, context)
        && seedGrades(database, context)
        && seedAttendance(database, context)
        && seedHomework(database, context);

    if (!success) {
        database.rollback();
        return false;
    }

    if (!database.commit()) {
        qDebug() << "Operacijos patvirtinimo klaida:"
                 << database.lastError().text();
        database.rollback();
        return false;
    }

    return true;
}
