#include "GradeService.h"

GradeService::GradeService(const QSqlDatabase& database)
    : BaseService(database)
{
}

bool GradeService::getSummary(
    int studentId,
    double& averageGrade,
    int& gradeCount,
    QString* errorMessage
) const
{
    if (!ensureOpen(errorMessage))
        return false;

    QSqlQuery query(database);

    query.prepare(R"SQL(
        SELECT AVG(grade), COUNT(*)
        FROM Grades
        WHERE student_id = ?;
    )SQL");

    query.addBindValue(studentId);

    if (!query.exec() || !query.next())
        return failQuery(query, errorMessage);

    averageGrade = query.value(0).toDouble();
    gradeCount = query.value(1).toInt();

    clearError(errorMessage);
    return true;
}

bool GradeService::getStudentGrades(
    int studentId,
    QList<GradeRecord>& grades,
    QString* errorMessage
) const
{
    grades.clear();

    if (!ensureOpen(errorMessage))
        return false;

    QSqlQuery query(database);

    query.prepare(R"SQL(
        SELECT
            Subjects.name,
            Grades.grade,
            Teachers.first_name,
            Teachers.last_name,
            Grades.description,
            Grades.created_at
        FROM Grades
        INNER JOIN Subjects
            ON Grades.subject_id = Subjects.id
        INNER JOIN Teachers
            ON Grades.teacher_id = Teachers.id
        WHERE Grades.student_id = ?
        ORDER BY Grades.created_at DESC;
    )SQL");

    query.addBindValue(studentId);

    if (!query.exec())
        return failQuery(query, errorMessage);

    while (query.next()) {
        GradeRecord record;

        record.subjectName = query.value(0).toString();
        record.grade = query.value(1).toInt();
        record.teacherName =
            query.value(2).toString() + " " + query.value(3).toString();
        record.description = query.value(4).toString();
        record.createdAt = query.value(5).toString();

        grades.append(record);
    }

    clearError(errorMessage);
    return true;
}

bool GradeService::getSubjectAverages(
    int studentId,
    QList<SubjectAverage>& averages,
    QString* errorMessage
) const
{
    averages.clear();

    if (!ensureOpen(errorMessage))
        return false;

    QSqlQuery query(database);

    query.prepare(R"SQL(
        SELECT
            Subjects.name,
            AVG(Grades.grade),
            COUNT(Grades.id)
        FROM Grades
        INNER JOIN Subjects
            ON Grades.subject_id = Subjects.id
        WHERE Grades.student_id = ?
        GROUP BY Subjects.id, Subjects.name
        ORDER BY Subjects.name;
    )SQL");

    query.addBindValue(studentId);

    if (!query.exec())
        return failQuery(query, errorMessage);

    while (query.next()) {
        SubjectAverage average;

        average.subjectName = query.value(0).toString();
        average.averageGrade = query.value(1).toDouble();
        average.gradeCount = query.value(2).toInt();

        averages.append(average);
    }

    clearError(errorMessage);
    return true;
}

bool GradeService::addGrade(
    int studentId,
    int teacherId,
    int subjectId,
    int grade,
    const QString& description,
    QString* errorMessage
) const
{
    if (!ensureOpen(errorMessage))
        return false;

    if (grade < 1 || grade > 10)
        return fail(errorMessage, "Pažymys turi būti nuo 1 iki 10.");

    QSqlQuery query(database);

    // Оценку можно поставить, только если учитель ведёт этот предмет
    // в классе ученика (проверка прямо в запросе)
    query.prepare(R"SQL(
        INSERT INTO Grades (
            student_id,
            teacher_id,
            subject_id,
            grade,
            description,
            created_at
        )
        SELECT
            Students.id,
            TeacherSubjects.teacher_id,
            TeacherSubjects.subject_id,
            ?, ?,
            datetime('now', 'localtime')
        FROM Students
        INNER JOIN TeacherSubjects
            ON TeacherSubjects.class_id = Students.class_id
        WHERE Students.id = ?
          AND TeacherSubjects.teacher_id = ?
          AND TeacherSubjects.subject_id = ?;
    )SQL");

    query.addBindValue(grade);
    query.addBindValue(description);
    query.addBindValue(studentId);
    query.addBindValue(teacherId);
    query.addBindValue(subjectId);

    if (!query.exec())
        return failQuery(query, errorMessage);

    if (query.numRowsAffected() != 1) {
        return fail(errorMessage,
            "Mokinys, mokytojas arba dalyko priskyrimas nerastas.");
    }

    clearError(errorMessage);
    return true;
}
