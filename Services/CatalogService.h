#pragma once

#include <QSqlDatabase>

#include "Services/BaseService.h"
#include "Services/Interfaces/ICatalogService.h"

class CatalogService : public ICatalogService, protected BaseService
{
public:
    explicit CatalogService(const QSqlDatabase& database);

    bool getTeacherClasses(
        int teacherId,
        QList<ClassRecord>& classes,
        QString* errorMessage = nullptr
    ) const override;

    bool getStudentsByClass(
        int classId,
        QList<StudentRecord>& students,
        QString* errorMessage = nullptr
    ) const override;

    bool getTeacherSubjects(
        int teacherId,
        int classId,
        QList<SubjectRecord>& subjects,
        QString* errorMessage = nullptr
    ) const override;

    bool getStudentClassName(
        int studentId,
        QString& className,
        QString* errorMessage = nullptr
    ) const override;
};
