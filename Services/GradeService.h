#pragma once

#include <QSqlDatabase>

#include "Services/BaseService.h"
#include "Services/Interfaces/IGradeService.h"

class GradeService : public IGradeService, protected BaseService
{
public:
    explicit GradeService(const QSqlDatabase& database);

    bool getSummary(
        int studentId,
        double& averageGrade,
        int& gradeCount,
        QString* errorMessage = nullptr
    ) const override;

    bool getStudentGrades(
        int studentId,
        QList<GradeRecord>& grades,
        QString* errorMessage = nullptr
    ) const override;

    bool getSubjectAverages(
        int studentId,
        QList<SubjectAverage>& averages,
        QString* errorMessage = nullptr
    ) const override;

    bool addGrade(
        int studentId,
        int teacherId,
        int subjectId,
        int grade,
        const QString& description,
        QString* errorMessage = nullptr
    ) const override;
};
