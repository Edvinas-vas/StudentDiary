#pragma once

#include <QSqlDatabase>

#include "Services/BaseService.h"
#include "Services/Interfaces/IAttendanceService.h"

class AttendanceService : public IAttendanceService, protected BaseService
{
public:
    explicit AttendanceService(const QSqlDatabase& database);

    bool getSummary(
        int studentId,
        AttendanceSummary& summary,
        QString* errorMessage = nullptr
    ) const override;

    bool getStudentAttendance(
        int studentId,
        QList<AttendanceRecord>& records,
        QString* errorMessage = nullptr
    ) const override;

    bool addAttendance(
        int studentId,
        int teacherId,
        int subjectId,
        const QString& lessonDate,
        AttendanceStatus status,
        const QString& note,
        QString* errorMessage = nullptr
    ) const override;
};
