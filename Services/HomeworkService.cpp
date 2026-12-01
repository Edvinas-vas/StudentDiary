#include "HomeworkService.h"

#include <QDate>

namespace
{
    const char* const SelectHomework =
        "SELECT "
        "Homework.id, "
        "Homework.title, "
        "Homework.description, "
        "Subjects.name, "
        "Teachers.first_name || ' ' || Teachers.last_name, "
        "Classes.name, "
        "Homework.assigned_at, "
        "Homework.due_date "
        "FROM Homework "
        "INNER JOIN Subjects ON Homework.subject_id = Subjects.id "
        "INNER JOIN Teachers ON Homework.teacher_id = Teachers.id "
        "INNER JOIN Classes ON Homework.class_id = Classes.id ";

    QList<HomeworkRecord> readRecords(QSqlQuery& query)
    {
        QList<HomeworkRecord> result;

        while (query.next()) {
            HomeworkRecord record;

            record.id = query.value(0).toInt();
            record.title = query.value(1).toString();
            record.description = query.value(2).toString();
            record.subjectName = query.value(3).toString();
            record.teacherName = query.value(4).toString();
            record.className = query.value(5).toString();
            record.assignedAt = query.value(6).toString();
            record.dueDate = query.value(7).toString();

            result.append(record);
        }

        return result;
    }
}

HomeworkService::HomeworkService(const QSqlDatabase& database)
    : BaseService(database)
{
}

bool HomeworkService::getStudentHomework(
    int studentId,
    QList<HomeworkRecord>& homework,
    QString* error
) const
{
    homework.clear();

    if (!ensureOpen(error))
        return false;

    QSqlQuery query(database);

    query.prepare(
        QString(SelectHomework) +
        "INNER JOIN Students ON Students.class_id = Classes.id "
        "WHERE Students.id = :studentId "
        "ORDER BY Homework.due_date ASC"
    );

    query.bindValue(":studentId", studentId);

    if (!query.exec())
        return failQuery(query, error);

    homework = readRecords(query);

    clearError(error);
    return true;
}

bool HomeworkService::getTeacherHomework(
    int teacherId,
    QList<HomeworkRecord>& homework,
    QString* error
) const
{
    homework.clear();

    if (!ensureOpen(error))
        return false;

    QSqlQuery query(database);

    query.prepare(
        QString(SelectHomework) +
        "WHERE Homework.teacher_id = :teacherId "
        "ORDER BY Homework.assigned_at DESC"
    );

    query.bindValue(":teacherId", teacherId);

    if (!query.exec())
        return failQuery(query, error);

    homework = readRecords(query);

    clearError(error);
    return true;
}

bool HomeworkService::addHomework(
    int teacherId,
    int subjectId,
    int classId,
    const QString& title,
    const QString& description,
    const QString& dueDate,
    QString* error
) const
{
    if (!ensureOpen(error))
        return false;

    if (title.trimmed().isEmpty())
        return fail(error, "Namų darbo pavadinimas negali būti tuščias.");

    const QDate date = QDate::fromString(dueDate, "yyyy-MM-dd");

    if (!date.isValid() || date.toString("yyyy-MM-dd") != dueDate)
        return fail(error, "Neteisingas atsiskaitymo terminas.");

    if (date < QDate::currentDate())
        return fail(error, "Atsiskaitymo terminas negali būti praeityje.");

    QSqlQuery query(database);

    query.prepare(
        "INSERT INTO Homework "
        "(teacher_id, subject_id, class_id, title, description, assigned_at, due_date) "
        "SELECT "
        ":teacherId, :subjectId, :classId, :title, :description, "
        "datetime('now', 'localtime'), :dueDate "
        "WHERE EXISTS ("
        "SELECT 1 FROM TeacherSubjects "
        "WHERE teacher_id = :teacherId "
        "AND subject_id = :subjectId "
        "AND class_id = :classId"
        ")"
    );

    query.bindValue(":teacherId", teacherId);
    query.bindValue(":subjectId", subjectId);
    query.bindValue(":classId", classId);
    query.bindValue(":title", title.trimmed());
    query.bindValue(":description", description.trimmed());
    query.bindValue(":dueDate", dueDate);

    if (!query.exec())
        return failQuery(query, error);

    if (query.numRowsAffected() != 1)
        return fail(error, "Mokytojas nėra priskirtas šiai klasei ar dalykui.");

    clearError(error);
    return true;
}

bool HomeworkService::deleteHomework(
    int teacherId,
    int homeworkId,
    QString* error
) const
{
    if (!ensureOpen(error))
        return false;

    QSqlQuery query(database);

    // Учитель может удалять только собственные задания
    query.prepare(
        "DELETE FROM Homework WHERE id = :id AND teacher_id = :teacherId"
    );

    query.bindValue(":id", homeworkId);
    query.bindValue(":teacherId", teacherId);

    if (!query.exec())
        return failQuery(query, error);

    if (query.numRowsAffected() != 1)
        return fail(error, "Namų darbas nerastas arba jums nepriklauso.");

    clearError(error);
    return true;
}
