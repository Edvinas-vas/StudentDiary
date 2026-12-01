#pragma once

#include <QList>
#include <QString>

#include "Models/Records.h"

class IScheduleService
{
public:
    virtual ~IScheduleService() = default;

    virtual bool getStudentSchedule(
        int studentId,
        QList<LessonRecord>& lessons,
        QString* error = nullptr
    ) const = 0;

    virtual bool getTeacherSchedule(
        int teacherId,
        QList<LessonRecord>& lessons,
        QString* error = nullptr
    ) const = 0;

    virtual bool getClassScheduleByName(
        const QString& className,
        QList<LessonRecord>& lessons,
        QString* error = nullptr
    ) const = 0;

    virtual bool addLesson(
        int teacherId,
        int subjectId,
        int classId,
        const QString& room,
        int dayOfWeek,
        const QString& startTime,
        const QString& endTime,
        QString* error = nullptr
    ) const = 0;
};
