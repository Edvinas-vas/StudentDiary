#pragma once

#include "Models/User.h"

class Student final : public User
{
public:
    Student(
        int id,
        const QString& username,
        int studentId,
        const QString& firstName,
        const QString& lastName,
        int classId
    )
        : User(id, username, studentId, firstName, lastName),
          classId(classId)
    {
    }

    Role role() const override { return Role::Student; }

    QList<PageId> availablePages() const override
    {
        return {
            PageId::Dashboard,
            PageId::Grades,
            PageId::Attendance,
            PageId::Homework,
            PageId::Timetable
        };
    }

    int getClassId() const { return classId; }

private:
    int classId;
};
