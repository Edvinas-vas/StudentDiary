#include "AttendanceService.h"

#include <QDate>

AttendanceService::AttendanceService(const QSqlDatabase& database)
    : BaseService(database)
{
}

bool AttendanceService::getSummary(
    int studentId,
    AttendanceSummary& summary,
    QString* errorMessage
) const
{
    summary = AttendanceSummary();

    if (!ensureOpen(errorMessage))
        return false;

    QSqlQuery query(database);

    query.prepare(R"SQL(
        SELECT
            COUNT(*),
            SUM(CASE WHEN status IN ('present', 'late') THEN 1 ELSE 0 END),
            SUM(CASE WHEN status = 'absent' THEN 1 ELSE 0 END),
            SUM(CASE WHEN status = 'excused' THEN 1 ELSE 0 END)
        FROM Attendance
        WHERE student_id = ?;
    )SQL");

    query.addBindValue(studentId);

    if (!query.exec() || !query.next())
        return failQuery(query, errorMessage);

    summary.totalLessons = query.value(0).toInt();
    summary.attendedLessons = query.value(1).toInt();
    summary.missedLessons = query.value(2).toInt();
    summary.excusedLessons = query.value(3).toInt();

    // Уважительные причины не снижают процент посещаемости
    const int counted = summary.totalLessons - summary.excusedLessons;

    summary.attendancePercentage = counted > 0
        ? static_cast<double>(summary.attendedLessons) / counted * 100.0
        : 0.0;

    clearError(errorMessage);
    return true;
}

bool AttendanceService::getStudentAttendance(
    int studentId,
    QList<AttendanceRecord>& records,
    QString* errorMessage
) const
{
    records.clear();

    if (!ensureOpen(errorMessage))
        return false;

    QSqlQuery query(database);

    query.prepare(R"SQL(
        SELECT
            Subjects.name,
            Teachers.first_name,
            Teachers.last_name,
            Attendance.lesson_date,
            Attendance.status,
            Attendance.note
        FROM Attendance
        INNER JOIN Subjects
            ON Attendance.subject_id = Subjects.id
        INNER JOIN Teachers
            ON Attendance.teacher_id = Teachers.id
        WHERE Attendance.student_id = ?
        ORDER BY Attendance.lesson_date DESC;
    )SQL");

    query.addBindValue(studentId);

    if (!query.exec())
        return failQuery(query, errorMessage);

    while (query.next()) {
        AttendanceRecord record;

        record.subjectName = query.value(0).toString();
        record.teacherName =
            query.value(1).toString() + " " + query.value(2).toString();
        record.lessonDate = query.value(3).toString();

        if (!attendanceStatusFromDb(query.value(4).toString(), record.status))
            continue;   // неизвестный статус в БД пропускаем

        record.note = query.value(5).toString();

        records.append(record);
    }

    clearError(errorMessage);
    return true;
}

bool AttendanceService::addAttendance(
    int studentId,
    int teacherId,
    int subjectId,
    const QString& lessonDate,
    AttendanceStatus status,
    const QString& note,
    QString* errorMessage
) const
{
    if (!ensureOpen(errorMessage))
        return false;

    const QDate date = QDate::fromString(lessonDate, "yyyy-MM-dd");

    if (!date.isValid() || date.toString("yyyy-MM-dd") != lessonDate)
        return fail(errorMessage, "Netinkama pamokos data.");

    QSqlQuery query(database);

    // Права проверяются в запросе (TeacherSubjects).
    // Повторная отметка за ту же дату обновляет существующую запись.
    query.prepare(R"SQL(
        INSERT INTO Attendance (
            student_id,
            teacher_id,
            subject_id,
            lesson_date,
            status,
            note
        )
        SELECT
            Students.id,
            TeacherSubjects.teacher_id,
            TeacherSubjects.subject_id,
            ?, ?, ?
        FROM Students
        INNER JOIN TeacherSubjects
            ON TeacherSubjects.class_id = Students.class_id
        WHERE Students.id = ?
          AND TeacherSubjects.teacher_id = ?
          AND TeacherSubjects.subject_id = ?
        ON CONFLICT(student_id, subject_id, lesson_date) DO UPDATE SET
            teacher_id = excluded.teacher_id,
            status = excluded.status,
            note = excluded.note;
    )SQL");

    query.addBindValue(lessonDate);
    query.addBindValue(attendanceStatusToDb(status));
    query.addBindValue(note);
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
