#pragma once

#include <QSqlDatabase>

#include "Services/BaseService.h"
#include "Services/Interfaces/IScheduleService.h"

class ScheduleService : public IScheduleService, protected BaseService
{
public:
    explicit ScheduleService(const QSqlDatabase& database);

    bool getStudentSchedule(
        int studentId,
        QList<LessonRecord>& lessons,
        QString* error = nullptr
    ) const override;

    bool getTeacherSchedule(
        int teacherId,
        QList<LessonRecord>& lessons,
        QString* error = nullptr
    ) const override;

    bool getClassScheduleByName(
        const QString& className,
        QList<LessonRecord>& lessons,
        QString* error = nullptr
    ) const override;

    bool addLesson(
        int teacherId,
        int subjectId,
        int classId,
        const QString& room,
        int dayOfWeek,
        const QString& startTime,
        const QString& endTime,
        QString* error = nullptr
    ) const override;

private:
    bool runLessonQuery(
        const QString& whereClause,
        const QVariant& value,
        QList<LessonRecord>& lessons,
        QString* error
    ) const;
};
