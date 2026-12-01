#pragma once

#include "Models/User.h"

class Guest final : public User
{
public:
    Guest() : User(-1, "guest", -1, "Svečias", "") {}

    Role role() const override { return Role::Guest; }

    QList<PageId> availablePages() const override
    {
        return { PageId::Dashboard, PageId::Timetable };
    }

    QString displayName() const override { return "Svečias"; }
};
