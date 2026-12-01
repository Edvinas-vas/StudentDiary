#pragma once

#include <QList>
#include <QString>

#include "Models/Records.h"

class IAttendanceService
{
public:
    virtual ~IAttendanceService() = default;

    virtual bool getSummary(
        int studentId,
        AttendanceSummary& summary,
        QString* errorMessage = nullptr
    ) const = 0;

    virtual bool getStudentAttendance(
        int studentId,
        QList<AttendanceRecord>& records,
        QString* errorMessage = nullptr
    ) const = 0;

    // Если отметка на эту дату и предмет уже есть, она обновляется
    virtual bool addAttendance(
        int studentId,
        int teacherId,
        int subjectId,
        const QString& lessonDate,
        AttendanceStatus status,
        const QString& note,
        QString* errorMessage = nullptr
    ) const = 0;
};
