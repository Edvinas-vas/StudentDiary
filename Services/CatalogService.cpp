#include "CatalogService.h"

CatalogService::CatalogService(const QSqlDatabase& database)
    : BaseService(database)
{
}

bool CatalogService::getTeacherClasses(
    int teacherId,
    QList<ClassRecord>& classes,
    QString* errorMessage
) const
{
    classes.clear();

    if (!ensureOpen(errorMessage))
        return false;

    QSqlQuery query(database);

    query.prepare(R"SQL(
        SELECT DISTINCT Classes.id, Classes.name
        FROM TeacherSubjects
        INNER JOIN Classes
            ON TeacherSubjects.class_id = Classes.id
        WHERE TeacherSubjects.teacher_id = ?
        ORDER BY Classes.name;
    )SQL");

    query.addBindValue(teacherId);

    if (!query.exec())
        return failQuery(query, errorMessage);

    while (query.next()) {
        ClassRecord record;
        record.id = query.value(0).toInt();
        record.name = query.value(1).toString();
        classes.append(record);
    }

    clearError(errorMessage);
    return true;
}

bool CatalogService::getStudentsByClass(
    int classId,
    QList<StudentRecord>& students,
    QString* errorMessage
) const
{
    students.clear();

    if (!ensureOpen(errorMessage))
        return false;

    QSqlQuery query(database);

    query.prepare(R"SQL(
        SELECT id, first_name, last_name
        FROM Students
        WHERE class_id = ?
        ORDER BY last_name, first_name;
    )SQL");

    query.addBindValue(classId);

    if (!query.exec())
        return failQuery(query, errorMessage);

    while (query.next()) {
        StudentRecord record;
        record.id = query.value(0).toInt();
        record.firstName = query.value(1).toString();
        record.lastName = query.value(2).toString();
        students.append(record);
    }

    clearError(errorMessage);
    return true;
}

bool CatalogService::getTeacherSubjects(
    int teacherId,
    int classId,
    QList<SubjectRecord>& subjects,
    QString* errorMessage
) const
{
    subjects.clear();

    if (!ensureOpen(errorMessage))
        return false;

    QSqlQuery query(database);

    query.prepare(R"SQL(
        SELECT Subjects.id, Subjects.name
        FROM TeacherSubjects
        INNER JOIN Subjects
            ON TeacherSubjects.subject_id = Subjects.id
        WHERE TeacherSubjects.teacher_id = ?
          AND TeacherSubjects.class_id = ?
        ORDER BY Subjects.name;
    )SQL");

    query.addBindValue(teacherId);
    query.addBindValue(classId);

    if (!query.exec())
        return failQuery(query, errorMessage);

    while (query.next()) {
        SubjectRecord record;
        record.id = query.value(0).toInt();
        record.name = query.value(1).toString();
        subjects.append(record);
    }

    clearError(errorMessage);
    return true;
}

bool CatalogService::getStudentClassName(
    int studentId,
    QString& className,
    QString* errorMessage
) const
{
    className.clear();

    if (!ensureOpen(errorMessage))
        return false;

    QSqlQuery query(database);

    query.prepare(R"SQL(
        SELECT Classes.name
        FROM Students
        LEFT JOIN Classes
            ON Students.class_id = Classes.id
        WHERE Students.id = ?;
    )SQL");

    query.addBindValue(studentId);

    if (!query.exec())
        return failQuery(query, errorMessage);

    if (!query.next())
        return fail(errorMessage, "Mokinys nerastas.");

    className = query.value(0).toString();

    clearError(errorMessage);
    return true;
}
