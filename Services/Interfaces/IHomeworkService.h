#pragma once

#include <QList>
#include <QString>

#include "Models/Records.h"

class IHomeworkService
{
public:
    virtual ~IHomeworkService() = default;

    virtual bool getStudentHomework(
        int studentId,
        QList<HomeworkRecord>& homework,
        QString* error = nullptr
    ) const = 0;

    virtual bool getTeacherHomework(
        int teacherId,
        QList<HomeworkRecord>& homework,
        QString* error = nullptr
    ) const = 0;

    virtual bool addHomework(
        int teacherId,
        int subjectId,
        int classId,
        const QString& title,
        const QString& description,
        const QString& dueDate,
        QString* error = nullptr
    ) const = 0;

    virtual bool deleteHomework(
        int teacherId,
        int homeworkId,
        QString* error = nullptr
    ) const = 0;
};
