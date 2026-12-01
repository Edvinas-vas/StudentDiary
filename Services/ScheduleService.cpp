#include "ScheduleService.h"

#include <QTime>

namespace
{
    const char* const SelectLessons =
        "SELECT "
        "Lessons.id, "
        "Subjects.name, "
        "Teachers.first_name || ' ' || Teachers.last_name, "
        "Classes.name, "
        "Lessons.room, "
        "Lessons.day_of_week, "
        "Lessons.start_time, "
        "Lessons.end_time "
        "FROM Lessons "
        "INNER JOIN Subjects ON Lessons.subject_id = Subjects.id "
        "INNER JOIN Teachers ON Lessons.teacher_id = Teachers.id "
        "INNER JOIN Classes ON Lessons.class_id = Classes.id ";

    const char* const OrderLessons =
        " ORDER BY Lessons.day_of_week ASC, Lessons.start_time ASC";
}

ScheduleService::ScheduleService(const QSqlDatabase& database)
    : BaseService(database)
{
}

bool ScheduleService::runLessonQuery(
    const QString& whereClause,
    const QVariant& value,
    QList<LessonRecord>& lessons,
    QString* error
) const
{
    lessons.clear();

    if (!ensureOpen(error))
        return false;

    QSqlQuery query(database);

    query.prepare(
        QString(SelectLessons) + whereClause + QString(OrderLessons)
    );

    query.addBindValue(value);

    if (!query.exec())
        return failQuery(query, error);

    while (query.next()) {
        LessonRecord record;

        record.id = query.value(0).toInt();
        record.subjectName = query.value(1).toString();
        record.teacherName = query.value(2).toString();
        record.className = query.value(3).toString();
        record.room = query.value(4).toString();
        record.dayOfWeek = query.value(5).toInt();
        record.startTime = query.value(6).toString();
        record.endTime = query.value(7).toString();

        lessons.append(record);
    }

    clearError(error);
    return true;
}

bool ScheduleService::getStudentSchedule(
    int studentId,
    QList<LessonRecord>& lessons,
    QString* error
) const
{
    return runLessonQuery(
        "INNER JOIN Students ON Students.class_id = Classes.id "
        "WHERE Students.id = ?",
        studentId, lessons, error
    );
}

bool ScheduleService::getTeacherSchedule(
    int teacherId,
    QList<LessonRecord>& lessons,
    QString* error
) const
{
    return runLessonQuery(
        "WHERE Lessons.teacher_id = ?",
        teacherId, lessons, error
    );
}

bool ScheduleService::getClassScheduleByName(
    const QString& className,
    QList<LessonRecord>& lessons,
    QString* error
) const
{
    return runLessonQuery(
        "WHERE Classes.name = ?",
        className, lessons, error
    );
}

bool ScheduleService::addLesson(
    int teacherId,
    int subjectId,
    int classId,
    const QString& room,
    int dayOfWeek,
    const QString& startTime,
    const QString& endTime,
    QString* error
) const
{
    if (!ensureOpen(error))
        return false;

    if (dayOfWeek < 1 || dayOfWeek > 7)
        return fail(error, "Neteisinga savaitės diena.");

    const QTime start = QTime::fromString(startTime, "HH:mm");
    const QTime end = QTime::fromString(endTime, "HH:mm");

    if (!start.isValid() || !end.isValid() || start >= end)
        return fail(error, "Neteisingas pamokos laikas.");

    QSqlQuery query(database);

    query.prepare(
        "INSERT INTO Lessons "
        "(teacher_id, subject_id, class_id, room, day_of_week, "
        "start_time, end_time) "
        "SELECT "
        ":teacherId, :subjectId, :classId, :room, :dayOfWeek, "
        ":startTime, :endTime "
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
    query.bindValue(":room", room.trimmed());
    query.bindValue(":dayOfWeek", dayOfWeek);
    query.bindValue(":startTime", startTime);
    query.bindValue(":endTime", endTime);

    if (!query.exec())
        return failQuery(query, error);

    if (query.numRowsAffected() != 1)
        return fail(error, "Mokytojas nėra priskirtas šiai klasei ar dalykui.");

    clearError(error);
    return true;
}
