#pragma once

#include "Models/User.h"

class Teacher final : public User
{
public:
    Teacher(
        int id,
        const QString& username,
        int teacherId,
        const QString& firstName,
        const QString& lastName
    )
        : User(id, username, teacherId, firstName, lastName)
    {
    }

    Role role() const override { return Role::Teacher; }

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
};
