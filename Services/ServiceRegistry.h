#pragma once

#include <memory>

#include "Services/Interfaces/IAuthService.h"
#include "Services/Interfaces/IGradeService.h"
#include "Services/Interfaces/IAttendanceService.h"
#include "Services/Interfaces/IHomeworkService.h"
#include "Services/Interfaces/IScheduleService.h"
#include "Services/Interfaces/ICatalogService.h"

// Набор сервисов, который передаётся в UI.
// UI знает только интерфейсы, конкретные классы создаются в main.cpp.
struct ServiceRegistry
{
    std::shared_ptr<IAuthService> auth;
    std::shared_ptr<IGradeService> grades;
    std::shared_ptr<IAttendanceService> attendance;
    std::shared_ptr<IHomeworkService> homework;
    std::shared_ptr<IScheduleService> schedule;
    std::shared_ptr<ICatalogService> catalog;
};
