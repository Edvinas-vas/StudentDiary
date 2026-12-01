#pragma once

#include <QSqlDatabase>

#include "Services/BaseService.h"
#include "Services/Interfaces/IHomeworkService.h"

class HomeworkService : public IHomeworkService, protected BaseService
{
public:
    explicit HomeworkService(const QSqlDatabase& database);

    bool getStudentHomework(
        int studentId,
        QList<HomeworkRecord>& homework,
        QString* error = nullptr
    ) const override;

    bool getTeacherHomework(
        int teacherId,
        QList<HomeworkRecord>& homework,
        QString* error = nullptr
    ) const override;

    bool addHomework(
        int teacherId,
        int subjectId,
        int classId,
        const QString& title,
        const QString& description,
        const QString& dueDate,
        QString* error = nullptr
    ) const override;

    bool deleteHomework(
        int teacherId,
        int homeworkId,
        QString* error = nullptr
    ) const override;
};
