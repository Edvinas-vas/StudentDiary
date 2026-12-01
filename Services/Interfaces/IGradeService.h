#pragma once

#include <QList>
#include <QString>

#include "Models/Records.h"

class IGradeService
{
public:
    virtual ~IGradeService() = default;

    virtual bool getSummary(
        int studentId,
        double& averageGrade,
        int& gradeCount,
        QString* errorMessage = nullptr
    ) const = 0;

    virtual bool getStudentGrades(
        int studentId,
        QList<GradeRecord>& grades,
        QString* errorMessage = nullptr
    ) const = 0;

    virtual bool getSubjectAverages(
        int studentId,
        QList<SubjectAverage>& averages,
        QString* errorMessage = nullptr
    ) const = 0;

    virtual bool addGrade(
        int studentId,
        int teacherId,
        int subjectId,
        int grade,
        const QString& description,
        QString* errorMessage = nullptr
    ) const = 0;
};
