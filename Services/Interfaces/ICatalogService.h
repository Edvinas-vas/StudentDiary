#pragma once

#include <QList>
#include <QString>

#include "Models/Records.h"

// Справочные данные: классы, ученики, предметы
class ICatalogService
{
public:
    virtual ~ICatalogService() = default;

    virtual bool getTeacherClasses(
        int teacherId,
        QList<ClassRecord>& classes,
        QString* errorMessage = nullptr
    ) const = 0;

    virtual bool getStudentsByClass(
        int classId,
        QList<StudentRecord>& students,
        QString* errorMessage = nullptr
    ) const = 0;

    virtual bool getTeacherSubjects(
        int teacherId,
        int classId,
        QList<SubjectRecord>& subjects,
        QString* errorMessage = nullptr
    ) const = 0;

    virtual bool getStudentClassName(
        int studentId,
        QString& className,
        QString* errorMessage = nullptr
    ) const = 0;
};
